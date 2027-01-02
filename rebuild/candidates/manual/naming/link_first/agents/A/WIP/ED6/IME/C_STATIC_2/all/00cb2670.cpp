// GetCandidateList(HIMC himc, unsigned long dwIndex, CANDIDATELIST** ppCandList) -- DXUT ImeUi.cpp (Unicode IMM): size the candidate list, allocate it through ImeUiCallback_Malloc and fill it; returns its size
// Leaf: ?GetCandidateList@@YIKPAUHIMC__@@KPAPAUtagCANDIDATELIST@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2670, 61 bytes (+ int3 padding). __fastcall (himc ecx, dwIndex edx,
// ppCandList on the stack, `ret 4`): file-static in ImeUi.cpp (FableWin.pdb "GetCandidateList") but address-taken
// (ImeUi_Initialize 0x00CB5243 stores it into the _GetCandidateList pointer 0x0143CD00 when the IMM is Unicode), so
// LTCG kept the declared convention. The manifest label "IME_GetCompositionStringW" is descriptive.
// Callees: the _ImmGetCandidateList pointer 0x0143CD5C (WINAPI; ImmGetCandidateListW/A thunk), the
// ImeUiCallback_Malloc pointer 0x0143E514 (no calling convention in this SDK drop, so /Gr __fastcall).
// Shape: the DXUT body verbatim; the second call passes the malloc result straight from eax.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
