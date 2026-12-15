// CTCCarryable::GetCarrySlotActive() const -- fetch the parent thing's CCarryableDef through GetSubDef, read its ActiveCarrySlot (+0x28), release the def by hand and return the value
// Leaf: ?GetCarrySlotActive@CTCCarryable@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00705cc0, 52 bytes, thiscall, plain `ret`.
// Identity (proven): Ego_r.pdb ?GetCarrySlotActive@CTCCarryable@@QBEJXZ; GetSubDef<CCarryableDef> callee reading Ego_r.pdb CCarryableDef::ActiveCarrySlot +0x28; callers put things in a creature's hand (CCreatureAction_Drink::FinishAction 0x00847C90, CCreatureAction_GetItemOutOfPocket::PerformAction 0x00849D90 / 0x00849E80, CGameScriptInterface::MakeHeroCarryItemInHand 0x00897FA0, CAIStateGroup_TavernServer::OnReplace 0x009673B0, CTCInventoryWeapons::OnInitialActivate 0x005CB974); its sibling 0x00705D00 reads PassiveCarrySlot +0x30 (the bound GetCarrySlotPassive).
// Callees: CDefClassBase::GetSubDef<CCarryableDef>(CDefPointer<const CCarryableDef>*) const 0x005CC10E (Ego_r.pdb template member); the def's
//   Destroy() (vtable slot 1) on the last release.
// Layout: engine/CTCBase.h (ParentThing +0x04); retail CThing holds its definition pointer at +0x70 (as the landed
//   CTCStockItem::OnCreate 0x007F4E80; the Ego_r.pdb CThing layout differs there).
// Shape (family L018): the def pointer is zeroed after its address is pushed, the field is read before the hand-written
//   release (load / dec / store count, Destroy at zero, no null test) -- the landed 0x007F4F40 idiom.
#include "engine/CTCBase.h"
// Family (c) (PLAN3 S2_FC9): the def side comes from the shared headers (was a local CDefPointer / CCarryableDef / CDefClassBase model and a
//   same-TU stand-in GetSubDef body, which defined the PDB-named pick-any COMDAT
//   ??$GetSubDef@VCCarryableDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCarryableDef@@@@@Z with 11 fake bytes). The size-mode body opt-in
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCARRYABLEDEF_SIZE_BODY gives the home 0x005CC10E's 162 B copy in this /O2 TU; the shared CDefPointer's
//   destructor is the hand-written release (no null test once the body is visible).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCARRYABLEDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCarryableDef.h"
#include "engine/CDefinitionManager.h"
class CThing {                                             // Layout: retail definition pointer at +0x70
public:
    unsigned char _pad00[0x70];
    CDefClassBase* PDef;                                  // +0x70
};
class CTCCarryable : public CTCBase {
public:
    long GetCarrySlotActive() const;
};
long CTCCarryable::GetCarrySlotActive() const
{
    CDefPointer<const CCarryableDef> def;
    ParentThing->PDef->GetSubDef(&def);
    return def->ActiveCarrySlot;
}