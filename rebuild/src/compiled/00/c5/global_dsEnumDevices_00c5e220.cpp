// dsEnumDevices(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* pDsdd, void* lpContext) -- the DirectSound private-property enumeration callback
//   of CSalOutputKS::Create: for a render device whose id is the requested one (or the first, when the request is the null GUID) it records the id
//   and the device's KS interface path (at most 259 characters, then terminated) and stops the enumeration (FALSE); otherwise it continues (TRUE)
// Leaf: ?dsEnumDevices@@YGHPAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5E220, 126 bytes, `__stdcall`, `ret 8`. Callees: strncpy (0x00BFE9C2); data: the null GUID __uuidof(0)
//   0x012B8FF4 (the GameCODA SalOutputKS.obj datum the landed 0x00C5E4E0 also binds). The GUID tests are the inline IsEqualGUID (memcmp, `repe cmpsd`).
// New manifest row (missing-code inventory, kit MC3_CALLBACK_2): no manifest line held it; the landed CSalOutputKS::Create 0x00C5E4E0 passes it as
//   DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA::Callback. Name: the spelling the landed caller binds, a file-static of the GameCODA SDK TU
//   (descriptive: no PDB names it). Layout: dsound.h DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA (DataFlow +4, DeviceId +8, Interface +0x20);
//   the context is the caller's DeviceDescription {GUID DeviceId; char Interface[260];}.
#include "engine/CSalOutputKS.h"
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned int bytes);
#pragma intrinsic(memcmp)
extern "C" char* __cdecl strncpy(char* dest, const char* source, unsigned int count);   // 0x00BFE9C2

typedef struct _DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA {
    int   Type;                                         // +0x00 DIRECTSOUNDDEVICE_TYPE
    int   DataFlow;                                     // +0x04 DIRECTSOUNDDEVICE_DATAFLOW (0 = render)
    GUID  DeviceId;                                     // +0x08
    char* Description;                                  // +0x18
    char* Module;                                       // +0x1c
    char* Interface;                                    // +0x20
    unsigned long WaveDeviceId;                         // +0x24
} DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA;

struct DeviceDescription {
    GUID DeviceId;                                      // +0x00
    char Interface[260];                                // +0x10
};

BOOL __stdcall dsEnumDevices(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* pDsdd, void* lpContext)
{
    if (pDsdd->DataFlow == 0) {
        DeviceDescription* pDesc = (DeviceDescription*)lpContext;
        if (!memcmp(&pDesc->DeviceId, &__uuidof(0), sizeof(GUID)) || !memcmp(&pDesc->DeviceId, &pDsdd->DeviceId, sizeof(GUID))) {
            pDesc->DeviceId = pDsdd->DeviceId;
            strncpy(pDesc->Interface, pDsdd->Interface, sizeof(pDesc->Interface) - 1);
            pDesc->Interface[sizeof(pDesc->Interface) - 1] = 0;
            return 0;                                       // FALSE: stop
        }
    }
    return 1;                                           // TRUE: continue
}
