#include "lossmatrixclient.h"

#include <QDebug>
#include <QNetworkReply>
#include <QNetworkRequest>

#include <cstring>

bool parseLossMatrixPayload(const QByteArray& payload, QVector<int>* matrix)
{
    static_assert(sizeof(int) == 4, "loss matrix protocol requires 4-byte int");

    const int expectedSize = LOSS_MATRIX_VALUE_COUNT * static_cast<int>(sizeof(int));
    if(payload.size() != expectedSize)
    {
        if(matrix != nullptr)
            matrix->clear();
        return false;
    }

    QVector<int> parsed;
    parsed.resize(LOSS_MATRIX_VALUE_COUNT);
    std::memcpy(parsed.data(), payload.constData(), expectedSize);

    if(matrix != nullptr)
        *matrix = parsed;
    return true;
}

int lossMatrixValue(const QVector<int>& matrix, int node1, int node2)
{
    if(matrix.size() != LOSS_MATRIX_VALUE_COUNT)
        return 0;
    if(node1 <= 0 || node1 > LOSS_MATRIX_NODE_COUNT || node2 <= 0 || node2 > LOSS_MATRIX_NODE_COUNT)
        return 0;

    const int row = node1 - 1;
    const int col = node2 - 1;
    return matrix[row * LOSS_MATRIX_NODE_COUNT + col];
}

LossMatrixClient::LossMatrixClient(QObject* parent)
    : QObject(parent),
      m_pollIntervalMs(1000),
      m_bRequestPending(false)
{
    connect(&m_timer, &QTimer::timeout, this, &LossMatrixClient::requestLossMatrix);
}

void LossMatrixClient::configure(const QUrl& url, int pollIntervalMs)
{
    m_url = url;
    if(pollIntervalMs > 0)
        m_pollIntervalMs = pollIntervalMs;
}

void LossMatrixClient::start()
{
    if(!m_url.isValid() || m_url.isEmpty() || m_pollIntervalMs <= 0)
    {
        qWarning() << "损失矩阵HTTP配置无效:" << m_url << m_pollIntervalMs;
        return;
    }

    m_timer.start(m_pollIntervalMs);
    requestLossMatrix();
}

void LossMatrixClient::stop()
{
    m_timer.stop();
}

void LossMatrixClient::requestLossMatrix()
{
    if(m_bRequestPending)
        return;

    m_bRequestPending = true;
    QNetworkRequest request(m_url);
    QNetworkReply* reply = m_networkManager.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        handleReply(reply);
    });
}

void LossMatrixClient::handleReply(QNetworkReply* reply)
{
    m_bRequestPending = false;
    if(reply == nullptr)
        return;

    if(reply->error() != QNetworkReply::NoError)
    {
        qWarning() << "拉取损失矩阵失败:" << reply->errorString();
        reply->deleteLater();
        return;
    }

    QVector<int> matrix;
    if(parseLossMatrixPayload(reply->readAll(), &matrix))
    {
        emit lossMatrixUpdated(matrix);
    }
    else
    {
        qWarning() << "损失矩阵报文长度错误，期望字节数:"
                   << LOSS_MATRIX_VALUE_COUNT * static_cast<int>(sizeof(int));
    }

    reply->deleteLater();
}
