// CAudioParamBlock::GetGainValue(unsigned long index) -- slot 2 of the libpk audio parameter block (table 0x012B1E84): under the
//   global libpk lock, the current value of ramped gain index (wrapped into [-pi, pi) when the gain is an angle), 0.0 for index >= 16.
// Leaf: ?GetGainValue@CAudioParamBlock@@UAEMK@Z
// Flags: /EHsc
#define FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS
#include "libpk/CAudioParamBlock.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_settingsLock;          // 0x0143BB14

float CAudioParamBlock::GetGainValue(unsigned long index)
{
    PKCProtectionInstance lock(&g_settingsLock);
    if (index >= 16)
        return 0.0f;
    CRampedParam& gain = m_gains[index];
    const float value = gain.m_value;
    return gain.m_bAngle ?
        (value >= 3.1415927410125732f ? value - 6.2831854820251465f :
         (value < -3.1415927410125732f ? value + 6.2831854820251465f : value)) : value;
}
