// WordCounter.cpp
#include "wordcounter.h"
#include <QTextStream>
#include <QThread>
#include <QRegularExpression>
#include <QVariantMap>
#include <QDebug>
#include <QFile>
#include <QDateTime>

WordCounter::WordCounter(QObject *parent)
    : QObject(parent),
    m_pauseRequested(false),
    m_cancelRequested(false)
{
}

WordCounter::~WordCounter()
{
}

void WordCounter::startProcessing(const QString &filePath)
{
    // Сброс флагов перед началом новой обработки
    m_pauseRequested.store(false);
    m_cancelRequested.store(false);

    // Запускаем чтение и обработку файла
    processFile(filePath);
}

void WordCounter::pauseResume()
{
    if(m_pauseRequested)
        m_pauseRequested.store(false);
    else
        m_pauseRequested.store(true);

}

void WordCounter::cancel()
{
    m_cancelRequested.store(true);
}

void WordCounter::processFile(const QString &filePath)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit finished();
        return;
    }

    QTextStream in(&file);
    qint64 totalSize = file.size(); // Полный размер файла для расчета прогресса
    int k_words = 0;
    int progress = 0;
    qint64 startTimer = QDateTime::currentMSecsSinceEpoch();

    while (!in.atEnd()) {
        if (m_cancelRequested.load()) {   // Обработка отменена пользователем
            emit cancelled();
            return;
        }

        // Если поставили на паузу, ждём в цикле
        while (m_pauseRequested.load()) {
            QThread::msleep(100); // Короткий сон, чтобы не грузить процессор
            if (m_cancelRequested.load()) {
                emit cancelled();
                return;
            }
        }

        QString word;
        in >> word;

        if(!word.isEmpty()){

            auto perc = 100 * file.pos()/totalSize;
            if(progress != perc)
            {
                progress = perc;
                emit progressChanged(static_cast<qreal>(perc) / 100.);
            }

            this->insert(word);
            ++k_words;

            if(auto curTime = QDateTime::currentMSecsSinceEpoch(); curTime >= startTimer || in.atEnd())
            {
                startTimer = curTime + 100;
                updateHistogram();
            }
        }
    }

    // Файл полностью прочитан
    emit finished();

    qDebug() << m_wordCounts;
}

void WordCounter::updateHistogram()
{
    unsigned int j = 0;
    auto result = std::make_shared<QList<HistogramItem>>();
    for(auto &it : std::as_const(m_sortCountWords)){
        HistogramItem hi;
        for(auto& sw : it.second){
            hi.count = it.first;
            hi.name = sw;
            result->append(hi);
            if(++j >= 15)
                break;
        }
        if(j >= 15)
            break;
    }
    emit topWordsChanged(result);
}
