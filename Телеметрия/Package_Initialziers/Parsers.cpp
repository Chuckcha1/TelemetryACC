#include <vector>
#include <iostream>
#include "Parsers.h"
#include <iomanip>
#pragma comment(lib, "ws2_32.lib")
using namespace std;
//RegPackageReader
uint32_t RegPackageReader::ConnectionId = 0;

RegPackageReader::RegPackageReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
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
uint32_t RegPackageReader::GetConnectionID(){
	return ConnectionId;
}
//RealTimeUpdateReader
void RealTimeUpdateReader::Initialize() {
	recvbuffer.erase(recvbuffer.begin());
	EventIndex = ReadUShort();
	SessionIndex = ReadUShort();
	this->session = static_cast<SessionType>(ReadByte());
	this->phase = static_cast<Phase>(ReadByte());
	SessionTime = ReadFloat();
	SessionEndTime = ReadFloat();
	FocusedCarIndex = ReadInt();
	ActiveCameraSet = ReadString();
	ActiveCamera = ReadString();
	CurrentHudPage = ReadString();
	IsReplayPlaying = ReadByte();
	if (IsReplayPlaying) {
		ReplaySessionTime = ReadFloat();
		ReplayRemainingTime = ReadFloat();
	}
	TimeOfDay = ReadFloat();
	AmbientTemp = ReadByte();
	TrackTemp = ReadByte();
	Clouds = ReadByte() / 10.0f;
	RainLevel = ReadByte() / 10.0f;
	Wetness = ReadByte() / 10.0f;
	BestSessionLap = ReadLap();

	
}
void RealTimeUpdateReader::Displayer() {
	double totalSeconds = TimeOfDay / 1000.0;
	int hours = static_cast<int>(totalSeconds / 3600);
	int minutes = static_cast<int>(totalSeconds / 60) % 60;
	double seconds = totalSeconds - hours * 3600 - minutes * 60;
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
	cout << "TimeOfDay: "
		<< setfill('0') << setw(2) << hours << ":"
		<< setw(2) << minutes << ":"
		<< fixed << setprecision(3) << setw(6) << seconds
		<< endl;
	cout << "TrackTemp: " << static_cast<int>(TrackTemp) << endl;
	cout << "Clouds: " << Clouds << endl;
	cout << "RainLevel: " << RainLevel << endl;
	cout << "Wetness: " << Wetness << endl;

}
RealTimeUpdateReader::RealTimeUpdateReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
//RealTimeCarUpdateReader
RealTimeCarUpdateReader::RealTimeCarUpdateReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void RealTimeCarUpdateReader::Initialize() {
	recvbuffer.erase(recvbuffer.begin());
	CarIndex = ReadUShort();
	DriverIndex = ReadUShort();
	DriverCount = ReadByte();
	Gear = (int8_t)ReadByte() - 1;
	WorldPosX = ReadFloat();
	WorldPosY = ReadFloat();
	Yaw = ReadFloat();
	this->location = static_cast<CarLocation>(ReadByte());
	Kmh = ReadUShort();
	Position = ReadUShort();
	CupPosition = ReadUShort();
	TrackPosition = ReadUShort();
	SplinePosition = ReadFloat();
	Laps = ReadShort();
	Delta = ReadInt();
	this->BestSessionLap = ReadLap();
	this->LastLap = ReadLap();
	this->CurrentLap = ReadLap();
}
void RealTimeCarUpdateReader::Displayer() {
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
	data.TrackMeters = ReadFloat();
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
	recvbuffer.erase(recvbuffer.begin());
	cid = ReadInt();
	data = ReadTrackData();
}

//EntryListReader
int32_t EntryListReader::connectionId = RegPackageReader::GetConnectionID();
std::vector<CarInfo> EntryListReader::Cars;

EntryListReader::EntryListReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void EntryListReader::Initialize() {
	recvbuffer.erase(recvbuffer.begin());
	Cars.clear();
	connectionId = ReadInt();
	CarEntryCount = ReadUShort();
	if (CarEntryCount > 0) {
		for (uint16_t i = 0; i < CarEntryCount; i++) {
			Cars.push_back(CarInfo{ .CarIndex = ReadUShort() });
		}
	}
}
//EntryListCarReader
EntryListCarReader::EntryListCarReader(const vector<uint8_t>& buffer) {
	recvbuffer = buffer;
}
void EntryListCarReader::Initialize() {
	// Эта строка нужна, так как первый байт уже считывается дистрибьютером, но в инициализаторе все еще учитывается, что приводит к сдвигу данных
	recvbuffer.erase(recvbuffer.begin()); 
	
	carId = ReadUShort();

	//Находит в векторе Cars машину, имеющую данный carId. Работает по принципу, схожему с FirstOrDefault(). Возвращает it = EntryListReader::Cars.end() в случае неудачи
	auto it = std::ranges::find_if(EntryListReader::Cars, [this](const CarInfo& car) { return car.CarIndex == this->carId; });  
	if (it == EntryListReader::Cars.end()) {
		return;
	}

	it->CarModelType = ReadByte();																				               
	it->TeamName = ReadString();																							   
	it->RaceNumber = ReadInt();
	it->CupCategory = ReadByte(); // Cup: Overall/Pro = 0, ProAm = 1, Am = 2, Silver = 3, National = 4
	it->CurrentDriverIndex = ReadByte();
	it->Nationality = (Nationalities)ReadUShort();

	it->Drivers.clear(); //Чтобы не дублировать пилотов
	DriversOnCarCount = ReadByte();
	for (uint8_t i = 0; i < DriversOnCarCount; i++) {
		DriverInfo driver;
		driver.FirstName = ReadString();
		driver.LastName = ReadString();
		driver.ShortName = ReadString();
		driver.Category = (DriverCategories)ReadByte(); // Platinum = 3, Gold = 2, Silver = 1, Bronze = 0
		driver.DrNationality = (Nationalities)ReadUShort();
		it->Drivers.push_back(driver);
	}
}
