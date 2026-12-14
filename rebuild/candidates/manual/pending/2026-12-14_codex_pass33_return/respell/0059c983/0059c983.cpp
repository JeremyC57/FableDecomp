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
