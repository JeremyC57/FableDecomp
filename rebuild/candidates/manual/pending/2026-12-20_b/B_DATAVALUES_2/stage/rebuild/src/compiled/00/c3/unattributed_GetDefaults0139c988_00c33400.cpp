// CODA_GetCaps(_CCAPS* pCaps) -- copy the 160-byte capability record g_SalCaps into the caller's structure
// Leaf: _CODA_GetCaps@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33400, 23 bytes, `ret 4`; ecx is never read.
// Identity: GameCODA SDK 2.10 CODAApi.lib _CODA_GetCaps@4 has the same 23 bytes, with its relocation on ?g_SalCaps@@3U_CCAPS@@A
//   (0x0139C988 here, bound by 0x00C3DB80). One source (the SDK), no PDB name.
// Label correction: the landed row was CDefaultsProvider::GetDefaults_0139c988 over an own 160-byte block at the same address.
#include "engine/CodaCaps.h"

extern "C" void __stdcall CODA_GetCaps(_CCAPS* pCaps)
{
    *pCaps = g_SalCaps;
}
