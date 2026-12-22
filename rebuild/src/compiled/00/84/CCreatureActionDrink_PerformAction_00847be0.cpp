// CCreatureAction_Drink::PerformAction() -- if the drink is still alive and its definition has a CBonusItemDef sub-def, apply the bonus to the drinker's CTCHeroStats
// Leaf: ?PerformAction@CCreatureAction_Drink@@UAEXXZ
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's CArray member Data is the header's CArray base (Ego_r: CVectorMap derives CArray<pair<K,V> >): Data.end() / begin() / size() read through the base; the local same-TU LowerBound bodies removed (the header defines the same-TU noinline bodies).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00847BE0, 164 bytes, thiscall virtual, plain `ret`.
// Identity (proven): RTTI vtable 0x0127473C (.?AVCCreatureAction_Drink@@) slot 3 = PerformAction; Ego_r.pdb / FableWin.pdb
//   ?PerformAction@CCreatureAction_Drink@@UAEXXZ.
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50, CDefClassBase::GetSubDef<CBonusItemDef>(CDefPointer<const
//   CBonusItemDef>*) const 0x007E1D30 (Ego_r / FableWin ??$GetSubDef@VCBonusItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@
//   $$CBVCBonusItemDef@@@@@Z), CVectorMap<ETCInterfaceType,CTCBase*,..>::LowerBound 0x0040F020 (inlined CThing::GetTC, 4 = CTCHeroStats),
//   CTCHeroStats::ApplyBonusItemEffects(const CBonusItemDef&) 0x0057C4F1, CIVCountedPointeeBase::Delete() const (virtual slot 1).
// Layout: Ego_r CCreatureAction_Drink::PThingToDrink CIntelligentPointer<CThing> (+0xB4 Ego_r, +0xA8 retail), PThingPreviouslyCarrying
//   (+0xB0); CThing::PBaseDef +0x70 (read through the inline CThing::PeekBaseDef() const); CIVCountedPointeeBase::IVRefCount +0x04.
// Shape: a same-TU noinline body of GetSubDef<CBonusItemDef> lets VC7.1 reuse the def pointer's frame word for the lookup key.
// ---- Shared model (retail layouts; names from Ego_r.pdb / FableWin.pdb) ----
// B_STRONG_21 (2026-12-22): the row's own copy of 0x007E1D30 is replaced by the shared header's body, so the object emits the pick-any copy its home row emits.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CBONUSITEMDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBONUSITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_APPLYBONUSITEMEFFECTS
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureAction_Drink.h"

void CCreatureAction_Drink::PerformAction()
{
    if (PThingToDrink.GetPItem() && !PThingToDrink->IsDead()) {
        CDefPointer<const CBonusItemDef> def;
        CTCHeroStats* stats;
        if (PThingToDrink->PeekBaseDef().GetSubDef(&def) && PCreature->GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
    }
}
