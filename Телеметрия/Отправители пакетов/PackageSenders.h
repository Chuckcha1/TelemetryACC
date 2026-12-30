#pragma once
#include <vector>
#include <stdint.h>
#include "BaseSenders.h"

class EntryListSender : public PackagePreparator {
private:
	uint8_t MessageType = 0;
	uint32_t ConnectionId = 0;
public:
	EntryListSender();
	void PreparePackage() override;
	void BufferInsertByte(uint8_t value);
};
