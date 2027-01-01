#include <vector>
#include <stdint.h>
#include "PackageSenders.h"

using namespace std;

////REGISTER_COMMAND_APPLICATION
void RegApplicationPackagePreparator::PreparePackage() {
    sendbuffer.clear();
    BufferInsertByte(1);
    BufferInsertByte(4);
    BufferInsertString("DintyuTelemetry");
    BufferInsertString("bypass");
    BufferInsertInt(100);
    BufferInsertString("");
}


//UNREGISTER_COMMAND_APPLICATION
void UnRegPackageSender::PreparePackage() {
    sendbuffer.clear();
    BufferInsertByte(9);
}
