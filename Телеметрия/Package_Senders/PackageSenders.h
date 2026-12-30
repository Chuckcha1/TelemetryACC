#pragma once
#include <vector>
#include <stdint.h>
#include "BaseSenders.h"

////REQUEST_ENTRY_LIST
//class EntryListSender : public PackagePreparator {
//private:
//	uint8_t MessageType = 0;
//	uint32_t ConnectionId = 0;
//public:
//	EntryListSender();
//	void PreparePackage() override;
//};

//UNREGISTER_COMMAND_APPLICATION
class UnRegPackageSender : public PackagePreparator {
private:
	uint8_t MessageType;
public:
	void PreparePackage() override;
};
