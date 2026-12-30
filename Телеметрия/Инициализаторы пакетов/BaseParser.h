#pragma once

#include <vector>
#include <string>
#include <map>
#include <cstdint>

// winsock2.h и stdio.h здесь больше не нужны
// using namespace std; полностью удален, везде добавлен std::

enum SessionType : uint8_t {
    Practice = 0,
    Qualifying = 4,
    Superpole = 9,
    Race = 10,
    Hotlap = 11,
    Hotstint = 12,
    HotlapSuperpole = 13,
    Replay = 14
};

enum Phase : uint8_t {
    NONE = 0,
    Starting = 1,
    PreFormation = 2,
    FormationLap = 3,
    PreSession = 4,
    Session = 5,
    SessionOver = 6,
    PostSession = 7,
    ResultUI = 8
};

enum LapType : uint8_t {
    Error = 0,
    Outlap = 1,
    Regular = 2,
    Inlap = 3
};

enum CarLocation : uint8_t {
    CAR_NONE = 0, // Переименовано, так как NONE уже занят в enum Phase
    Track = 1,
    Pitlane = 2,
    PitEntry = 3,
    PitExit = 4
};

struct LapInfo {
public:
    int LapTimeMs = 0;
    std::vector<int32_t> Splits;
    uint16_t CarIndex = 0;
    uint16_t DriverIndex = 0;
    uint8_t IsInvalid = 0;
    uint8_t IsValidForBest = 0;
    LapType Type = Error;
};
struct TrackData {
public:
    std::string TrackName = 0;
    int TrackID = 0;
    float TrackMeters = 0;
    std::map<std::string, std::vector<std::string>> CameraSets;
    std::vector<std::string> HUDPages;
};

class PackageParser {
private:
    uint8_t MessageType = 0;
protected:
    int position = 0;
    std::vector<uint8_t> recvbuffer;

public:
    PackageParser() = default;
    virtual ~PackageParser() = default; // Хорошая практика: виртуальный деструктор для базового класса

    int32_t ReadInt();
    int8_t ReadByte();
    int16_t ReadShort();
    uint16_t ReadUShort();
    float ReadFloat();
    LapInfo ReadLap();

    virtual std::string ReadString() { return ""; }
    virtual void Initialize() {}
    virtual int ConnectionChecker() { return 0; }
    virtual void Displayer() {}

    const std::vector<uint8_t>& GetBuffer() const { return recvbuffer; }
};