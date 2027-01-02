// SetImeApi() -- DXUT ImeUi.cpp: look up the current IME's private GetReadingString / ShowReadingWindow exports and hide its reading window
// Leaf: ?SetImeApi@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB36E0, 179 bytes (+ int3 padding). No arguments (file-static in
// ImeUi.cpp, FableWin.pdb "SetImeApi"). /GS frame: __security_cookie @ 0x0139C8A8,
// __security_check_cookie @ 0x00BFE9F9. The manifest label is right.
// Callees: imm32 ImmGetIMEFileNameA / ImmGetContext / ImmReleaseContext (import thunks 0x00CB5528 / 0x00CB5540 /
// 0x00CB5534), kernel32 LoadLibraryA / GetProcAddress (IAT 0x0143FE40 / 0x0143FE44, the latter cached in edi),
// the _ShowReadingWindow pointer.
// Globals: _GetReadingString 0x0143E684, _ShowReadingWindow 0x0143CE00, g_hklCurrent 0x0143E8B8, g_hwndCurr 0x0143CF0C.
// Shape: the 2004/2005 SDK body: no UI-less early return, `char szImeFile[MAX_PATH + 1]`, ImmGetIMEFileNameA(..,
// sizeof - 1) `<= 0` (unsigned: `jbe`), plain LoadLibraryA. The four globals are ImeUi.cpp's file statics, and g_hklCurrent
// is static in the unit: VC7.1 then loads g_hklCurrent into ecx between the /GS cookie load and store, as retail; declared `extern`, the load
// comes after the cookie store in eax (one byte short).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
