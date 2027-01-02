// WA_GetCandidateList(HIMC himc, unsigned long dwIndex, CANDIDATELIST** ppCandList) -- DXUT ImeUi.cpp ANSI-IMM wrapper: fetch the candidate list with ImmGetCandidateListA, build a wide copy (header memcpy, every string widened with MultiByteToWideChar in g_uCodePage, offsets rebased) and return its size
// Leaf: ?WA_GetCandidateList@@YIKPAUHIMC__@@KPAPAUtagCANDIDATELIST@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2310, 302 bytes, __fastcall (himc ecx, dwIndex edx, ppCandList on the stack,
//   `ret 4`); ImeUi.cpp is a /Gr TU (see the landed GetCandidateList 0x00CB2670 / CheckInputLocale 0x00CB37A0).
// Identity (two sources): (1) FableWin.pdb + Ego_r.pdb name sets list ImeUi.cpp's WA_GetCandidateList, donor-ordered
//   after ComposeCandidateLine and before WA_ImmGetCompositionString / GetCandidateList (retail: this row, then
//   GetCandidateList 0x00CB2670); (2) its only reference is ImeUi_Initialize (0x00CB5269 stores its address into the
//   _GetCandidateList pointer when the IMM is not Unicode, where the landed GetCandidateList is the Unicode choice), and
//   the body is the SDK's "W from A" wrapper: ImmGetCandidateListA twice, then MultiByteToWideChar per candidate.
// Label: the manifest's "IME_GetCandidateListW" is descriptive.
// Callees: imm32 ImmGetCandidateListA (import thunk 0x00CB551C), the ImeUiCallback_Malloc pointer 0x0143E514 and the
//   ImeUiCallback_Free pointer 0x0143CF08 (__fastcall under /Gr), kernel32 MultiByteToWideChar (IAT 0x0143FE74).
// Globals: g_uCodePage 0x0143E8BC.
// Shape: the SDK body verbatim: the second malloc is not null-tested, the header copy is an inline memcpy
//   (rep movsd / rep movsb), the loop counter of the rebasing loop lives in the dead ppCandList slot.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
