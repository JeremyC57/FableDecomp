// ImeUi_ToggleLanguageBar(int bRestore) -- DXUT ImeUi.cpp: minimise/hide the floating TSF language bar (and close the IME status window) when the game takes focus, restore both when it gives focus back
// Leaf: ?ImeUi_ToggleLanguageBar@@YIXH@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB3570, 348 bytes. Name: `?ImeUi_ToggleLanguageBar@@YIXH@Z` in both the Ego_r.pdb
// and FableWin.pdb name sets (public __fastcall, BOOL argument in ecx, as retail's `mov ebp,ecx`); body = the DX SDK
// DXUT ImeUi.cpp function. Sole caller 0x00404CBC. Manifest label correct.
// Callees: ImmGetDefaultIMEWnd import thunk 0x00CB5546 (imm32 through the non-dllimport thunk, like the landed ImeUi
// rows), dllimport SendMessageA [0x014402F0], CoInitialize [0x01440644], CoCreateInstance [0x01440640],
// CoUninitialize [0x01440648], lstrlenA [0x0143FD88]; ITfLangBarMgr::ShowFloating (slot 0x28),
// GetShowFloatingStatus (0x2C), Release (8).
// Globals: function-local statics prevRestore 0x013AC814 (= TRUE) and iShowStatusWindow 0x013AC810 (= -1) in .data;
// g_dwPrevFloat 0x0143CD24; g_osi (OSVERSIONINFOA) 0x0143CD68 (dwMajorVersion +4 = 0x0143CD6C, dwMinorVersion +8,
// dwPlatformId +0x10 = 0x0143CD78, szCSDVersion +0x14 = 0x0143CD7C); g_hwndCurr 0x0143CF0C; uuid.lib
// CLSID_TF_LangBarMgr 0x012C0C74 / IID_ITfLangBarMgr 0x012C0FF4 (bytes checked against msctf.h).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
