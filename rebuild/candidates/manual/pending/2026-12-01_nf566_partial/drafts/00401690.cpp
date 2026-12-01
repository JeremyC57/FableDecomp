// CDiskFileWin32::GetPathname() const -- a copy of the path this file was opened with (Pathname +0x18), built in the caller's return slot
// Leaf: ?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401690, 22 bytes, thiscall, `ret 4` (the hidden return pointer); reached only through vftable slot 11.
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720.
// NF566 (2026-12-01; NF563 draft, RN564-3 split; NF554-1 slot-named row, slot 11 of vftable 0x0122D06C, RTTI .?AVCDiskFileWin32@@): onto engine/CDiskFileWin32.h
//   (FABLE_RETAIL_CDISKFILEWIN32, declaration line 48, public virtual const) as the landed CDiskFileWin32 rows (0x0099AC90 MovePosition);
//   Ego_r.pdb 0x00403660 / FableWin.pdb 0x01871440 ?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ. Second check (NF542-2): Ego_r's 22-byte
//   twin is the same body (one ??0CWideString@@QAE@ABV0@@Z call, `ret 4`); Ego_r's vftable 0x010208A4 has retail's slot order (slots 1, 2, 6, 8
//   by name, every slot the same ret N). Was the row-local stand-in ?GetPathname@CDiskFileWin32@@QBE?AUCWideString@N_0099b720@@XZ.
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"

CWideString CDiskFileWin32::GetPathname() const
{
    return Pathname;
}
