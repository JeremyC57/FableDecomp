// CDiskFileWin32::GetLength() const -- size of the open file in bytes (the Length member cached by Open)
// Leaf: ?GetLength@CDiskFileWin32@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401670, 4 bytes (`mov eax,[ecx+0Ch] ; ret`), thiscall; a pick-any COMDAT reached through vftable slot 9
//   of 0x0122D06C (RTTI .?AVCDiskFileWin32@@). Callees: none.
// NF566 (2026-12-01; RN564-3 / F564-9): onto engine/CDiskFileWin32.h (FABLE_RETAIL_CDISKFILEWIN32), whose retail branch defines GetLength in
//   the class (`virtual long GetLength() const { return Length; }`): FableWin.pdb ?GetLength@CDiskFileWin32@@UBEJXZ (one PDB;
//   Ego_r's slot 9 of vftable 0x010208A4 is the identical-COMDAT fold ?GetLength@CMemoryFile@@UBEJXZ 0x00A7FD30, the same 4 bytes). Every landed includer that emits the CDiskFileWin32 vftable emits this body pick-any (NF564
//   census: 28 emitters, all EQ). Was the free stand-in ?CDiskFileWin32_GetLength@@YIJPBVCDiskFileWin32@@@Z.
// Fidelity: scaffolding, not retail (nf86 pattern): the anonymous-namespace helper below makes a qualified (non-virtual) call with inline
//   expansion off, so this object emits the header's inline body as its pick-any COMDAT. Internal to this TU; never called.
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"

namespace {
#pragma inline_depth(0)
long ReferenceDiskFileWin32GetLength(const CDiskFileWin32& file)
{
    return file.CDiskFileWin32::GetLength();
}
#pragma inline_depth()
}
