// Leaf: ?OverridePitchFaderSend@CEventPlayOptions@LHA@@QAEXI_N@Z
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

void __fastcall SetMaskBit8(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AF00

void LHA::CEventPlayOptions::OverridePitchFaderSend(unsigned int index, bool set)
{
    SetMaskBit8(index, set, &Params.PitchSendFaders, &WhichPitchSendFaders);
}
