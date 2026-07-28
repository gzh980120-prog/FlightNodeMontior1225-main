#include "flowtableclient.h"

#include <cstring>

#pragma pack(push, 1)
struct FlowTablePayloadHead
{
    unsigned char header[3];
    unsigned char nodeId;
    unsigned char flowCount;
};

struct FlowTablePayloadRecord
{
    unsigned short flowId;
    unsigned char nextHopId;
    unsigned char nextHopChannel;
    int sizeBytes;
    unsigned char localGenerated;
};
#pragma pack(pop)

QByteArray buildFlowTablePayloadFromHttpBody(const QByteArray& httpBody, bool* ok)
{
    bool localOk = true;

    if(httpBody.size() < static_cast<int>(sizeof(FlowTablePayloadHead)))
    {
        localOk = false;
    }

    FlowTablePayloadHead head;
    if(localOk)
    {
        std::memcpy(&head, httpBody.constData(), sizeof(head));
        if(head.header[0] != 'F' || head.header[1] != 'L' || head.header[2] != 'W'
                || head.nodeId == 0)
        {
            localOk = false;
        }
    }

    if(localOk)
    {
        const int expectedSize = static_cast<int>(sizeof(FlowTablePayloadHead))
                + static_cast<int>(head.flowCount) * static_cast<int>(sizeof(FlowTablePayloadRecord));
        if(httpBody.size() != expectedSize)
        {
            localOk = false;
        }
    }

    if(localOk)
    {
        const char* recordData = httpBody.constData() + sizeof(FlowTablePayloadHead);
        for(int i = 0; i < static_cast<int>(head.flowCount); ++i)
        {
            FlowTablePayloadRecord record;
            std::memcpy(&record, recordData + i * sizeof(FlowTablePayloadRecord), sizeof(record));
            if(record.sizeBytes < 0)
            {
                localOk = false;
                break;
            }
        }
    }

    if(ok != nullptr)
        *ok = localOk;
    return localOk ? httpBody : QByteArray();
}
