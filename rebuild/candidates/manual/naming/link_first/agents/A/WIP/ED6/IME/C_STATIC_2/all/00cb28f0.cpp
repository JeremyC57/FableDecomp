// GetImeId(unsigned int uIndex) -- DirectX SDK ImeUi.cpp: identify the current Chinese IME for the reading-window work-arounds: for the three legacy CHT/CHS keyboard layouts read the IME file name, accept the five known IME files (any file when the IME implements the reading-string API), take the file's version resource and cache (version | language, file version LS) for the known Traditional 4.2..6.0 / Simplified 4.1, 4.2, 5.3 versions; zero otherwise; cached per keyboard layout and returned by index
// Leaf: ?GetImeId@@YGKI@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB28F0, 662 bytes, one stack argument with callee cleanup (`ret 4`; a file static
//   in ImeUi.cpp; `__stdcall` with external linkage in the unit: as a static it gets a register convention from VC7.1, uIndex in ebx), /GS frame
//   (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9) for the `char szTmp[1024]` buffer.
// Identity (proven): FableWin.pdb + Ego_r.pdb name sets list ImeUi.cpp's static GetImeId; the body is the SDK's (DXSDK
//   2004/2005 ImeUi.cpp `static DWORD GetImeId( UINT uIndex )`: the _CHT_HKL 0xE0080404 / _CHT_HKL2 0xE0090404 /
//   _CHS_HKL 0xE00E0804 layouts, ImmGetIMEFileNameA, CompareStringA against _CHT_IMEFILENAME1..3 / _CHS_IMEFILENAME1..2
//   (0x012BFAC8 "TINTLGNT.IME", 0x012BFAB8 "CINTLGNT.IME", 0x012BFAA8 "MSTCIPHA.IME", 0x012BFA98 "PINTLGNT.IME",
//   0x012BFA88 "MSSCIPYA.IME"), GetFileVersionInfoSizeA / ImeUiCallback_Malloc / GetFileVersionInfoA / VerQueryValueA("\\"
//   0x0124C530) and the MAKEIMEVERSION table). This SDK revision returns dwRet[0] on success and zeroes both entries on every
//   failure (the June-2010 text keeps the old values). Callers: the landed CheckInputLocale 0x00CB37A0 and the reading-window
//   code 0x00CB31C0.. (`push 0 ; call`). The reloc binding ?GetImeId@@YGKI@Z is this spelling.
// Callees: ImmGetIMEFileNameA thunk 0x00CB5528, CompareStringA [0x0143FEF4] (hoisted into esi), GetFileVersionInfoSizeA thunk
//   0x00CB558E, GetFileVersionInfoA thunk 0x00CB5588, VerQueryValueA thunk 0x00CB5582, the callback pointers
//   ImeUiCallback_Malloc [0x0143E514] / ImeUiCallback_Free [0x0143CF08] (`__fastcall` pointers), __security_check_cookie.
// Globals: ImeUi.cpp file statics g_hklCurrent 0x0143E8B8 and _GetReadingString 0x0143E684 (defined in the unit as in the SDK:
//   VC7.1 then keeps g_hklCurrent and its LOWORD in registers across the calls, as retail -- an `extern` is reloaded), the
//   function statics hklPrev 0x0143E8D0 and dwRet[2] 0x0143E8C8. Variable names are the SDK source's (no PDB data symbols).
// Shape (the matching one differs from the public June-2010 SDK text in four places, each forced by the bytes): the layout /
//   ImmGetIMEFileNameA / file-name checks are one condition so every failure reaches the single zeroing tail at 0x00CB2B02
//   (separate early returns make VC7.1 materialise a zero register and duplicate the tail); `dwLang` is a DWORD
//   `(DWORD)g_hklCurrent & 0xffff` computed right after the hklPrev store (ebp: `mov ebp,eax ; and ebp,0xffff` at
//   0x00CB2952, `or eax,ebp` at 0x00CB2B52); the buffer checks are one condition and ImeUiCallback_Free is OUTSIDE the
//   lpVerBuffer test (the Malloc-failure edge 0x00CB2A59 `je 0x00CB2AF3` reaches `mov ecx,edi ; call Free`, i.e. retail
//   frees a null buffer; this is also what keeps uIndex in edi from the prologue and reloads it only after that Free);
//   success stores dwRet[0] / dwRet[1], frees and returns dwRet[0]. The version word is built as
//   `(dwVer & 0x00ff0000) << 8 | (dwVer & 0x000000ff) << 16`.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
