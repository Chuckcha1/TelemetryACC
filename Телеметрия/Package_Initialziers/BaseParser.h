#pragma once

#include <vector>
#include <string>
#include <map>
#include <cstdint>
#include "Enums_Structs/Structs.h"

class PackageParser {
private:
    uint8_t MessageType = 0;
protected:
    int position = 0;
    std::vector<uint8_t> recvbuffer;
	int32_t ReadInt();
    uint8_t ReadByte();
    int16_t ReadShort();
    uint16_t ReadUShort();
    float ReadFloat();
    LapInfo ReadLap();
	std::string ReadString();

public:
    PackageParser() = default;
    virtual ~PackageParser() = default;
    virtual void Initialize(const std::vector<uint8_t>& buffer) {}
    virtual int ConnectionChecker() { return 0; }
    virtual void Displayer() {}

    const std::vector<uint8_t>& GetBuffer() const { return recvbuffer; }
};