#pragma once
#include <vector>
#include <stdint.h>
#include "BaseSenders.h"

//REGISTER_COMMAND_APPLICATION
class RegApplicationPackagePreparator : public PackagePreparator {
public:
	void PreparePackage() override;
};

//UNREGISTER_COMMAND_APPLICATION
class UnRegPackageSender : public PackagePreparator {
public:
	void PreparePackage() override;
};
