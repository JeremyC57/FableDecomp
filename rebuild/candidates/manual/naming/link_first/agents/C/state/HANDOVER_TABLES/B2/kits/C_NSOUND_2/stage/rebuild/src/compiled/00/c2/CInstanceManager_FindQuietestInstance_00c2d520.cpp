// CInstanceManager::FindQuietestInstance() -- of the busy instances, return the one whose volume (the +0x138 ramped value, angle-wrapped when flagged) is lowest; null when both are idle
// Leaf: ?FindQuietestInstance@CInstanceManager@@QAEPAVCInstance@@XZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D520, length 192 bytes (181 + int3 padding), __fastcall, plain `ret`.
// Caller: Assign @ 0x00C2D5E0 (call 0x00C2D62D: the instance to take over when neither is free; the landed source calls it
//   "Create"). Callees: CInstance::IsIdle @ 0x00C38840. Constants: pi 0x0128F604, 2*pi 0x0128F608, -pi 0x012B1EB8.
// Identity: libpk's CInstanceManager (the file string `.\\CInstanceManager.cpp` of the landed Assign @ 0x00C2D5E0): two
//   0x180-byte instances at +0x18 (state word +0xF8; volume CRampedParam at +0x138, wrap flag +0x168), the current index
//   +0x318, a queued request +0x320 (0x1c bytes) with its flag +0x33c; the destructor @ 0x00C2D3B0 fades out with time 0
//   (0x00C2D210) and destroys the two instances through `eh vector destructor iterator` (element destructor 0x00C38B20).
//   No PDB covers libpk: the member and method names are descriptive.
// Shape: CRampedParam::GetValue (out of line at 0x00C0B730) inlined twice in register form; the candidate's value is
//   loaded first, the best's second, then `fxch ; fcomp st(1)` and the ordered `<` (`test ah,5 ; jp`); the first busy
//   instance is taken without a compare (`test edi,edi ; je`); a down-counter for the unused index.
#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#define FABLE_RETAIL_CINTERPOLATEDFLOAT_RAMP
#include "libpk/CInstanceManager.h"

CInstance* CInstanceManager::FindQuietestInstance()
{
    CInstance* best = 0;
    for (int i = 0; i < 2; ++i) {
        CInstance* instance = &m_instances[i];
        if (!instance->IsIdle()) {
            if (!best || instance->m_138.GetValue() < best->m_138.GetValue())
                best = instance;
        }
    }
    return best;
}
