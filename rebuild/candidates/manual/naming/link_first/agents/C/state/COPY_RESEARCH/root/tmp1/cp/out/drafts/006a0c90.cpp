// CCreatureAction_SheatheItemToInventory_ForEnflame::Clone() const -- `return new CCreatureAction_SheatheItemToInventory_ForEnflame(*this);`: the implicit copy constructor inlined as the base copy constructor plus the vptr store
// Leaf: ?Clone@CCreatureAction_SheatheItemToInventory_ForEnflame@@EBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A0C90, 47 bytes: operator new(0xB0) 0x00BFEA1A, null test, the base copy constructor
//   CCreatureAction_SheatheItemToInventory(const CCreatureAction_SheatheItemToInventory&) @ 0x006A0C50 on `*this`, then this class's vftable
//   store (0x0125C95C, retail RTTI); 0 when the allocation fails. A private const virtual __thiscall returning CCreatureActionBase*.
// Identity (naming kit n02, 2026-12-15): self ?Clone@CCreatureAction_SheatheItemToInventory_ForEnflame@@EBEPAVCCreatureActionBase@@XZ (Ego_r.pdb; RTTI slot 11 of
//   0x0125C95C, as the class header records). Callee: retail 0x006A0C50 stores vftable 0x0125C83C first, which retail RTTI gives to
//   CCreatureAction_SheatheItemToInventory, and the landed row at 0x006A0C50 defines ??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z.
// Port (naming kit n02): was a generated stand-in (a local base CScriptGameResourceObjectScriptedThingBase, whose copy constructor retail
//   binds at 0x00905330, a fake v00 slot and a non-virtual Clone ?Clone@CCreatureAction_SheatheItemToInventory_ForEnflame@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@XZ);
//   now the shared class headers, with the base copy constructor declared out of line (COPYCTOR_DECL, as 0x006DFCE0).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_CLASS
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_IMPLICIT_DTOR   // ??_G 0x006A0950 calls the base destructor 0x0048C950, as its owner 0x0069F060
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_VIRTUALS
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_RTTI_DECLS
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CCreatureAction_SheatheItemToInventory_ForEnflame.h"
CCreatureActionBase* CCreatureAction_SheatheItemToInventory_ForEnflame::Clone() const
{
    return new CCreatureAction_SheatheItemToInventory_ForEnflame(*this);
}
