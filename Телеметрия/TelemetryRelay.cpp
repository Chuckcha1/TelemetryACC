#include<stdio.h>
#include<stdint.h>
#include<winsock.h>
#include <vector>
#include<iostream>
#pragma comment(lib, "ws2_32.lib")


int main() {
	WSADATA wsa;
	sockaddr_in server;
	sockaddr_in sender;
	sockaddr_in localhost;
	std::vector<uint8_t> buffer(2048);
	

	int senderSize = sizeof(sender);
	localhost.sin_family = AF_INET;
	localhost.sin_port = htons(2000);
	localhost.sin_addr.s_addr = INADDR_ANY;

	server.sin_family = AF_INET;
	server.sin_port = htons(9600);
	server.sin_addr.s_addr = INADDR_ANY;

	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
	{
		std::cout << "Неудачный запуск.";
		return 0;
	}
	std::cout << "Запуск проведен успешно";
	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (bind(sock, (sockaddr*)&localhost, sizeof(localhost)) < 0) {
		std::cout << "SOCKET_ERROR.";
		closesocket(sock);
		WSACleanup();
		return 1;
	}
	recvfrom(sock, reinterpret_cast<char*>(buffer.data()), static_cast<int>(buffer.size()), 0, reinterpret_cast<sockaddr*>(&sender), &senderSize);
	sendto(sock, reinterpret_cast<const char*>(buffer.data()), static_cast<int>(buffer.size()), 0, reinterpret_cast<sockaddr*>(&server), sizeof(server));

	closesocket(sock);
	WSACleanup();
	return 1;
}