// CDiskFileWin32::IsOpen() const -- whether the Win32 handle is currently open (the Opened flag Open sets and Close clears)
// Leaf: ?IsOpen@CDiskFileWin32@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401680, 4 bytes (`mov al,[ecx+14h] ; ret`), thiscall; a pick-any COMDAT reached through vftable slot 10
//   of 0x0122D06C (RTTI .?AVCDiskFileWin32@@). Callees: none.
// NF566 (2026-12-01; RN564-3 / F564-9): onto engine/CDiskFileWin32.h (FABLE_RETAIL_CDISKFILEWIN32 + the nested opt-in
//   FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE: Ego_r.pdb / FableWin.pdb ?IsOpen@CDiskFileWin32@@UBE_NXZ defined in the class, Ego_r 0x00403650
//   COMDAT twin). The landed includers with that opt-in emit this body pick-any (NF564 census: 3 emitters, all EQ). Was the free stand-in
//   ?CDiskFileWin32_IsOpen@@YI_NPBVCDiskFileWin32@@@Z.
// Fidelity: scaffolding, not retail (nf86 pattern): the anonymous-namespace helper below makes a qualified (non-virtual) call with inline
//   expansion off, so this object emits the header's inline body as its pick-any COMDAT. Internal to this TU; never called.
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE
#include "engine/CDiskFileWin32.h"

namespace {
#pragma inline_depth(0)
bool ReferenceDiskFileWin32IsOpen(const CDiskFileWin32& file)
{
    return file.CDiskFileWin32::IsOpen();
}
#pragma inline_depth()
}
