// InitCompStringData() -- IME UI: clears the composition string, its attribute string and the two composition cursor positions
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB27F0, length 39 bytes.
// Leaf: ?InitCompStringData@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// No callees: two intrinsic memsets (`rep stosd`, 0x80 and 0x40 dwords) and two dword stores sharing the eax zero.
// Identity: the manifest label "CPSCOrbit::DatabaseCopy" is propagated and rejected (no `this`, ecx is
// clobbered as the stosd count). The body sits among the DXUT ImeUi.cpp functions (manifest
// ImeUi_ProcessComposition 0x00CB2710, ImeUi_SetCompStringAppearance 0x00CB2880) and its callers
// (0x00CB4A6F, 0x00CB4B14, 0x00CB4CCD) are cases of the IME message handler; at 0x00CB4A6F the call is
// followed by `*trapped = TRUE` (`mov byte ptr [esi],1`) -- DXUT's WM_IME_STARTCOMPOSITION case,
// `InitCompStringData(); *trapped = TRUE;`. The globals match ImeUi.cpp's UNICODE build:
// TCHAR g_szCompositionString[256] (0x200 bytes @ 0x0143CF10), BYTE g_szCompAttrString[256] (@ 0x0143E518),
// DWORD g_IMECursorBytes / g_IMECursorChars (@ 0x0143E894 / 0x0143E898).
// File-static as in ImeUi.cpp.
// Fix (sweep1, 2026-10-25; FINDINGS chunk 450 "0xCB27F0 InitCompStringData store order differs from the DXUT source"): the
//   body is now ImeUi.cpp's order, counters first (the order agent450 needed for the copy inlined into ImeUi_FinalizeString
//   0x00CB2C60); VC7.1 still sinks the two zero stores below both `rep stosd` here (same bytes as the memset-first order).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
