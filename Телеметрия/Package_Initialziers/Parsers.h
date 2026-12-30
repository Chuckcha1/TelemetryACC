#include<stdint.h>
#include <vector>
#include "BaseParser.h"
#pragma once
class RegPackageReader : public PackageParser {
private:
	uint8_t Messagetype;
	static uint32_t ConnectionId;
	uint8_t ConnectionSuccess;
	uint8_t IsReadOnly;
	std::string ErrorMessage;

public:
	std::string ReadString() override;
	RegPackageReader(const std::vector<uint8_t>& buffer);
	void Initialize() override;
	int ConnectionChecker() override;
	void Displayer() override;
	static uint32_t GetConnectionID();
};
class RealTimeUpdate : public PackageParser {
private:
	
	// Общие данные:
	uint16_t EventIndex;
	uint16_t SessionIndex;
	
	float SessionTime;
	float SessionEndTime;

	uint32_t FocusedCarIndex;

	// Меню/Камера:
	std::string ActiveCameraSet;

	std::string ActiveCamera;

	std::string CurrentHudPage;
	
	// Хар-ки повтора:
	uint8_t IsReplayPlaying;
	float ReplaySessionTime;
	float ReplayRemainingTime;

	// Погодные условия:
	float TimeOfDay;
	uint8_t AmbientTemp;
	uint8_t TrackTemp;
	float Clouds;
	float RainLevel;
	float Wetness;
	
	// Данные круга:
	LapInfo BestSessionLap;
public:
	RealTimeUpdate(const std::vector<uint8_t>& buffer);
	std::string ReadString() override;
	void Initialize() override;
	void Displayer() override;
};
class RealTimeCarUpdate : public PackageParser {
private:
	uint8_t DriverCount;
	uint8_t Gear;
	uint16_t TrackPosition;
	uint16_t CarIndex;
	uint16_t DriverIndex;
	uint16_t Laps;
	uint16_t Kmh;
	uint16_t Position;
	uint16_t CupPosition;
	uint32_t Delta;
	float WorldPosX;
	float WorldPosY;
	float Yaw;
	float SplinePosition;
	LapInfo BestSessionLap;
	LapInfo LastLap;
	LapInfo CurrentLap;
public:
	RealTimeCarUpdate(const std::vector<uint8_t>& buffer);
	void Initialize() override;
	void Displayer() override;
};
class TrackDataReader : PackageParser {
private:
	uint32_t cid;
	TrackData data;
public:
	TrackDataReader(const std::vector<uint8_t>& buffer);
	void Initialize() override;
	TrackData ReadTrackData();
};
class EntryListReader : public PackageParser {
private:
	static int32_t connectionId;
	uint16_t CarEntryCount;
public:
	static std::vector<CarInfo> Cars;
	EntryListReader(const std::vector<uint8_t>& buffer);
	void Initialize() override;
	static std::vector<CarInfo> GetCars() { return Cars; }
};
class EntryListCarReader : PackageParser {
private:
	uint16_t carId;
	CarInfo carInfo;
	uint8_t DriversOnCarCount;
	std::vector<DriverInfo> Drivers;
	std::vector<CarInfo> Cars = EntryListReader::GetCars();
public:
	EntryListCarReader(const std::vector<uint8_t>& buffer);
	void Initialize() override;
};