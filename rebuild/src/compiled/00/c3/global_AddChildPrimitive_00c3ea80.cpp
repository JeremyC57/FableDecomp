// CSalPlatform::GetSpeakerSeparation() const -- GameCODA: 0 in this build
// Leaf: ?GetSpeakerSeparation@CSalPlatform@@QBEHXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EA80, 3 bytes (`xor eax,eax ; ret`), equal to GameCODA SDK 2.10 CODAApi.lib SalPlatform.obj. Caller 0x00C33590.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
#include "engine/CSalPlatform.h"

int CSalPlatform::GetSpeakerSeparation() const
{
    return 0;
}
