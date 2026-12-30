#include <vector>
#include <stdint.h>
#include "PackageSenders.h"

using namespace std;

void PackagePreparator::PreparePackage() {
    BufferInsertByte(1);
    BufferInsertByte(4);
    BufferInsertString("DintyuTelemetry");
    BufferInsertString("bypass");
    BufferInsertInt(100);
    BufferInsertString("");
}

//REQUEST_ENTRY_LIST
EntryListSender::EntryListSender() {
    ConnectionId = cid;
}
void EntryListSender::BufferInsertByte(uint8_t value) {
    sendbuffer.push_back(value);
}
void EntryListSender::PreparePackage() {
    sendbuffer.clear();
    EntryListSender::BufferInsertByte(10);
    EntryListSender::BufferInsertByte(ConnectionId);
}
