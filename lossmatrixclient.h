#ifndef LOSSMATRIXCLIENT_H
#define LOSSMATRIXCLIENT_H

#include <QByteArray>
#include <QNetworkAccessManager>
#include <QObject>
#include <QTimer>
#include <QUrl>
#include <QVector>

const int LOSS_MATRIX_NODE_COUNT = 40;
const int LOSS_MATRIX_VALUE_COUNT = LOSS_MATRIX_NODE_COUNT * LOSS_MATRIX_NODE_COUNT;

bool parseLossMatrixPayload(const QByteArray& payload, QVector<int>* matrix);
int lossMatrixValue(const QVector<int>& matrix, int node1, int node2);

class LossMatrixClient : public QObject
{
    Q_OBJECT
public:
    explicit LossMatrixClient(QObject* parent = nullptr);

    void configure(const QUrl& url, int pollIntervalMs);
    void start();
    void stop();

signals:
    void lossMatrixUpdated(QVector<int> matrix);

private:
    void requestLossMatrix();
    void handleReply(class QNetworkReply* reply);

private:
    QNetworkAccessManager m_networkManager;
    QTimer m_timer;
    QUrl m_url;
    int m_pollIntervalMs;
    bool m_bRequestPending;
};

#endif // LOSSMATRIXCLIENT_H
