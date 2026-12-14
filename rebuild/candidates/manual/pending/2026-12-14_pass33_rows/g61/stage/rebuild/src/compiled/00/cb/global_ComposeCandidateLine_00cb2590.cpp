// ComposeCandidateLine(TCHAR* pszBuffer, int index, LPCTSTR pszCandidate) -- ImeUi.cpp file static: write one candidate-list line, the digit (index % 10) then the candidate text, with the separating blank before the text in a vertical list and after it in a horizontal one
// Leaf: ?ComposeCandidateLine@@YIXPAGHPBG@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2590, 87 bytes (DXUT ImeUi.cpp, /Gr /GS). Name: FableWin 0x0357E550 and Ego_r 0x00C929C0 (the local
//   function; the manifest's ImeUI_FormatCompStringDisplay was a propagated label). It reads the file static g_bVerticalCand 0x013AC748
//   (_g_bVerticalCand, pass 33 kit g60).
// TU: retail ImeUi.cpp holds this file static with its callers. Landed 0x00CB48A0 ImeUi_ProcessMessage's translation unit already defines it
//   and calls it out of line (its object binds ?ComposeCandidateLine@@YIXPAGHPBG@Z to 0x00CB2590), so this row is that unit, included below
//   with no code of its own (Option S thin row, as the nf251 0x00B2AB10 pattern). Pass 33 kit g61; the Codex pass 33 text instead re-emitted
//   three landed functions strongly (engine/ImeUiCandidateUnit.inl), which a real link refuses.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
