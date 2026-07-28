#include "cnetserver.h"
#include "FlightNodeMonitorManagement.h"


CUdpServerWithQt::CUdpServerWithQt(QObject *parent)
{
    m_pUdpSocket = new QUdpSocket(parent);
    connect(m_pUdpSocket, SIGNAL(readyRead()), this, SLOT(onReadReadyUdp()));
}

CUdpServerWithQt::~CUdpServerWithQt()
{

}

bool CUdpServerWithQt::listen(unsigned short nPort)
{
    bool bRet = false;
    if(m_pUdpSocket)
    {
        if(m_pUdpSocket->state() == QUdpSocket::SocketState::BoundState)
            m_pUdpSocket->abort();
        bRet = m_pUdpSocket->bind(nPort);
    }
    return bRet;
}

void CUdpServerWithQt::stop()
{
    if(m_pUdpSocket)
    {
        if(m_pUdpSocket->state() == QUdpSocket::SocketState::BoundState)
            m_pUdpSocket->abort();
    }
}


void CUdpServerWithQt::onReadReadyUdp()
{
    if(m_pUdpSocket == nullptr)
        return;

    // 一次 readyRead 可能积压多个 UDP 包，循环读完避免高频上报时滞留。
    while(m_pUdpSocket->hasPendingDatagrams())
    {
        qint64 nSize = m_pUdpSocket->pendingDatagramSize();
        if(nSize <= 0)
            return;

        QByteArray arr;
        arr.resize(nSize);
        if(m_pUdpSocket->readDatagram(arr.data(), nSize) == nSize)
            FlightNodeMonitorManagement::ins()->readUdpData(arr);
    }
}
