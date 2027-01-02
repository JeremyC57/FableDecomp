// GetReadingWindowOrientation(unsigned long dwId) -- DirectX SDK ImeUi.cpp: decide whether the IME reading window is horizontal: true for MSPY (CHS), New Chang Jie or an unknown IME id; for other Traditional Chinese IMEs read HKCU\software\microsoft\windows\currentversion\{MSTCIPH|TINTLGNT} "keyboard mapping" and go horizontal for the version-specific mappings 0x22..0x24
// Leaf: ?GetReadingWindowOrientation@@YGXK@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB3420, 333 bytes, callee-pop `ret 4` with the id on the stack (ImeUi.cpp is a /Gr TU;
//   the static gets the same private callee-pop convention as the landed GetImeId 0x00CB28F0, declared __stdcall), /GS frame
//   0x118 for `char szRegPath[MAX_PATH]` (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9).
// Identity: FableWin.pdb + Ego_r.pdb name sets both list ImeUi.cpp's static GetReadingWindowOrientation (next to GetImeId and
//   CheckInputLocale); the body is the SDK one, proven by its strings ("software\\microsoft\\windows\\currentversion\\"
//   0x012BFB10, "MSTCIPH" 0x012BFB08, "TINTLGNT" 0x012BFAFC, "keyboard mapping" 0x012BFAE8) and the _CHS_HKL 0xE00E0804 /
//   _CHT_HKL_NEW_CHANG_JIE 0xE0090404 compares. Its only caller is ImeUi.cpp's GetPrivateReadingString path (call 0x00CB472A,
//   which then tests g_bHorizontalReading). The manifest label is the same name.
// Callees: lstrcpyA [0x0143FD80], lstrcatA [0x0143FD84], RegOpenKeyExA [0x0143FC08], RegQueryValueExA [0x0143FBEC],
//   RegCloseKey [0x0143FBFC]. Globals: g_hklCurrent 0x0143E8B8, g_bHorizontalReading 0x0143E8A1 (ImeUi.cpp file statics,
//   SDK names; no PDB data symbols).
// Shape: the SDK body verbatim, a static with its caller GetReadingString 0x00CB4340 in the same file. Declared extern __stdcall it compiles to
//   330 bytes (g_hklCurrent in eax, dwId loaded late).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
