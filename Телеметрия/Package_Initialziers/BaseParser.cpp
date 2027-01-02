#include "BaseParser.h"
#include <cstring> // Для memcpy
#include <stdexcept>

using namespace std;

int32_t PackageParser::ReadInt() {
    int32_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    
    position += sizeof(value);
    return value;
}

uint8_t PackageParser::ReadByte() {
    uint8_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

int16_t PackageParser::ReadShort() {
    int16_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

uint16_t PackageParser::ReadUShort() {
    uint16_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

float PackageParser::ReadFloat() {
    float value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

string PackageParser::ReadString()
{
    uint16_t length = ReadUShort();
    if (position > recvbuffer.size() || length > recvbuffer.size() - position)
    {
        throw runtime_error("Attempt to read past the end of package buffer!");
    }
    string value(
        recvbuffer.begin() + position,
        recvbuffer.begin() + position + length
    );

    position += length;

    return value;
}

LapInfo PackageParser::ReadLap() {
    LapInfo lap;
    lap.LapTimeMs = ReadInt();
    lap.CarIndex = ReadUShort();
    lap.DriverIndex = ReadUShort();

    uint8_t splits = (uint8_t)ReadByte();
    for (uint8_t i = 0; i < splits; i++) {
        lap.Splits.push_back(ReadInt());
    }

    lap.IsInvalid = ReadByte() > 0;
    lap.IsValidForBest = ReadByte() > 0;

    bool IsOutLap = ReadByte() > 0;
    bool IsInLap = ReadByte() > 0;

    if (IsOutLap)
        lap.Type = Outlap;
    else if (IsInLap)
        lap.Type = Inlap;
    else
        lap.Type = Regular;

    while (lap.Splits.size() < 3) {
        lap.Splits.push_back(-1);
    }

    for (size_t i = 0; i < lap.Splits.size(); i++) {
        if (lap.Splits[i] == 2147483647) {
            lap.Splits[i] = -1;
        }
    }

    return lap;
}