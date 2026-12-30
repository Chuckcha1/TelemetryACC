#include<stdio.h>
#include<stdint.h>
#include<winsock2.h>
#include <vector>
#include <iostream>
#include <chrono>  // КРИТИЧЕСКИ ВАЖНО: для работы со временем (seconds, milliseconds)
#include <thread>  // КРИТИЧЕСКИ ВАЖНО: для функции sleep_for
#include "Package_Initialziers/BaseParser.h"	
#include "Package_Initialziers/Parsers.h"
#include "Package_Senders/BaseSenders.h"
#include "Package_Senders/PackageSenders.h"
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int Distribute(PackageSender& sender) {
	switch (sender.GetBuffer()[0]) {
		case 1: {
			//REGISTRATION_RESULT
			RegPackageReader regReader(sender.GetBuffer());
			regReader.Initialize();
			if (regReader.ConnectionChecker() == -1) {
				sender.CloseSocket();
				return -1;
			}
			PackagePreparator preparator;
			preparator.SetConnectionID(regReader.GetConnectionID());
			regReader.Displayer();
			return 0;
		}
		case 2: {
			//REALTIME_UPDATE
			RealTimeUpdate realTimeUpdate(sender.GetBuffer());
			realTimeUpdate.Initialize();
			realTimeUpdate.Displayer();
			return 0;
		}
		case 3: {
			//REALTIME_CAR_UPDATE
			RealTimeCarUpdate realTimeCarUpdate(sender.GetBuffer());
			realTimeCarUpdate.Initialize();
			realTimeCarUpdate.Displayer();
			return 0;
		}
		case 4: {
			//ENTRY_LIST
			EntryListSender enlistSender;
			enlistSender.PreparePackage();
		}
		case 5:
			//TRACK_DATA

		case 9: {
			//UNREGISTER_COMMAND_APPLICATION - ЭТО СЕНДЕР!!
			
			//UnRegPackageReader unRegReader(sender.GetBuffer());
			//unRegReader.Initialize();
			//sender.CloseSocket();
			//return 0;
		}
		case 10: {
			//REQUEST_ENTRY_LIST
			
			return 0;
		}
		default: {
			cout << "Unknown/empty package. Disrubition halted.";
			return -1;
		}
	}
}

int main() {
	PackageSender sender;
	sender.Initialize();
	sender.SendPackage();
	sender.ReceivePackage();
	for (int i = 0; i < 20; i++)
	{
		printf("%02X ", sender.GetBuffer()[i]);
	}
	cout << endl;
	while (true) {
		//Добавить отправки пакетов с запросами на получение данных и закончить парсеры; Добавить описание InBoundMessageTypes и OutBoundMessageTypes
		//Закончить перекладывать ебанные файлики - закончено. В будущем можно разделить/переделать BaseParser
		if (Distribute(sender) == -1) {
			return -1;
		}
		sender.ReceivePackage();
		Distribute(sender);
		std::this_thread::sleep_for(std::chrono::seconds(3));
		std::system("cls");
		
	}
	return 1;
}