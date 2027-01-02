// ComposeCandidateLine(TCHAR* pszBuffer, int index, LPCTSTR pszCandidate) -- ImeUi.cpp file static: write one candidate-list line, the digit (index % 10) then the candidate text, with the separating blank before the text in a vertical list and after it in a horizontal one
// Leaf: ?ComposeCandidateLine@@YIXPAGHPBG@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2590, 87 bytes (DXUT ImeUi.cpp, /Gr /GS). Name: FableWin 0x0357E550 and Ego_r 0x00C929C0 (the local
//   function; the manifest's ImeUI_FormatCompStringDisplay was a propagated label). It reads the file static g_bVerticalCand 0x013AC748
//   (_g_bVerticalCand, pass 33 kit g60).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
