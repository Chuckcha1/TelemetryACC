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
			regReader.~RegPackageReader();
			preparator.~PackagePreparator();
			return 0;
		}
		case 2: {
			//REALTIME_UPDATE
			RealTimeUpdate realTimeUpdate(sender.GetBuffer());
			realTimeUpdate.Initialize();
			realTimeUpdate.Displayer();
			realTimeUpdate.~RealTimeUpdate();
			return 0;
		}
		case 3: {
			//REALTIME_CAR_UPDATE
			RealTimeCarUpdate realTimeCarUpdate(sender.GetBuffer());
			realTimeCarUpdate.Initialize();
			realTimeCarUpdate.Displayer();
			realTimeCarUpdate.~RealTimeCarUpdate();
			return 0;
		}
		case 4: {
			//ENTRY_LIST
			EntryListReader entryListReader(sender.GetBuffer());
			entryListReader.Initialize();
			
		}
		case 5:
			//TRACK_DATA
			return 0;
		case 6:
			//ENTRY_LIST_CAR
			return 0;
		case 7:
			//BROADCASTING_EVENT
			return 0;
		default: {
			cout << "Unknown/empty package. Disrubition halted.";
			return -1;
		}
	}
}

int main() {
	PackagePreparator start_prep;
	PackageSender distributor(start_prep);
	distributor.Initialize();
	distributor.SendPackage();
	distributor.ReceivePackage();
	for (int i = 0; i < 20; i++)
	{
		printf("%02X ", distributor.GetBuffer()[i]);
	}
	cout << endl;
	while (true) {
		//Добавить отправки пакетов с запросами на получение данных и закончить парсеры; Добавить описание InBoundMessageTypes и OutBoundMessageTypes
		//Закончить перекладывать ебанные файлики - закончено. В будущем можно разделить/переделать BaseParser
		if (Distribute(distributor) == -1) {
			return -1;
		}
		distributor.ReceivePackage();
		Distribute(distributor);
		std::this_thread::sleep_for(std::chrono::seconds(3));
		std::system("cls");
		
	}
	distributor.~PackageSender();
	UnRegPackageSender unreg;
	PackageSender cls(unreg);
	cls.SendPackage();
	return 1;
}