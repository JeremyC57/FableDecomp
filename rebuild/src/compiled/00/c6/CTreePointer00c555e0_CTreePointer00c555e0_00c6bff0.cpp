// CSalIIRFilter::CSalIIRFilter() -- an idle one-pole IIR filter: m_iA (+0) and m_iZ (+8) zeroed, m_iB left as it is
// Leaf: ??0CSalIIRFilter@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6BFF0, 16 bytes, thiscall, returns `this`:
//   mov eax,ecx ; mov dword ptr [eax],0 ; mov dword ptr [eax+8],0 ; ret
// Retail callers: ??0CSalSw3DVoice 0x00C55626 / 0x00C55631 only (m_filterDirect +0x224, m_filterEnvironment +0x230).
// Name: one-source (GameCODA SDK 2.10). CODAApi.lib Release SalIIRFilter.obj defines ??0CSalIIRFilter@@QAE@XZ as a 16-byte COMDAT
//   with these four instructions, byte for byte, and the SDK ??0CSalSw3DVoice calls it twice at the same place. No PDB set names it.
//   Was the stand-in ??0CTreePointer_00c555e0@@QAE@XZ (NFB27 run u2a).
#include "engine/CSalIIRFilter.h"

CSalIIRFilter::CSalIIRFilter()
{
    m_iA = 0;
    m_iZ = 0;
}
