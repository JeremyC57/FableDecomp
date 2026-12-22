// CTCCarriedActionUseRead::OnActionUse(CThing& user) -- the first read of a book applies its bonus-item def to the reader's hero stats, then the book's interface-0x1a component is notified
// Leaf: ?OnActionUse@CTCCarriedActionUseRead@@UAEXAAVCThing@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E1EB0, 187 bytes (`ret 4`). OnActionUse(CThing&) slot 28.
// Callees: CDefClassBase::GetSubDef<CBonusItemDef> @ 0x007E1D30, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020
// (two inlined GetInterface lookups), CTCHeroStats::ApplyBonusItemEffects(CBonusItemDef*) @ 0x0057C4F1, the interface-0x1a
// component's OnShowEnded @ 0x005D8E50 (descriptive, as CEventShownItem 0x008116D0), the def's virtual slot 1 on the last release.
// Layout: CTCCarriedActionUseRead (Ego_r.pdb 0x1c) AlreadyRead +0x18; CThing bitset +0x20 (hero stats = type 4, `test byte
// [+20h],10h`; type 0x1a = bit 26), component map +0x44, def +0x70.
// Shape: the def object is taken out of the out pointer right after GetSubDef into a holder (ebx) whose destructor releases it
// with `dec [ebx+4] ; jne` (GOTCHAS 24f/retry 8: a holder with a direct `--count`); the AlreadyRead store sits inside the block.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007E1D30 is called under the home row's own name. The row takes its PDB name OnActionUse(CThing&), virtual (vtable slot 28), in place of vfunc_28.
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
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCCarriedActionUseRead.h"

void CTCCarriedActionUseRead::OnActionUse(CThing& user)
{
    if (!AlreadyRead) {
        CTCHeroStats* stats;
        CDefPointer<const CBonusItemDef> def;
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
        AlreadyRead = true;
    }
    CTCInventoryItem* item;
    if (ParentThing->GetTC(&item))
        item->ReturnToInventory();
}
