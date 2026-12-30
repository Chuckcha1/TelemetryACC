#include <vector>
#include <iostream>
#include "Parsers.h"
#pragma comment(lib, "ws2_32.lib")
using namespace std;
//RegPackageReader
string RegPackageReader::ReadString() {
	uint16_t length = ReadShort();
	string value(
		recvbuffer.begin() + 6, recvbuffer.end());

	return value;
}
RegPackageReader::RegPackageReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
	Initialize();
}
void RegPackageReader::Initialize() {
	position = 0;
	Messagetype = ReadByte();
	ConnectionId = ReadInt();
	ConnectionSuccess = ReadByte();
	IsReadOnly = ReadByte();
	ErrorMessage = ReadString();
}
int RegPackageReader::ConnectionChecker() {
	if(ConnectionSuccess == 0) {
		cout << "Connection failed." << endl;
		cout << ErrorMessage << endl;
		return -1;
	}
	return 0;
}
void RegPackageReader::Displayer() {
	cout << "============== REGISTRATION INFO ==============" << endl;
	cout << "MessageType: " << static_cast<int>(Messagetype) << endl;
	cout << "ConnectionId: " << ConnectionId << endl;
	cout << "Connection succeeded" << endl;
	cout << "IsReadOnly: " << static_cast<int>(IsReadOnly) << endl;
}
uint32_t RegPackageReader::GetConnectionID() const {
	return ConnectionId;
}
//UnRegPackageReader
UnRegPackageReader::UnRegPackageReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void UnRegPackageReader::Initialize() {
	MessageType = ReadByte();
	cout << "Your program has been unregistered. Bye." << endl;
}
//RealTimeUpdate
string RealTimeUpdate::ReadString() {
	uint16_t length = ReadShort();
	string value(
		recvbuffer.begin() + position,
		recvbuffer.begin() + position + length);
	position += length + 1;
	return value;
}
void RealTimeUpdate::Initialize() {
	EventIndex = ReadShort();
	SessionIndex = ReadShort();
	SessionType session = static_cast<SessionType>(ReadByte());
	Phase phase = static_cast<Phase>(ReadByte());
	SessionTime = ReadFloat();
	SessionEndTime = ReadFloat();
	FocusedCarIndex = ReadInt();
	ActiveCameraSet = RealTimeUpdate::ReadString();
	ActiveCamera = RealTimeUpdate::ReadString();
	CurrentHudPage = RealTimeUpdate::ReadString();
	IsReplayPlaying = ReadByte();
	if (IsReplayPlaying) {
		ReplaySessionTime = ReadFloat();
		ReplayRemainingTime = ReadFloat();
	}
	TimeOfDay = ReadFloat();
	AmbientTemp = ReadByte();
	TrackTemp = ReadByte();
	Clouds = ReadFloat();
	RainLevel = ReadFloat();
	Wetness = ReadFloat();
	BestSessionLap = ReadLap();
}
void RealTimeUpdate::Displayer() {
	cout << "============== SESSION INFO ==============" << endl;
	cout << "EventIndex: " << EventIndex << endl;
	cout << "SessionIndex: " << SessionIndex << endl;
	cout << "SessionTime: " << SessionTime << endl;
	cout << "SessionEndTime: " << SessionEndTime << endl;
	cout << "FocusedCarIndex: " << FocusedCarIndex << endl;
	cout << "ActiveCameraSet: " << ActiveCameraSet << endl;
	cout << "ActiveCamera: " << ActiveCamera << endl;
	cout << "CurrentHudPage: " << CurrentHudPage << endl;
	cout << "IsReplayPlaying: " << static_cast<int>(IsReplayPlaying) << endl;
	if (IsReplayPlaying) {
		cout << "ReplaySessionTime: " << ReplaySessionTime << endl;
		cout << "ReplayRemainingTime: " << ReplayRemainingTime << endl;
	}
	cout << "TimeOfDay: " << TimeOfDay << endl;
	cout << "AmbientTemp: " << static_cast<int>(AmbientTemp) << endl;
	cout << "TrackTemp: " << static_cast<int>(TrackTemp) << endl;
	cout << "Clouds: " << Clouds << endl;
	cout << "RainLevel: " << RainLevel << endl;
	cout << "Wetness: " << Wetness << endl;

}
RealTimeUpdate::RealTimeUpdate(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
//RealTimeCarUpdate
RealTimeCarUpdate::RealTimeCarUpdate(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void RealTimeCarUpdate::Initialize() {
	CarIndex = ReadUShort();
	DriverIndex = ReadUShort();
	DriverCount = ReadByte();
	Gear = ReadByte() - 2;
	WorldPosX = ReadFloat();
	WorldPosY = ReadFloat();
	Yaw = ReadFloat();
	CarLocation location = static_cast<CarLocation>(ReadByte());
	Kmh = ReadUShort();
	Position = ReadUShort();
	CupPosition = ReadUShort();
	TrackPosition = ReadUShort();
	SplinePosition = ReadFloat();
	Laps = ReadShort();
	Delta = ReadInt();
	LapInfo BestSessionLap = ReadLap();
	LapInfo LastLap = ReadLap();
	LapInfo CurrentLap = ReadLap();
}
void RealTimeCarUpdate::Displayer() {
	cout << "============== CAR/DRIVER INFO ==============" << endl;
	cout << "CarIndex: " << CarIndex << endl;
	cout << "DriverIndex: " << DriverIndex << endl;
	cout << "DriverCount: " << static_cast<int>(DriverCount) << endl;
	cout << "Gear: " << static_cast<int>(Gear) << endl;
	cout << "WorldPosX: " << WorldPosX << endl;
	cout << "WorldPosY: " << WorldPosY << endl;
	cout << "Yaw: " << Yaw << endl;
	cout << "Kmh: " << Kmh << endl;
	cout << "Position: " << Position << endl;
	cout << "CupPosition: " << CupPosition << endl;
	cout << "TrackPosition: " << TrackPosition << endl;
	cout << "SplinePosition: " << SplinePosition << endl;
	cout << "Laps: " << Laps << endl;
	cout << "Delta: " << Delta << endl;
	cout << "Laps stats are to be parsed." << endl;
}
//EntryListReader
int32_t EntryListReader::connectionId = 0;

EntryListReader::EntryListReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void EntryListReader::Initialize() {
	connectionId = ReadInt();
	CarEntryCount = ReadUShort();
}
int EntryListReader::GetCarEntryCount() const {
	return CarEntryCount;
}
//TrackDataReader
TrackDataReader::TrackDataReader(const std::vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
TrackData TrackDataReader::ReadTrackData() {
	TrackData data;
	uint8_t CameraSetCount;
	uint8_t HUDPagesCount;

	data.TrackName = ReadString();
	data.TrackID = ReadInt();
	data.TrackMeters = ReadInt();
	data.TrackMeters = data.TrackMeters > 0 ? data.TrackMeters : -1;
	CameraSetCount = ReadByte();
	for (uint8_t i = 0; i < CameraSetCount; i++) {
		string CamSetName = ReadString();
		vector<string> NewVector;
		data.CameraSets.insert_or_assign(CamSetName, NewVector);

		uint8_t CameraCount = ReadByte();

		for (uint8_t i = 0; i < CameraCount; i++) {
			string CameraName = ReadString();
			data.CameraSets[CamSetName].push_back(CameraName);
		}
	}
	HUDPagesCount = ReadByte();
	for (uint8_t i = 0; i < HUDPagesCount; i++) {
		data.HUDPages.push_back(ReadString());
	}
	return data;
}
void TrackDataReader::Initialize() {
	cid = ReadInt();
	data = ReadTrackData();
}
