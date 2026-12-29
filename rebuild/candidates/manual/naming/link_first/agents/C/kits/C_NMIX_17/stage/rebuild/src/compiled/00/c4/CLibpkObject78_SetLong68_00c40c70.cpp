// CCodaEnvironment::SetHFReference(unsigned int frequency) -- when the value differs from m_Params.uiHFReference, store it, mark the environment itself (bit 0x80000 of m_ffCommit) and mark every source for an update (bit 0x1000000 of m_ffSourceCommit)
// Leaf: ?SetHFReference@CCodaEnvironment@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C40C70, 37 bytes, thiscall `ret 4`.
// Name (GameCODA SDK 2.10, one source; libpk has no PDB): CODAApi.lib CodaEnvironment.obj ?SetHFReference@CCodaEnvironment@@QAEXI@Z. The members come from the SDK's CodeView record of the class:
//   m_Params at +0x0C (the SDK has +0x10: its base class is one word larger), m_Params.uiHFReference at +0x68, m_ffCommit at +0x78; m_ffSourceCommit is the private static at 0x0143BC28.
// Caller: the libpk `__stdcall` wrapper 0x00C33C40 `(object, value)`, which first clamps the value to at least the word at +0x6C (m_Params.uiLFReference).
// Shape: `cmp [ecx+68h],eax ; je`, then the read-modify-write of m_ffCommit interleaved with the store, then `or` on the static.
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_SETTERS
#include "engine/CodaEnvironment.h"

void CCodaEnvironment::SetHFReference(unsigned int frequency)
{
    if (m_Params.uiHFReference != frequency) {
        m_Params.uiHFReference = frequency;
        m_ffCommit |= 0x80000;
        m_ffSourceCommit |= 0x1000000;
    }
}
