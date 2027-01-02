// CheckInputLocale() -- DirectX SDK ImeUi.cpp: when the keyboard layout changes, pick the language indicator and candidate-list orientation for it and rebuild the DBCS lead-byte table for its ANSI code page
// Leaf: ?CheckInputLocale@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB37A0, 280 bytes, __fastcall (ImeUi.cpp is a /Gr TU), no arguments, /GS frame
//   (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9) for the `char szCodePage[8]` buffer.
// Identity: FableWin.pdb + Ego_r.pdb name sets list ImeUi.cpp's statics CheckInputLocale, GetImeId and _strtoul; the landed
//   CheckToggleState 0x00CB47C0 calls this row first (`void __fastcall CheckInputLocale()`, bound ?CheckInputLocale@@YIXXZ).
//   Body: the SDK CheckInputLocale -- GetKeyboardLayout(0) against the function-static hklPrev, the LANG_CHINESE (sublanguage
//   TRADITIONAL 1 / SIMPLIFIED 2) / LANG_JAPANESE / LANG_KOREAN switch over the g_aszIndicator wide strings (L"A", L"\x4E2D",
//   L"\x4E2D", L"\xAC00", L"\x3042" in .data at 0x013AC74C), then GetLocaleInfoA(LOCALE_IDEFAULTANSICODEPAGE) -> _strtoul ->
//   IsDBCSLeadByteEx for all 256 bytes.
// Callees: GetKeyboardLayout [0x014403D8], GetImeId 0x00CB28F0 (a static with a private callee-pop convention: `push 0 ;
//   call`, no cleanup -- declared __stdcall, the same call site), GetLocaleInfoA [0x0143FEEC], _strtoul 0x00CB21A0
//   (same-TU static; its private convention takes psz in edx, the unused base/endptr arguments dropped), IsDBCSLeadByteEx
//   [0x0143FEF0] (hoisted into edi).
// Globals: g_hklCurrent 0x0143E8B8, hklPrev 0x0143E8D8 (function static), g_bVerticalCand 0x013AC748 (initialised true),
//   g_aszIndicator 0x013AC74C, g_pszIndicatior 0x0143E8C0 (dynamic-initialised to g_aszIndicator[0] by 0x01224C40),
//   g_uCodePage 0x0143E8BC, LeadByteTable 0x0143CE08. Variable names are the SDK source's (no PDB data symbols).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
