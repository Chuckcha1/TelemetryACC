#include "BaseParser.h"
#include <cstring> // Для memcpy
#include <stdexcept>

using namespace std;

int32_t PackageParser::ReadInt() {
    int32_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw std::runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    
    position += sizeof(value);
    return value;
}

int8_t PackageParser::ReadByte() {
    int8_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw std::runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

int16_t PackageParser::ReadShort() {
    int16_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw std::runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

uint16_t PackageParser::ReadUShort() {
    uint16_t value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw std::runtime_error("Attempt to read past the end of package buffer!");
    }
    memcpy(&value, recvbuffer.data() + position, sizeof(value));
    position += sizeof(value);
    return value;
}

float PackageParser::ReadFloat() {
    float value;
    if (position > recvbuffer.size() || sizeof(value) > recvbuffer.size() - position)
    {
        throw std::runtime_error("Attempt to read past the end of package buffer!");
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
        throw std::runtime_error("Attempt to read past the end of package buffer!");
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
    lap.CarIndex = ReadShort();
    lap.DriverIndex = ReadShort();

    uint8_t splits = ReadByte();
    for (uint8_t i = 0; i < splits; i++) {
        lap.Splits.push_back(ReadInt());
    }

    lap.IsInvalid = ReadByte();
    lap.IsValidForBest = ReadByte();

    uint8_t IsOutLap = ReadByte();
    uint8_t IsInLap = ReadByte();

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