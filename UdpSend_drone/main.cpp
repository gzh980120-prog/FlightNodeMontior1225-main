#include <QCoreApplication>
#include <QUdpSocket>
#include <QTimer>
#include <QRandomGenerator>
#include "bandwidthsimulation.h"
#include "infostruct.h"

QUdpSocket udpSocket;
QUdpSocket udpSocket_2;
QTimer timer;
QTimer timer_2;
const QHostAddress g_targetAddress_28("192.200.2.28");
const QHostAddress g_targetAddress_29("192.200.2.29");
const QHostAddress g_targetAddress_30("192.200.2.30");
const QHostAddress g_targetAddress_33("192.200.2.33");
const quint16 g_targetPort_agent = 19852;

const QHostAddress g_targetAddress_local("127.0.0.1");
const quint16 g_targetPort_local = 8082;


void sendTopoInfo()
{
        GUGAN_UP_FRAME frame_27;
        memset(&frame_27, 0, sizeof(GUGAN_UP_FRAME)-8);
        //节点27
        frame_27.m_nUdpDataType = 1;
        frame_27.m_nUdpDataSize = sizeof(GUGAN_UP_FRAME)-8;
        frame_27.AT_HEAD[0] = 'A';
        frame_27.AT_HEAD[1] = 'T';
        frame_27.AT_HEAD[2] = 0x03;
        frame_27.node_id = 27;
        frame_27.node_type = 1;
        frame_27.topo[26][30] = 72;
        frame_27.topo[26][31] = 8;
        frame_27.topo[30][26] = 72;
        frame_27.topo[30][31] = 72;
        frame_27.topo[31][26] = 8;
        frame_27.topo[31][30] = 72;
        //1=>7  27=>31
        frame_27.route_table_1[30][0] = 31 + 64;
        frame_27.route_table_2[30][0] = 32 + 128;
        frame_27.route_table_2[30][1] = 31 + 64;
        frame_27.route_table_3[30][0] = 32 + 64;
        frame_27.route_table_3[30][1] = 31 + 64;
        frame_27.route_table_4[30][0] = 31 + 64;
        //1=>8 27=>32
        frame_27.route_table_1[31][0] = 32 + 128;
        frame_27.route_table_2[31][0] = 31 + 64;
        frame_27.route_table_2[31][1] = 32 + 64;
        frame_27.route_table_3[31][0] = 8 + 128;



        //节点31
        GUGAN_UP_FRAME frame_31;
        memset(&frame_31, 0, sizeof(GUGAN_UP_FRAME)-8);
        frame_31.m_nUdpDataType = 1;
        frame_31.m_nUdpDataSize = sizeof(GUGAN_UP_FRAME)-8;
        frame_31.AT_HEAD[0] = 'A';
        frame_31.AT_HEAD[1] = 'T';
        frame_31.AT_HEAD[2] = 0x03;
        frame_31.node_id = 31;
        frame_31.node_type = 1;
        frame_31.topo[26][30] = 72;
        frame_31.topo[26][31] = 8;
        frame_31.topo[30][26] = 72;
        frame_31.topo[30][31] = 72;
        frame_31.topo[31][26] = 8;
        frame_31.topo[31][30] = 72;
        //7=>1  31=>27
        frame_31.route_table_1[26][0] = 27 + 64;
        frame_31.route_table_2[26][0] = 32 + 64;
        frame_31.route_table_2[26][1] = 27 + 128;
        frame_31.route_table_3[26][0] = 32 + 64;
        frame_31.route_table_3[26][2] = 27 + 64;
        frame_31.route_table_4[26][0] = 27 + 64;
        //7=>8  31=>32
        frame_31.route_table_1[31][0] = 32 + 64;
        frame_31.route_table_2[31][0] = 32 + 128;
        frame_31.route_table_3[31][0] = 27 + 64;
        frame_31.route_table_3[31][1] = 32 + 64;
        frame_31.route_table_4[31][0] = 32 + 64;



        //节点32
        GUGAN_UP_FRAME frame_32;
        memset(&frame_32, 0, sizeof(GUGAN_UP_FRAME)-8);
        frame_32.m_nUdpDataType = 1;
        frame_32.m_nUdpDataSize = sizeof(GUGAN_UP_FRAME)-8;
        frame_32.AT_HEAD[0] = 'A';
        frame_32.AT_HEAD[1] = 'T';
        frame_32.AT_HEAD[2] = 0x03;
        frame_32.node_id = 32;
        frame_32.node_type = 1;
        frame_32.topo[26][30] = 72;
        frame_32.topo[26][31] = 8;
        frame_32.topo[30][26] = 72;
        frame_32.topo[30][31] = 72;
        frame_32.topo[31][26] = 8;
        frame_32.topo[31][30] = 72;
        frame_32.qyzq_info[0] = 1;
        frame_32.qyzq_info[1] = 33;
        frame_32.qyzq_info[2] = 64;
        //32=>27
        frame_32.route_table_1[26][0] = 27 + 128;
        frame_32.route_table_2[26][0] = 30 + 64;
        frame_32.route_table_2[26][1] = 27 + 64;
        frame_32.route_table_3[26][1] = 27 + 64;
        frame_32.route_table_4[26][0] = 27 + 128;
        //32=>31
        frame_32.route_table_1[30][0] = 30 + 64;
        frame_32.route_table_2[30][0] = 27 + 128;
        frame_32.route_table_2[30][1] = 30 + 64;
        frame_32.route_table_3[30][0] = 27 + 64;
        frame_32.route_table_3[30][1] = 30 + 64;
        frame_32.route_table_4[30][0] = 30 + 64;
        QObject::connect(&timer_2, &QTimer::timeout, [=]() mutable {
            const double usagePercent = BandwidthSimulation::randomUsagePercent(
                        QRandomGenerator::global()->generateDouble());
            const quint32 laserFlowBytes =
                    BandwidthSimulation::accumulatedBytes(1000, usagePercent);
            const quint32 microwaveFlowBytes =
                    BandwidthSimulation::accumulatedBytes(300, usagePercent);

            // 三条链路的两端使用相同工作信道和流量，避免后发送报文覆盖统计结果。
            frame_27.work_mode[30] = 1;
            frame_27.send_len_ll[30] = laserFlowBytes;
            frame_31.work_mode[26] = 1;
            frame_31.send_len_ll[26] = laserFlowBytes;

            frame_27.work_mode[31] = 2;
            frame_27.send_len_mw[31] = microwaveFlowBytes;
            frame_32.work_mode[26] = 2;
            frame_32.send_len_mw[26] = microwaveFlowBytes;

            frame_31.work_mode[31] = 1;
            frame_31.send_len_ll[31] = laserFlowBytes;
            frame_32.work_mode[30] = 1;
            frame_32.send_len_ll[30] = laserFlowBytes;

            qDebug() << "Simulated network bandwidth usage:"
                     << QString::number(usagePercent, 'f', 1) + "%";

            // 发送UDP数据报
            qint64 bytesSent = udpSocket_2.writeDatagram(
                reinterpret_cast<const char*>(&frame_27),
                sizeof(frame_27),
                g_targetAddress_local,
                g_targetPort_local
            );
            if (bytesSent  >0) {
                qDebug() << "27 Sent" << bytesSent << "bytes to"
                         << g_targetAddress_local.toString() << ":" << g_targetPort_local;
            }
            bytesSent = udpSocket_2.writeDatagram(
                        reinterpret_cast<const char*>(&frame_31),
                        sizeof(frame_31),
                        g_targetAddress_local,
                        g_targetPort_local
                    );
            if (bytesSent > 0) {
                qDebug() << "28 Sent" << bytesSent << "bytes to"
                         << g_targetAddress_local.toString() << ":" << g_targetPort_local;
            }
            bytesSent = udpSocket_2.writeDatagram(
                        reinterpret_cast<const char*>(&frame_32),
                        sizeof(frame_32),
                        g_targetAddress_local,
                        g_targetPort_local
                    );
            if (bytesSent >0) {
                qDebug() << "29 Sent" << bytesSent << "bytes to"
                         << g_targetAddress_local.toString() << ":" << g_targetPort_local;
            }

        });

        timer_2.start(2000); // 每2000毫秒触发一次

}

void initInfoStructToAgent()
{
    // 初始化数据结构
    nodeLocationInfoToAgent info_28;
    info_28.head1 = 'A';
    info_28.head2 = 'C';
    info_28.head3 = 0x04;
    info_28.node_id = 28;
    info_28.plat_lon = 118.9252116 *1E7;
    info_28.plat_lat = 32.0818777*1E7;
    info_28.plat_alt = 0.0;
    info_28.plat_spd = 0.0;
    info_28.plat_head = 0.0;
    info_28.plat_pit = 0.0;
    info_28.plat_roll = 0.0;

    nodeLocationInfoToAgent info_29;
    memcpy(&info_29,&info_28,sizeof(info_28));
    info_29.node_id = 29;
    info_29.plat_lon = 118.9256604*1E7;
    info_29.plat_lat = 32.0818625*1E7;

    nodeLocationInfoToAgent info_30;
    memcpy(&info_30,&info_28,sizeof(info_28));
    info_30.node_id = 30;
    info_30.plat_lon = 118.9252255*1E7;
    info_30.plat_lat = 32.0810503*1E7;

    nodeLocationInfoToAgent info_33;
    memcpy(&info_33,&info_28,sizeof(info_28));
    info_33.node_id = 33;
    info_33.plat_lon = 118.9258031*1E7;
    info_33.plat_lat = 32.0810503*1E7;

    // 创建定时器
    //QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&]() {
        // 发送UDP数据报
        qint64 bytesSent = udpSocket.writeDatagram(
            reinterpret_cast<const char*>(&info_28),
            sizeof(info_28),
            g_targetAddress_28,
            g_targetPort_agent
        );
        if (bytesSent  >0) {
            qDebug() << "28 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_28.toString() << ":" << g_targetPort_agent;
        } else {
            qDebug() << "Error sending data:" << udpSocket.errorString();
        }
        bytesSent = udpSocket.writeDatagram(
                    reinterpret_cast<const char*>(&info_29),
                    sizeof(info_29),
                    g_targetAddress_29,
                    g_targetPort_agent
                );
        if (bytesSent > 0) {
            qDebug() << "29 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_29.toString() << ":" << g_targetPort_agent;
        } else {
            qDebug() << "Error sending data:" << udpSocket.errorString();
        }
        bytesSent = udpSocket.writeDatagram(
                    reinterpret_cast<const char*>(&info_30),
                    sizeof(info_30),
                    g_targetAddress_30,
                    g_targetPort_agent
                );
        if (bytesSent >0) {
            qDebug() << "30 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_30.toString() << ":" << g_targetPort_agent;
        } else {
            qDebug() << "Error sending data:" << udpSocket.errorString();
        }

    });

    timer.start(2000); // 每2000毫秒触发一次
}

void initInfoStructToLocal()
{
    // 初始化数据结构
    nodeLocationInfoToLocal info_28;
    info_28.type = 2;
    info_28.length = sizeof(nodeLocationInfoToLocal) - 8;
    info_28.node_id = 31;
    info_28.plat_lon = 118.9252116*1E7;
    info_28.plat_lat = 32.0818777*1E7;
    info_28.plat_alt = 0.0;
    info_28.plat_spd = 0.0;
    info_28.plat_head = 0.0;
    info_28.plat_pit = 0.0;
    info_28.plat_roll = 0.0;

    nodeLocationInfoToLocal info_29;
    memcpy(&info_29,&info_28,sizeof(nodeLocationInfoToLocal));
    info_29.node_id = 32;
    info_29.plat_lon = 118.9256604*1E7;
    info_29.plat_lat = 32.0818625*1E7;

    nodeLocationInfoToLocal info_27;
    memcpy(&info_27,&info_28,sizeof(nodeLocationInfoToLocal));
    info_27.node_id = 27;
    info_27.plat_lon = 118.9252255*1E7;
    info_27.plat_lat = 32.0810503*1E7;

    nodeLocationInfoToLocal info_33;
    memcpy(&info_33,&info_28,sizeof(nodeLocationInfoToLocal));
    info_33.node_id = 33;
    info_33.plat_lon = 118.9264031*1E7;
    info_33.plat_lat = 32.0813003*1E7;

    // 创建定时器

    QObject::connect(&timer, &QTimer::timeout, [=]() {
        // 发送UDP数据报
        qint64 bytesSent = udpSocket.writeDatagram(
            reinterpret_cast<const char*>(&info_27),
            sizeof(info_27),
            g_targetAddress_local,
            g_targetPort_local
        );
        if (bytesSent  >0) {
            qDebug() << "27 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_local.toString() << ":" << g_targetPort_local;
        }
        bytesSent = udpSocket.writeDatagram(
                    reinterpret_cast<const char*>(&info_28),
                    sizeof(info_28),
                    g_targetAddress_local,
                    g_targetPort_local
                );
        if (bytesSent > 0) {
            qDebug() << "28 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_local.toString() << ":" << g_targetPort_local;
        }
        bytesSent = udpSocket.writeDatagram(
                    reinterpret_cast<const char*>(&info_29),
                    sizeof(info_29),
                    g_targetAddress_local,
                    g_targetPort_local
                );
        if (bytesSent >0) {
            qDebug() << "29 Sent" << bytesSent << "bytes to"
                     << g_targetAddress_local.toString() << ":" << g_targetPort_local;
        }

    });

    timer.start(2000); // 每2000毫秒触发一次
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    //initInfoStructToAgent();
    sendTopoInfo();
    initInfoStructToLocal();
    return a.exec();
}
