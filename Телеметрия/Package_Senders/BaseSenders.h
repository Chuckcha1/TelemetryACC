#pragma once

#include <vector>
#include <string>
#include <cstdint>


class PackagePreparator {
public:
    virtual void BufferInsertInt(int value);
    virtual void BufferInsertByte(uint8_t value);
    virtual void BufferInsertShort(uint16_t value);
    virtual void BufferInsertString(const std::string& value); // Передача по ссылке, чтобы не копировать строку
    virtual void PreparePackage();

    // Короткий геттер можно оставить прямо тут
    const std::vector<uint8_t>& GetBuffer() const { return sendbuffer; }
    void SetConnectionID(uint8_t conID) { cid = conID; }

    PackagePreparator() = default;
    virtual ~PackagePreparator() = default;
protected:
    static std::vector<uint8_t> sendbuffer;
    static uint8_t cid;
};

#include <winsock2.h> 

class PackageSender {
private:
    WSADATA wsa;
    sockaddr_in server;
    sockaddr_in sender;
    std::vector<uint8_t> recvbuffer;
    int senderSize;
    SOCKET sock;
    PackagePreparator pckg_;

public:
    int bytesReceived = 0;

    PackageSender(PackagePreparator& pckg);
    ~PackageSender() = default;
    const std::vector<uint8_t>& GetBuffer() const { return recvbuffer; }

    void Initialize();
    void SendPackage();
    void ReceivePackage();
    void CloseSocket();
};