#pragma once

#include "histogrammodel.h"
#include <QObject>
#include <QString>
#include <QMutex>
#include <set>
#include <map>

using namespace std;

/**
 * @brief Класс WordCounter отвечает за чтение файла, подсчет количества вхождений слов
 * и отправку прогресса/результатов в пользовательский интерфейс через сигналы.
 */
class WordCounter : public QObject
{
    Q_OBJECT

public:
    explicit WordCounter(QObject *parent = nullptr);
    ~WordCounter();

    auto& sortCountWords() const {return m_sortCountWords;}

    typedef std::shared_ptr<QList<HistogramItem>> HistogramListPtr;
public slots:
    void startProcessing(const QString &filePath);
    void pauseResume();
    void cancel();
    Q_INVOKABLE void processFile(const QString &filePath);

signals:

    void progressChanged(qreal progress); /// Сигнал об изменении прогресса обработки (от 0.0 до 1.0)
    void topWordsChanged(WordCounter::HistogramListPtr lh);   /// Сигнал об изменении топ-слов (для обновления гистограммы)
    void finished();    /// Сигнал об окончании обработки файла
    void cancelled();    /// Сигнал об отмене обработки файла

private:
    std::atomic<bool> m_pauseRequested;   /// Флаг запроса паузы
    std::atomic<bool> m_cancelRequested;  /// Флаг запроса отмены
    std::map<QString, int> m_wordCounts;/// слово-количество вхождений

    void updateHistogram();

    std::map<unsigned int, std::set<QString>, std::greater<unsigned int>> m_sortCountWords;

    void insert(QString word){
        int i = m_wordCounts[word]++;
        if(i){
            if(auto it = m_sortCountWords.find(i); it != m_sortCountWords.end()){
                it->second.erase(word);
                if(it->second.empty())
                    m_sortCountWords.erase(it);
            }
        }
        m_sortCountWords[++i].insert(word);
    }

};
