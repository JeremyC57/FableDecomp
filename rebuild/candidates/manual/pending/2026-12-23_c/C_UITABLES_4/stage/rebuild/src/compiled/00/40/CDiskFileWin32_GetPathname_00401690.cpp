// CDiskFileWin32::GetPathname() const -- a copy of the path this file was opened with (Pathname +0x18), built in the caller's return slot
// Leaf: ?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401690, 22 bytes, thiscall, `ret 4` (the hidden return pointer); reached only through vftable slot 11.
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720.
// NF566 (2026-12-01; NF563 draft, RN564-3 split; NF554-1 slot-named row, slot 11 of vftable 0x0122D06C, RTTI .?AVCDiskFileWin32@@): onto engine/CDiskFileWin32.h
//   (FABLE_RETAIL_CDISKFILEWIN32, declaration line 48, public virtual const) as the landed CDiskFileWin32 rows (0x0099AC90 MovePosition);
//   Ego_r.pdb 0x00403660 / FableWin.pdb 0x01871440 ?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ. Second check (NF542-2): Ego_r's 22-byte
//   twin is the same body (one ??0CWideString@@QAE@ABV0@@Z call, `ret 4`); Ego_r's vftable 0x010208A4 has retail's slot order (slots 1, 2, 6, 8
//   by name, every slot the same ret N). Was the row-local stand-in ?GetPathname@CDiskFileWin32@@QBE?AUCWideString@N_0099b720@@XZ.
// Kit C_UITABLES_4 (2026-12-25): defined in the class behind FABLE_RETAIL_CDISKFILEWIN32_GETPATHNAME_INLINE, as its neighbours GetLength 0x00401670 and IsOpen
//   0x00401680. Fable.exe has it expanded in CreateSymbolsFromPathList (0x009AF0DD to 0x009AF0E6) and DoCompilePathList (0x009AF5FD to 0x009AF606).
// Fidelity: scaffolding, not retail (nf86 pattern): the anonymous-namespace helper below makes a qualified (non-virtual) call with inline
//   expansion off, so this object emits the header's inline body as its pick-any COMDAT. Internal to this TU; never called.
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_GETPATHNAME_INLINE
#include "engine/CDiskFileWin32.h"

namespace {
#pragma inline_depth(0)
CWideString ReferenceDiskFileWin32GetPathname(const CDiskFileWin32& file)
{
    return file.CDiskFileWin32::GetPathname();
}
#pragma inline_depth()
}
