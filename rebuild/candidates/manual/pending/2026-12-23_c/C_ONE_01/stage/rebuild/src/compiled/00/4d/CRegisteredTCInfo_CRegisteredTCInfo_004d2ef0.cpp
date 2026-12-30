// CTCBase::CRegisteredTCInfo::CRegisteredTCInfo(CTCBase* (__fastcall* allocFunc)(CThing&), unsigned long driverType, const CCharString& name) -- record a thing-component factory: its allocator, driver type and copied name
// public: __thiscall CTCBase::CRegisteredTCInfo::CRegisteredTCInfo(CTCBase * (*)(CThing &), unsigned long, CCharString const &)
// Leaf: ??0CRegisteredTCInfo@CTCBase@@QAE@P6IPAV1@AAVCThing@@@ZKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D2EF0.
// CCharString&) @ 0x0099EC30. Called ~330 times from the thing-component registration table builder (0x004EE2B6..).
// Layout: Ego_r.pdb CRegisteredTCInfo (12 bytes): `CTCBase* (__cdecl* AllocFunc)(CThing*)` +0x00, unsigned long DriverType
// +0x04, CCharString Name +0x08; no engine header exists for it.
// Shape: the two scalar initialisers are stored around the argument loads (DriverType's store scheduled first), then the
// Name member's copy constructor runs on `esi+8`.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CTCBase.h"

CTCBase::CRegisteredTCInfo::CRegisteredTCInfo(CTCBase* (__fastcall* allocFunc)(CThing&), unsigned long driverType, const CCharString& name)
    : AllocFunc(allocFunc), DriverType(driverType), Name(name)
{
}
