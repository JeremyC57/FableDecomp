// CTCInventoryTrade::IsSpecialCase(long itemType) -- an item is a special trade case when it is a hair card or a tattoo card, or when its definition carries a hero-title sub-def
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059C983, length 274 bytes, `ret 4`. Frame-pointer size TU: optimize("y",off) +
// ("s",on). FableWin.pdb ?IsSpecialCase@CTCInventoryTrade@@QAE_NJ@Z.
// Callees: GetHairCardDef(long) @ 0x005D9A10 and GetTattooCardDef(long) @ 0x005D9AA0 (`__fastcall`, a counted def pointer by
// value through the hidden pointer; the catalog labels both GetHairCardDef), CTCBase::GetDefinitionManager() const @ 0x006869D0,
// CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const @ 0x0042AF3C, CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>*) const @
// 0x005B1E5A (its StatGetTypeName literal at 0x005B1E64 is "CHeroTitleDef"; was spelt GetSubDef<CAbilityDef>), the defs'
// virtual slot 1 on release.
// Shape: the landed ProcessTradeAction (0x005AEBFE) card-def temporaries (long-form release through the def's
// ReleaseTemporary; the tattoo pointer's dtor also clears its word); the item def and its hero-title sub-def are owning out
// slots (zeroed from the esi zero register, short-form release) filled by same-TU out-only stand-ins of GetDef and
// GetSubDef, so VC7.1 keeps the fetched defs in edi/ecx; one `&&` test, and every dtor forced inline so the true and false
// exits each get their own release chain.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-ins for GetDef<CThingBaseDef> 0x0042AF3C and GetSubDef 0x005B1E5A: they only write the out slot, so VC7.1
//   knows the slots do not escape (retail's link-time knowledge) and keeps the fetched defs in registers.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0059c983 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsSpecialCase@CTCInventoryTrade@@QAE_NJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("ty",on)

#define FABLE_RETAIL_CCHARSTRING

#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBASICSTRING_EQ_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_INVENTORY_TRADE_TITLE_ACCESSOR_PASS32
#define FABLE_RETAIL_CTCHERO_TITLEOBJECT
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE

#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
#define FABLE_RETAIL_SHOP_TITLE_TYPENAME_PASS29
#define FABLE_RETAIL_CBASICSTRING_CHAR_COMPARE_MINIMAP_PASS26
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER

#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/CTCHero.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTattooDef.h"
#include "engine/CHairCardDef.h"
#include "engine/CTCInventoryItem.h"


#ifndef FABLE_TEST_DECLARATIONS_0059C983
// The title lookup is the native 005B1E5A instantiation.
#pragma optimize("sy",on)
#pragma auto_inline(off)
template <> inline bool CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CHeroTitleDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#pragma auto_inline(on)


#pragma optimize("y",off)
#pragma optimize("s",on)

bool CTCInventoryTrade::IsSpecialCase(long def_index)
{
    CDefPointer<const CHairCardDef> hair = CTCInventoryItem::GetHairCardDef(def_index);
    if (!hair.IsNull())
        return true;
    CDefPointer<const CTattooDef> tattoo = CTCInventoryItem::GetTattooCardDef(def_index);
    if (!tattoo.IsNull())
        return true;
    CDefPointer<const CThingBaseDef> item;
    CDefPointer<const CHeroTitleDef> title;
    if (GetDefinitionManager().GetDef(def_index, &item) && item->GetSubDef(&title))
        return true;
    return false;
}

#endif
