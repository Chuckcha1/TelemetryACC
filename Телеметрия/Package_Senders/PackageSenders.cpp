#include <vector>
#include <stdint.h>
#include "PackageSenders.h"

using namespace std;

////REQUEST_ENTRY_LIST
//EntryListSender::EntryListSender() {
//    ConnectionId = cid;
//}
//void EntryListSender::PreparePackage() {
//    sendbuffer.clear();
//    EntryListSender::BufferInsertByte(10);
//    EntryListSender::BufferInsertByte(ConnectionId);
//}



//UNREGISTER_COMMAND_APPLICATION
void UnRegPackageSender::PreparePackage() {
    sendbuffer.clear();
    BufferInsertByte(9);
}
