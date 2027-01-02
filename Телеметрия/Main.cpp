#include<stdio.h>
#include<stdint.h>
#include<winsock2.h>
#include <vector>
#include <iostream>
#include <chrono>
#include <thread>
#include "Package_Initialziers/PackageDispatcher.h"
#include "Package_Senders/BaseSenders.h"
#include "Package_Senders/PackageSenders.h"
#pragma comment(lib, "ws2_32.lib")
using namespace std;

//int Distribute(PackageSender& sender) {
//	//Можно сделать что-то по типу хеш-таблицы через ключ(значение первого байта) - значение (ссылка на функцию определенного парсера)
//	switch (sender.GetBuffer()[0]) {
//		case 1: {
//			//REGISTRATION_RESULT
//			RegPackageReader regReader(sender.GetBuffer());
//			regReader.Initialize();
//			if (regReader.ConnectionChecker() == -1) {
//				sender.CloseSocket();
//				return -1;
//			}
//			PackagePreparator preparator;
//			preparator.SetConnectionID(regReader.GetConnectionID());
//			regReader.Displayer();
//			return 0;
//		}
//		case 2: {
//			//REALTIME_UPDATE
//			RealTimeUpdateReader realTimeUpdateReader(sender.GetBuffer());
//			realTimeUpdateReader.Initialize();
//			realTimeUpdateReader.Displayer();
//			return 0;
//		}
//		case 3: {
//			//REALTIME_CAR_UPDATE
//			RealTimeCarUpdateReader realTimeCarUpdateReader(sender.GetBuffer());
//			realTimeCarUpdateReader.Initialize();
//			realTimeCarUpdateReader.Displayer();
//			return 0;
//		}
//		case 4: {
//			//ENTRY_LIST
//			EntryListReader entryListReader(sender.GetBuffer());
//			entryListReader.Initialize();
//			return 0;
//		}
//		case 5: {
//			//TRACK_DATA
//			TrackDataReader trackDataReader(sender.GetBuffer());
//			trackDataReader.Initialize();
//			return 0;
//		}
//		case 6: {
//			//ENTRY_LIST_CAR
//			EntryListCarReader entryListCarReader(sender.GetBuffer());
//			entryListCarReader.Initialize();
//			return 0;
//		}
//		case 7: {
//			//BROADCASTING_EVENT
//			return 0;
//		}
//		default: {
//			cout << "Unknown/empty package. Disrubition halted.";
//			return -1;
//		}
//	}
//}
bool IsKeyPressed() {
	static bool wasPressed = false;

	bool isPressed = (GetAsyncKeyState('E') & 0x8000) != 0;
	bool justPressed = isPressed && !wasPressed;

	wasPressed = isPressed;

	return justPressed;
}

int main() {
	RegApplicationPackagePreparator start_prep;
	PackageSender distributor(start_prep);
	distributor.Initialize();
	distributor.SendPackage();
	PackageDispatcher dispatcher;
	while (true) {
		try {
			if (!distributor.ReceivePackage())
				break;
			if (!dispatcher.Dispatch(distributor.GetBuffer())) {
				cerr << "Unknown package ID: "
					<< static_cast<int>(distributor.GetBuffer()[0])
					<< endl;
			}
			cout << "Press E to exit..." << endl;
		}
		catch (const runtime_error& error) {
			cerr << "Package parsing error: "
				<< error.what() << endl;
			break;
		}
		if (IsKeyPressed())
			break;
		/*this_thread::sleep_for(std::chrono::seconds(3));*/
		system("cls");
	}
	UnRegPackageSender unreg;
	PackageSender cls(unreg);

	cls.Initialize();
	cls.SendPackage();
	cls.CloseSocket();
	return 1;
}