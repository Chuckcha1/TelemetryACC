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
	RegPackageReader() = default;
	void Initialize(const std::vector<uint8_t>& buffer) override;
	int ConnectionChecker() override;
	void Displayer() override;
	static uint32_t GetConnectionID();
};
class RealTimeUpdateReader : public PackageParser {
private:
	
	// Общие данные:
	uint16_t EventIndex;
	uint16_t SessionIndex;
	
	float SessionTime;
	float SessionEndTime;

	Phase phase;
	SessionType session;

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
	RealTimeUpdateReader() = default;
	void Initialize(const std::vector<uint8_t>& buffer) override;
	void Displayer() override;
};
class RealTimeCarUpdateReader : public PackageParser {
private:
	uint8_t DriverCount;
	int8_t Gear;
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
	CarLocation location;
	LapInfo BestSessionLap;
	LapInfo LastLap;
	LapInfo CurrentLap;
public:
	RealTimeCarUpdateReader() = default;
	void Initialize(const std::vector<uint8_t>& buffer) override;
	void Displayer() override;
};
class TrackDataReader : public PackageParser {
private:
	uint32_t cid;
	TrackData data;
	uint8_t CameraSetCount;
public:
	TrackDataReader() = default;
	TrackData ReadTrackData();
	void Initialize(const std::vector<uint8_t>& buffer) override;
	void Displayer() override;
	
};
class EntryListReader : public PackageParser {
private:
	static int32_t connectionId;
	uint16_t CarEntryCount;
public:
	EntryListReader() = default;
	static std::vector<CarInfo> Cars;
	static std::vector<CarInfo> GetCars() { return Cars; }
	void Initialize(const std::vector<uint8_t>& buffer) override;
	void Displayer() override;
};
class EntryListCarReader : public PackageParser {
private:
	uint16_t carId;
	CarInfo carInfo;
	uint8_t DriversOnCarCount;
public:
	EntryListCarReader() = default;
	void Initialize(const std::vector<uint8_t>& buffer) override;
	void Displayer() override;
};