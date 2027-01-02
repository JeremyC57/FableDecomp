// ImeUi_Initialize(HWND hwnd, bool bDisable) -- DirectX SDK (2004) ImeUi.cpp: record the main window, pick the Unicode or ANSI IMM entry points from the OS version, load imm32.dll's private IMC lock exports and disable its text frame service, fetch the window's original input context once, then (unless disabled, no context, or a drawing/memory callback is missing) set the caret blink time and defaults, the input locale, the IME private API and support level 2, refresh the toggle state and leave the IME attached off
// Leaf: ?ImeUi_Initialize@@YI_NPAUHWND__@@_N@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB5180, 623 bytes, __fastcall (hwnd in ecx, bDisable in dl, homed in the one frame
//   word), plain `ret`; ImeUi.cpp is a /Gr TU.
// Identity (proven): FableWin.pdb ?ImeUi_Initialize@@YI_NPAUHWND__@@_N@Z (ImeUi.cpp's exported entry; the landed
//   CIME::Initialise 0x00405650 calls it as "ImeUI_Initialize" after installing the callbacks). Body: the 2004 DirectX SDK
//   ImeUi_Initialize -- older than the DXUT text: no `if (g_bInitialized) return true` guard, the OS-version `bUnicodeImm`
//   choice between the W entry points and the WA_ wrappers, imm32 in a local handle, a once-flag around
//   ImeUi_SetWindow / ImmGetContext, the DrawRect / Malloc / Free / DrawFans callback test, SetImeApi() and
//   ImeUi_SetSupportLevel(2) in place of OnInputLangChangeWorker and the TSF sinks.
// Callees: GetVersionExA [0x0143FE70], LoadLibraryA [0x0143FE40], GetProcAddress [0x0143FE44] (cached in edi),
//   the ImmDisableTextFrameService export (-1), IsWindowUnicode [0x014402B0], imm32 ImmGetContext / ImmReleaseContext
//   (thunks 0x00CB5540 / 0x00CB5534), GetCaretBlinkTime [0x014402B8], CheckInputLocale 0x00CB37A0, SetImeApi 0x00CB36E0,
//   ImeUi_FinalizeString 0x00CB2C60 and SetCompStringColor 0x00CB2D20 (inside the inlined ImeUi_SetSupportLevel(2),
//   0x00CB2DD0, with the static SetSupportLevel 0x00CB2D90 inlined into it), CheckToggleState 0x00CB47C0, ImeUi_EnableIme
//   0x00CB5130. Function addresses stored: ImmGetCompositionStringW 0x00CB5570, ImmGetCandidateListW 0x00CB556A,
//   ImmGetCandidateListA 0x00CB551C, GetCandidateList 0x00CB2670, WA_ImmGetCompositionString 0x00CB2440,
//   WA_GetCandidateList 0x00CB2310, SendCompString 0x00CB25F0 (Unicode) / its ANSI twin 0x00CB2230, SendMessageW
//   [0x014402B4]. Strings: "imm32.dll" 0x012BFBC8, "ImmLockIMC" 0x012BFBBC, "ImmUnlockIMC" 0x012BFBAC, "ImmLockIMCC"
//   0x012BFBA0, "ImmUnlockIMCC" 0x012BFB90, "ImmDisableTextFrameService" 0x012BFB74.
// Globals: g_hwndMain 0x0143E510, g_osi 0x0143CD68 (OSVERSIONINFOA), _ImmLockIMC 0x0143E638, _ImmUnlockIMC 0x0143CD04,
//   _ImmLockIMCC 0x0143E620, _ImmUnlockIMCC 0x0143E680, _ImmGetCompositionString 0x0143CE04, _ImmGetCandidateList
//   0x0143CD5C, _GetCandidateList 0x0143CD00, _SendCompString 0x0143E61C, _SendMessage 0x0143E8C4, g_bInitialized
//   0x0143E8AE, the once flag 0x0143E8DD (descriptive name, only this function touches it), g_hwndCurr 0x0143CF0C,
//   g_himcOrg 0x0143E634, ImeUiCallback_DrawRect 0x0143CD64, ImeUiCallback_Malloc 0x0143E514, ImeUiCallback_Free
//   0x0143CF08, ImeUiCallback_DrawFans 0x0143CDFC (CIME::Initialise's "g_ImeDrawFans"), g_bDisableImeCompletely
//   0x0143E89C, g_uCaretBlinkTime 0x0143E8A4, g_CaretInfo 0x0143CD2C, g_hklCurrent 0x0143E8B8, g_dwIMELevelSaved
//   0x0143CD20, g_dwIMELevel 0x0143CD1C. Variable names are the SDK source's (no PDB data symbols).
// Shape: `bUnicodeImm` in bl, the imm32 handle in esi, GetProcAddress in edi; `if (!g_himcOrg) bDisable = true;` folds
//   into a direct jump to the shared failure tail, which stores `g_bInitialized = bDisable` from bl.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
