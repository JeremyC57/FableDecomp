// CIVCountedPointeeBase::Delete() const -- destroy the pointee through its virtual (scalar deleting) destructor, flag 1, when non-null
// Leaf: ?Delete@CIVCountedPointeeBase@@UBEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042D930, virtual thiscall (`test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax]`).
// Identity: vtable 0x012354D0 slot 1 (RTTI .?AVCIVCountedPointeeBase@@; rebuild/manifest/rtti-vtables-full.tsv, inherited by 364
//   vtables); FableWin.pdb ?Delete@CIVCountedPointeeBase@@UBEXXZ (one PDB set: used as proven, owner 2026-11-30). The landed vftable
//   emitters (e.g. 0x00456851's ??_7CCameraManagerSetDef) bind this spelling at slot 1 to 0x0042D930.
// Layout: engine/CIVCountedPointeeBase.h under FABLE_RETAIL_DEF_CLASS_BASE (vfptr +0x00, IVRefCount +0x04; slot 0 the inline virtual dtor).
// Port (NF530, 2026-11-30): was the stand-in @CIVCountedPointeeBase_Delete@4 (extern "C" __fastcall over a vtable view struct).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"                    // FABLE_STATIC_ASSERT_AT: the header's retail branch does not include it (FOLLOWUPS)
#include "engine/CIVCountedPointeeBase.h"

void CIVCountedPointeeBase::Delete() const
{
    delete this;
}
