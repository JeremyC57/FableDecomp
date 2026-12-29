// CCodaEnvironment::SetRolloff(float rolloff) -- when the value differs from m_Params.fRolloff, store it and mark every source for an update (bit 0x1000000 of m_ffSourceCommit)
// Leaf: ?SetRolloff@CCodaEnvironment@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C40CC0, 36 bytes, thiscall `ret 4`.
// Name (GameCODA SDK 2.10, one source; libpk has no PDB): CODAApi.lib CodaEnvironment.obj ?SetRolloff@CCodaEnvironment@@QAEXM@Z. The members come from the SDK's CodeView record of the class:
//   m_Params at +0x0C (the SDK has +0x10: its base class is one word larger), m_Params.fRolloff at +0x70, m_ffCommit at +0x78; m_ffSourceCommit is the private static at 0x0143BC28.
// Caller: the libpk `__stdcall` wrapper 0x00C33C80 `(object, value)`.
// Shape: `fld value ; fld field ; fucompp`, the float stored as a word, then `or` on the static.
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_SETTERS
#include "engine/CodaEnvironment.h"

void CCodaEnvironment::SetRolloff(float rolloff)
{
    if (m_Params.fRolloff != rolloff) {
        m_Params.fRolloff = rolloff;
        m_ffSourceCommit |= 0x1000000;
    }
}
