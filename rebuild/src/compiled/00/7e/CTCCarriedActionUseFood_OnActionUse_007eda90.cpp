// CTCCarriedActionUseFood::OnActionUse(CThing& user) -- eat the carried food: run the base use hook, apply the food's bonus-item sub-def to the user's hero stats (when the def has one and the user has hero stats), play the user's "EAT_FOOD" sound criteria, then kill the food
// Leaf: ?OnActionUse@CTCCarriedActionUseFood@@UAEXAAVCThing@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EDA90, 239 bytes, thiscall, `ret 4`; vtable slot 28 (the catalog's vfunc_28).
// Identity: Ego_r.pdb (0x007E77B0) / FableWin.pdb (0x02549110) ?OnActionUse@CTCCarriedActionUseFood@@UAEXAAVCThing@@@Z.
// Statement order: FableWin's /Od body: the base OnActionUse, a CDefPointer<const CBonusItemDef> local, `if (GetParentThing()
//   .PeekBaseDef().GetSubDef(&def))` with the hero-stats pointer (initialised 0) fetched by GetTC inside it and
//   ApplyBonusItemEffects(*def); a sound-player pointer (initialised 0), GetTC, PlayAttachedCriteria("EAT_FOOD", false, false,
//   false, -1) on a temporary CCharString; `ParentThing->Kill(true)` read from the +4 member; the def pointer's destructor.
// Callees: CTCActionUseBase::OnActionUse 0x007EAB90, GetSubDef<CBonusItemDef> 0x007E1D30, CVectorMap::LowerBound 0x0040F020 (the
//   inline GetTC), CTCHeroStats::ApplyBonusItemEffects 0x0057C4F1, CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00, CThing::Kill 0x004C9B80, the def's virtual Delete (slot 1).
// Shape: retail keeps the def pointer in esi across Kill and releases it in place (`dec [esi+4]`): the GetSubDef<T> body is visible
//   in the TU (engine/CDefClassBase_GetSubDef.h, FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, GOTCHAS agentNF25b), so c2 knows the
//   out pointer does not escape. Without it: DIFFER 243v239 (Object reloaded after Kill, load/dec/store release).
// Pick-any: the object emits header COMDATs; the bound ones are EQ to retail (rel32 masked): GetSubDef<CBonusItemDef> 0x007E1D30
//   (182; the leaf calls it), CVectorMap::LowerBound 0x0040F020 (60), bitset<276>::test 0x00410DE0 (63), CThing::HasTC 0x004118C0
//   (58). No NEQ copy. The owner row 0x007E1D30 is a strong `template<>` specialization (local model): GOTCHAS nf135 (LNK2005 in object
//   mode) -- re-author it on the shared body before this row links beside it (coordinator).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CBONUSITEMDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBONUSITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_APPLYBONUSITEMEFFECTS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefPointer.h"
#include "engine/CBonusItemDef.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCCarriedActionUseBase.h"
#include "engine/CDefClassBase_GetSubDef.h"

class CTCCarriedActionUseFood : public CTCCarriedActionUseBase {   // no shared header
public:
    virtual void OnActionUse(CThing& user);                          // slot 28 0x007EDA90
};

void CTCCarriedActionUseFood::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CDefPointer<const CBonusItemDef> bonus_item_def;
    if (GetParentThing().PeekBaseDef().GetSubDef(&bonus_item_def)) {
        CTCHeroStats* hero_stats = 0;
        if (user.GetTC(&hero_stats))
            hero_stats->ApplyBonusItemEffects(*bonus_item_def);
    }
    CTCSoundPlayer* sound_player = 0;
    if (user.GetTC(&sound_player))
        sound_player->PlayAttachedCriteria("EAT_FOOD", false, false, false, -1);
    ParentThing->Kill(true);
}