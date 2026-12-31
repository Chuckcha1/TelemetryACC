#include "BaseSenders.h"
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

using namespace std; // В .cpp файле использовать namespace std уже можно и безопасно

//PackagePreparator

unsigned char PackagePreparator::cid = 0;

void PackagePreparator::BufferInsertInt(int value) {
    sendbuffer.insert(sendbuffer.end(), reinterpret_cast<uint8_t*>(&value),
        reinterpret_cast<uint8_t*>(&value) + sizeof(value));
}

void PackagePreparator::BufferInsertByte(uint8_t value) {
    sendbuffer.push_back(value);
}

void PackagePreparator::BufferInsertShort(uint16_t value) {
    sendbuffer.insert(sendbuffer.end(), reinterpret_cast<uint8_t*>(&value),
        reinterpret_cast<uint8_t*>(&value) + sizeof(value));
}

void PackagePreparator::BufferInsertString(const string& value) {
    uint16_t length = static_cast<uint16_t>(value.size());
    BufferInsertShort(length);
    sendbuffer.insert(sendbuffer.end(), value.begin(), value.end());
}
void PackagePreparator::PreparePackage() {
    BufferInsertByte(1);
    BufferInsertByte(4);
    BufferInsertString("DintyuTelemetry");
    BufferInsertString("bypass");
    BufferInsertInt(100);
    BufferInsertString("");
}


//PackageSender

PackageSender::PackageSender(PackagePreparator& pckg) : recvbuffer(4096), senderSize(sizeof(sender)), sock(INVALID_SOCKET), pckg_(pckg) {
    pckg_.PreparePackage();
}

void PackageSender::Initialize() {
    server.sin_family = AF_INET;
    server.sin_port = htons(1000);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Failed to start." << endl;
        return;
    }
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    cout << "Succeeded to start..." << endl;
}

void PackageSender::SendPackage() {
    if (sendto(sock, reinterpret_cast<const char*>(pckg_.GetBuffer().data()),
        static_cast<int>(pckg_.GetBuffer().size()), 0,
        reinterpret_cast<sockaddr*>(&server), sizeof(server)) < 0) {
        cout << "Failed to sendpackage." << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return;
    }
    cout << "Suceeded to send package..." << endl;
}

bool PackageSender::ReceivePackage() {

    recvbuffer.resize(4096);

    bytesReceived = recvfrom(sock, reinterpret_cast<char*>(recvbuffer.data()),
        static_cast<int>(recvbuffer.size()), 0,
        reinterpret_cast<sockaddr*>(&sender), &senderSize);
    if (bytesReceived < 0) {
        cout << "Failed to fetch." << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return false;
    }
    recvbuffer.resize(bytesReceived);
    cout << "Suceeded to fetch..." << endl;
    return true;
}

void PackageSender::CloseSocket() {
    if (sock != INVALID_SOCKET) {
        closesocket(sock);
        sock = INVALID_SOCKET;
        WSACleanup();
    }
}