// CDSoundAccelerationQuery::FindDeviceInterfaceCallback(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* description, void* context) -- the
//   DirectSound private-property enumeration callback of FindDeviceInterface: for a render device whose id is the requested one (or the first,
//   when the request is the null GUID) it records the id and copies the device's driver interface path into the owner (at most 259 characters,
//   then terminated) and stops the enumeration (FALSE); otherwise it continues (TRUE)
// Leaf: ?FindDeviceInterfaceCallback@CDSoundAccelerationQuery@@SGHPAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5DAA0, 129 bytes, `__stdcall`, `ret 8`. Callees: strncpy (0x00BFE9C2); data: the null GUID __uuidof(0)
//   0x012B8FF4 (the GameCODA SalOutputKS.obj datum the caller and the landed twin dsEnumDevices 0x00C5E220 also read). The GUID tests are the
//   inline IsEqualGUID (memcmp, `repe cmpsd`).
// New manifest row (missing-code inventory, MC3 hold; kit LF2_DSACCEL_1): no manifest line held it; the landed FindDeviceInterface 0x00C5DB40 passes
//   it as DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA::Callback. Name: descriptive (libpk / GameCODA: no PDB, RTTI or string names it), the
//   spelling the caller binds; the parameter is dsound.h's tag, as dsEnumDevices spells it. Layout: dsound.h
//   DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA (DataFlow +4, DeviceId +8, Interface +0x20); the context is the shared header's
//   CDSoundAccelerationQuery::SEnumContext {GUID DeviceGuid; owner +0x10}; the path is the owner's 260-byte buffer at +0.
struct _GUID {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
};
#define FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE
#include "engine/CDSoundAccelerationQuery.h"
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned int bytes);
#pragma intrinsic(memcmp)
extern "C" char* __cdecl strncpy(char* dest, const char* source, unsigned int count);   // 0x00BFE9C2

struct _DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA {
    int           Type;                                 // +0x00 DIRECTSOUNDDEVICE_TYPE
    int           DataFlow;                             // +0x04 DIRECTSOUNDDEVICE_DATAFLOW (0 = render)
    _GUID         DeviceId;                             // +0x08
    char*         Description;                          // +0x18
    char*         Module;                               // +0x1c
    char*         Interface;                            // +0x20
    unsigned long WaveDeviceId;                         // +0x24
};

int __stdcall CDSoundAccelerationQuery::FindDeviceInterfaceCallback(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* description, void* context)
{
    if (description->DataFlow == 0) {
        SEnumContext* enumContext = (SEnumContext*)context;
        if (!memcmp(&enumContext->DeviceGuid, &__uuidof(0), sizeof(_GUID)) || !memcmp(&enumContext->DeviceGuid, &description->DeviceId, sizeof(_GUID))) {
            enumContext->DeviceGuid = description->DeviceId;
            strncpy(enumContext->Owner->m_deviceInterfacePath, description->Interface, sizeof(enumContext->Owner->m_deviceInterfacePath) - 1);
            enumContext->Owner->m_deviceInterfacePath[sizeof(enumContext->Owner->m_deviceInterfacePath) - 1] = 0;
            return 0;                                   // FALSE: stop
        }
    }
    return 1;                                           // TRUE: continue
}
