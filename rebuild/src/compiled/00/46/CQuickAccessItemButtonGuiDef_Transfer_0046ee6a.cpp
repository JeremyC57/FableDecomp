// CQuickAccessItemButtonGuiDef::Transfer(CPersistContext& context) -- persist the CQuickAccessItemButtonGuiDef's fields (3 typed binary transfers) in the def's own TRANSFER order
// Leaf: ?Transfer@CQuickAccessItemButtonGuiDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046EE6A, 46 bytes, virtual thiscall `ret 4`; size-optimised def TU (unaligned entry, every member address through eax).
// Identity (proven): CQuickAccessItemButtonGuiDef::Transfer(CPersistContext&); evidence: slot 18 (the def Transfer slot, as the landed CHeroCombatDef 0x004665B6) of
//   vtable 0x012360A4, whose RTTI type descriptor is .?AVCQuickAccessItemButtonGuiDef@@; the Ego_r/FableWin.pdb name sets hold ?Transfer@CQuickAccessItemButtonGuiDef@@UAEXAAVCPersistContext@@@Z.
// Label: the manifest's "?Transfer@CQuickAccessItemButtonGuiDef@@UAEXAAVCPersistContext@@@Z" agrees; family H057 (one-transfer-per-member bodies, each its own class).
// Callees (CPersistContext's typed transfers): Transfer(long&) 0x00431102, Transfer(C2DVector&) 0x004568BC.
// Layout: Ego_r.pdb CQuickAccessItemButtonGuiDef members rebased to retail (def base 4 bytes shorter); every transferred offset hits the PDB member of the asserted type.
// Shape: context in edi, this in esi, one `lea eax,[esi+N] ; push eax ; mov ecx,edi ; call` per member, the last address formed in place (`add esi,N`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CQuickAccessItemButtonGuiDef.h"

#pragma optimize("s", on)
#include "engine/CPersistContext.h"
void CQuickAccessItemButtonGuiDef::Transfer(CPersistContext& context)
{
    context.Transfer(ButtonGraphic);
    context.Transfer(Position);
    context.Transfer(Offset);
}
