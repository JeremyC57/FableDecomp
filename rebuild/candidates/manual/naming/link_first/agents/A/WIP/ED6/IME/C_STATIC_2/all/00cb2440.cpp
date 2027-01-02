// WA_ImmGetCompositionString(HIMC himc, unsigned long dwIndex, void* lpBuf, unsigned long dwBufLen) -- DXUT ImeUi.cpp ANSI-IMM wrapper: fetch the composition data with ImmGetCompositionStringA into a 512-byte stack buffer and return it in Unicode terms (strings widened with MultiByteToWideChar in g_uCodePage, the cursor position halved, the attribute bytes collapsed to one per character using the lead-byte table)
// Flags: /O2 /Oy /W3 /Gr /GS
// Leaf: ?WA_ImmGetCompositionString@@YGJPAUHIMC__@@KPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2440, 323 bytes (336 with padding), __stdcall (`ret 10h`; WINAPI in a /Gr TU), /GS frame
//   (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9: the two 0x200-byte char buffers).
// Identity (two sources): Ego_r.pdb ImeUi.obj S_LPROC32 WA_ImmGetCompositionString (0x00C933C0) + FableWin.pdb (0x0357F4A0); the donor
//   order ComposeCandidateLine, WA_GetCandidateList, WA_ImmGetCompositionString matches retail (0x00CB2590 region, the landed
//   WA_GetCandidateList 0x00CB2310, then this row). The manifest's "_ImmGetCandidateListA@16" CAND label is wrong (this body calls
//   ImmGetCompositionStringA, import thunk 0x00CB5522, with GCS_COMPATTR / GCS_CURSORPOS / GCS_COMPSTR / GCS_RESULTSTR).
// Callees: imm32 ImmGetCompositionStringA (thunk 0x00CB5522), kernel32 MultiByteToWideChar (IAT 0x0143FE74).
// Globals: g_uCodePage 0x0143E8BC, LeadByteTable 0x0143CE08 (the landed 0x00CB4340 / CheckInputLocale 0x00CB37A0 spelling).
// Levers: the attribute copy is spelled `*pOut++ = pszMb[i];` (pOut's increment scheduled before the lead-byte test); the
//   `*pOut = ...; ...; pOut++;` spelling gives the same size with the increment after the branch.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
