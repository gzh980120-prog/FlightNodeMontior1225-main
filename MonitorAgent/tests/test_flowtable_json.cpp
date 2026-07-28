#include "flowtableclient.h"

#include <QByteArray>
#include <cstdio>
#include <cstring>

static int fail(const char* message)
{
    std::printf("FAIL: %s\n", message);
    return 1;
}

static unsigned short readUShort(const QByteArray& data, int offset)
{
    unsigned short value = 0;
    std::memcpy(&value, data.constData() + offset, sizeof(value));
    return value;
}

static int readInt(const QByteArray& data, int offset)
{
    int value = 0;
    std::memcpy(&value, data.constData() + offset, sizeof(value));
    return value;
}

static void appendUShort(QByteArray& data, unsigned short value)
{
    data.append(reinterpret_cast<const char*>(&value), sizeof(value));
}

static void appendInt(QByteArray& data, int value)
{
    data.append(reinterpret_cast<const char*>(&value), sizeof(value));
}

int main()
{
    QByteArray httpBody;
    httpBody.append("FLW", 3);
    httpBody.append(static_cast<char>(1));
    httpBody.append(static_cast<char>(2));
    appendUShort(httpBody, 101);
    httpBody.append(static_cast<char>(7));
    httpBody.append(static_cast<char>(1));
    appendInt(httpBody, 512);
    httpBody.append(static_cast<char>(1));
    appendUShort(httpBody, 102);
    httpBody.append(static_cast<char>(8));
    httpBody.append(static_cast<char>(3));
    appendInt(httpBody, 10485760);
    httpBody.append(static_cast<char>(0));

    bool ok = false;
    QByteArray payload = buildFlowTablePayloadFromHttpBody(httpBody, &ok);
    if(!ok)
        return fail("valid binary http body should build payload");
    if(payload != httpBody)
        return fail("valid binary http body should be forwarded unchanged");
    if(payload.size() != 5 + 2 * 9)
        return fail("payload length should be 5 + N * 9");
    if(payload[0] != 'F' || payload[1] != 'L' || payload[2] != 'W')
        return fail("payload header should be FLW");
    if(static_cast<unsigned char>(payload[3]) != 1)
        return fail("node id should be 1");
    if(static_cast<unsigned char>(payload[4]) != 2)
        return fail("flow count should be 2");

    if(readUShort(payload, 5) != 101)
        return fail("first flow id should be 101");
    if(static_cast<unsigned char>(payload[7]) != 7)
        return fail("first next hop should be 7");
    if(static_cast<unsigned char>(payload[8]) != 1)
        return fail("first channel should be 1");
    if(readInt(payload, 9) != 512)
        return fail("first size should be 512 bytes");
    if(static_cast<unsigned char>(payload[13]) != 1)
        return fail("first local flag should be 1");

    if(readUShort(payload, 14) != 102)
        return fail("second flow id should be 102");
    if(static_cast<unsigned char>(payload[16]) != 8)
        return fail("second next hop should be 8");
    if(static_cast<unsigned char>(payload[17]) != 3)
        return fail("second channel should be 3");
    if(readInt(payload, 18) != 10485760)
        return fail("second size should be 10485760 bytes");
    if(static_cast<unsigned char>(payload[22]) != 0)
        return fail("second local flag should be 0");

    ok = true;
    payload = buildFlowTablePayloadFromHttpBody("BAD", &ok);
    if(ok || !payload.isEmpty())
        return fail("invalid header should fail");

    QByteArray badLength = httpBody;
    badLength.chop(1);
    ok = true;
    payload = buildFlowTablePayloadFromHttpBody(badLength, &ok);
    if(ok || !payload.isEmpty())
        return fail("body length mismatching flow count should fail");

    QByteArray badNode = httpBody;
    badNode[3] = static_cast<char>(0);
    ok = true;
    payload = buildFlowTablePayloadFromHttpBody(badNode, &ok);
    if(ok || !payload.isEmpty())
        return fail("node id zero should fail");

    std::printf("PASS\n");
    return 0;
}
