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
		/*system("cls");*/
	}
	UnRegPackageSender unreg;
	PackageSender cls(unreg);

	cls.Initialize();
	cls.SendPackage();
	cls.CloseSocket();
	return 1;
}