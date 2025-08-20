#include "controller.h"
#include <QDebug>
#include <QVariantMap>

Controller::Controller(QObject *parent)
    : QObject(parent)
{
}

Controller::~Controller()
{
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
    }
}

void Controller::openFile(const QString &filePath)
{
    if (m_workerThread) {
        qWarning() << "Процесс уже запущен!";
        return;
    }

    m_workerThread = new QThread(this);
    m_wordCounter = new WordCounter();

    m_wordCounter->moveToThread(m_workerThread);

    connect(m_workerThread, &QThread::started, [=]() {
        m_wordCounter->startProcessing(filePath);
    });

    connect(m_wordCounter, &WordCounter::finished, this, &Controller::ProcessingFinished);
    connect(m_wordCounter, &WordCounter::cancelled, this, &Controller::ProcessingCancelled);

    connect(m_wordCounter, &WordCounter::progressChanged, this, &Controller::progressChange);
    connect(m_wordCounter, &WordCounter::topWordsChanged, this, &Controller::topWordsChange);

    connect(m_wordCounter, &QObject::destroyed, m_workerThread, &QThread::quit);
    connect(m_workerThread, &QThread::finished, m_workerThread, &QThread::deleteLater);
}

void Controller::pauseResume()
{
    m_wordCounter->pauseResume();
}

void Controller::processingStart()
{
    if(m_workerThread && !m_workerThread->isRunning())
        m_workerThread->start();

}

void Controller::cancel()
{
    m_wordCounter->cancel();
}

void Controller::ProcessingFinished()
{
    m_wordCounter->deleteLater();
    m_wordCounter = nullptr;
    m_workerThread = nullptr;
    emit finished();
}

void Controller::ProcessingCancelled()
{
    m_wordCounter->deleteLater();
    m_wordCounter = nullptr;
    m_workerThread = nullptr;
    emit cancelled();
}

void Controller::progressChange(qreal progress)
{
    emit progressChanged(progress);
}

void Controller::topWordsChange(WordCounter::HistogramListPtr lh)
{
    emit changeMaxWords(lh->at(0).count);
    emit topWordsChanged(lh);
}
