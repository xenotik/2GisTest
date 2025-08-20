#pragma once
// Защита от многократного включения заголовка (современная альтернатива include guard'ам)

#include <QObject>
#include <QThread>
#include "wordcounter.h"
#include <QVariant>

/**
 * @brief Контроллер между QML и рабочей логикой подсчёта слов.
 *
 * Класс инкапсулирует запуск, паузу/возобновление и отмену обработки файла.
 * Внутри создаёт рабочий объект WordCounter и переносит его в отдельный поток (QThread).
 * Все публичные методы помечены Q_INVOKABLE, чтобы их можно было вызывать напрямую из QML.
 */
class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

    Q_INVOKABLE void openFile(const QString &filePath); //Открыть файл для последующей обработки.
    Q_INVOKABLE void pauseResume(); //Пауза или возобновление обработки.
    Q_INVOKABLE void processingStart(); //Запуск обработки.
    Q_INVOKABLE void cancel(); //Отмена обработки.

signals:
    void progressChanged(qreal progress); //Прогресс обработки [0..1].
    void topWordsChanged(WordCounter::HistogramListPtr lh); //Обновление топ-слов в гистограмме
    void finished(); //Завершение обработки без ошибок
    void cancelled(); //Обработка отменена пользователем
    void changeMaxWords(int max); //Сообщение о максимальном количестве повторений слова

private slots:
    void ProcessingFinished(); //обработка завершена.
    Q_INVOKABLE void ProcessingCancelled(); //обработка отменена
    void progressChange(qreal progress); //обновление прогресса в ProgressBar Текущее значение прогресса [0..1]
    void topWordsChange(WordCounter::HistogramListPtr lh); //слот обновления топ-слов

private:
    QThread *m_workerThread = nullptr; //Поток, в котором исполняется WordCounter.

    WordCounter *m_wordCounter = nullptr; //счетчик слов
};
