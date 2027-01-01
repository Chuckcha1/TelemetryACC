#pragma once
#include <vector>
#include <string>
#include <map>
#include "Enums.h"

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
struct DriverInfo {
    std::string FirstName;
    std::string LastName;
    std::string ShortName;
    DriverCategories Category;
    Nationalities DrNationality;
};
struct TrackData {
public:
    std::string TrackName{};
    int TrackID = 0;
    float TrackMeters = 0;
    std::map<std::string, std::vector<std::string>> CameraSets;
    std::vector<std::string> HUDPages;
};
struct CarInfo {
    uint16_t CarIndex;
    uint8_t CarModelType;
    std::string TeamName;
    uint32_t RaceNumber;
    uint8_t CupCategory;
    uint32_t CurrentDriverIndex;
    std::vector<DriverInfo>Drivers;
    Nationalities Nationality;
};