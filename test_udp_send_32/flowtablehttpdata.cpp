#include "flowtablehttpdata.h"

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

static void appendFlow(QByteArray& payload, unsigned short id, unsigned char nextHopId,
                       unsigned char channel, int sizeBytes, unsigned char localGenerated)
{
    FlowTablePayloadRecord record;
    record.flowId = id;
    record.nextHopId = nextHopId;
    record.nextHopChannel = channel;
    record.sizeBytes = sizeBytes;
    record.localGenerated = localGenerated;
    payload.append(reinterpret_cast<const char*>(&record), sizeof(record));
}

QByteArray buildSampleFlowTablePayload(int sequence)
{
    QByteArray payload;
    FlowTablePayloadHead head;
    head.header[0] = 'F';
    head.header[1] = 'L';
    head.header[2] = 'W';

    if(sequence % 2 == 0)
    {
        head.nodeId = 1;
        head.flowCount = 2;
        payload.append(reinterpret_cast<const char*>(&head), sizeof(head));
        appendFlow(payload, 101, 7, 1, 512, 1);
        appendFlow(payload, 102, 8, 2, 10 * 1024 * 1024, 0);
    }
    else
    {
        head.nodeId = 7;
        head.flowCount = 8;
        payload.append(reinterpret_cast<const char*>(&head), sizeof(head));
        appendFlow(payload, 201, 1, 1, 1024, 1);
        appendFlow(payload, 202, 8, 2, 2 * 1024, 0);
        appendFlow(payload, 203, 9, 3, 3 * 1024, 1);
        appendFlow(payload, 204, 34, 1, 4 * 1024, 0);
        appendFlow(payload, 205, 35, 2, 5 * 1024, 1);
        appendFlow(payload, 206, 1, 3, 6 * 1024, 0);
        appendFlow(payload, 207, 8, 1, 7 * 1024, 1);
        appendFlow(payload, 208, 9, 2, 8 * 1024, 0);
    }

    return payload;
}
