// CSalOpenAL::IsCreativeHW() -- does the library offer EAX3.0 and come from Creative
// Leaf: ?IsCreativeHW@CSalOpenAL@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C562F0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?IsCreativeHW@CSalOpenAL@@AAE_NXZ (126 bytes, the same callees and strings).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?SupportsEAX3@CAudioContext@@QAE_NXZ.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"
extern "C" int __cdecl strncmp(const char* a, const char* b, unsigned int count);   // 0x00BFEAF8
#define AL_VENDOR 0xB001

bool CSalOpenAL::IsCreativeHW()
{
    const char* vendor = (const char*)GetString(AL_VENDOR);
    if (!vendor)
        return false;
    return IsExtensionPresent("EAX3.0") && strncmp(vendor, "Creative", 8) == 0;
}
