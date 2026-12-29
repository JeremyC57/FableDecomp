// CSalPlatform::GetFallbackOutputConfig(COUTPUTCONFIG config) -- the next output configuration to try when this one cannot be opened: 7.1 to 5.1 to quad to stereo, then none; headphones and mono have none; any other value starts at 7.1
// Leaf: ?GetFallbackOutputConfig@CSalPlatform@@AAE?AW4COUTPUTCONFIG@@W42@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F280, 212 bytes = 0x40 code + a 5-entry dword jump table + a 128-entry byte
//   index table (row padding after it), __fastcall `ret 4` (`this` unused).
// Library: the older GameCODA fork in Fable.exe; SDK 2.10 has no such function, so the name is descriptive. Its single caller is
//   SetSWOutputConfig() 0x00C3F710, whose name and class come from the SDK (CODAApi.lib, SalPlatform.obj).
// Jump table (checked by hand against Fable.exe): index 0 -> `xor eax,eax` (cases 1, 2, 4), 1 -> 4 (case 8),
//   2 -> 8 (case 64), 3 -> 0x40 (case 128), 4 -> 0x80 (every other value in 1..128 and the `ja` default).
// Shape: a dense switch over 1..128 with a byte index table; each case its own `ret 4`.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS   // the SDK class CCodaObject (engine/CCodaObject.h)
#define FABLE_RETAIL_CSALPLATFORM_SW_OUTPUT_FALLBACK
#include "engine/CSalPlatform.h"

COUTPUTCONFIG CSalPlatform::GetFallbackOutputConfig(COUTPUTCONFIG config)
{
    switch (config) {
    case C_OUTPUT_HEADPHONES:
    case C_OUTPUT_MONO:
    case C_OUTPUT_STEREO:
        return C_OUTPUT_NONE;
    case C_OUTPUT_QUAD:
        return C_OUTPUT_STEREO;
    case C_OUTPUT_5POINT1:
        return C_OUTPUT_QUAD;
    case C_OUTPUT_7POINT1:
        return C_OUTPUT_5POINT1;
    default:
        return C_OUTPUT_7POINT1;
    }
}
