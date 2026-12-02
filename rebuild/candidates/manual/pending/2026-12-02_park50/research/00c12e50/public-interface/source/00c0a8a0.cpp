// Leaf: ?OverrideGainFaderSend@CEventPlayOptions@LHA@@QAEXI_N@Z
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

void __fastcall SetMaskBit16(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AEE0

void LHA::CEventPlayOptions::OverrideGainFaderSend(unsigned int index, bool set)
{
    SetMaskBit16(index, set, &Params.GainSendFaders, &WhichGainSendFaders);
}
