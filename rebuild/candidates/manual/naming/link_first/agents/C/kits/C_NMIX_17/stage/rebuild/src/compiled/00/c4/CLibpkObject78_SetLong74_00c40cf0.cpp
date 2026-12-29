// CCodaEnvironment::SetAirAbsorptionHF(int absorption) -- when the value differs from m_Params.iAirAbsorptionHF, store it and mark every source for an update (bit 0x1000000 of m_ffSourceCommit)
// Leaf: ?SetAirAbsorptionHF@CCodaEnvironment@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C40CF0, 25 bytes, thiscall `ret 4`.
// Name (GameCODA SDK 2.10, one source; libpk has no PDB): CODAApi.lib CodaEnvironment.obj ?SetAirAbsorptionHF@CCodaEnvironment@@QAEXH@Z. The members come from the SDK's CodeView record of the class:
//   m_Params at +0x0C (the SDK has +0x10: its base class is one word larger), m_Params.iAirAbsorptionHF at +0x74, m_ffCommit at +0x78; m_ffSourceCommit is the private static at 0x0143BC28.
// Caller: the libpk `__stdcall` wrapper 0x00C33CA0 `(object, value)`.
// Shape: `cmp [ecx+74h],eax ; je`, the store, then `or` on the static.
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_SETTERS
#include "engine/CodaEnvironment.h"

void CCodaEnvironment::SetAirAbsorptionHF(int absorption)
{
    if (m_Params.iAirAbsorptionHF != absorption) {
        m_Params.iAirAbsorptionHF = absorption;
        m_ffSourceCommit |= 0x1000000;
    }
}
