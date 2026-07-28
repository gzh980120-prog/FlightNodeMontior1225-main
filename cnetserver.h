#ifndef CNETSERVER_H
#define CNETSERVER_H

#include <QObject>
#include <QByteArray>
#include <QMap>
#include <QUdpSocket>
#include <QReadWriteLock>



class CUdpServerWithQt : public QObject
{
    Q_OBJECT
public:
    explicit CUdpServerWithQt(QObject *parent = nullptr);
    ~CUdpServerWithQt();

    bool listen(unsigned short nPort);
    void stop();

signals:

public slots:
    void onReadReadyUdp();//接收到信息的槽函数

private:
    QUdpSocket* m_pUdpSocket;
};

#endif //
