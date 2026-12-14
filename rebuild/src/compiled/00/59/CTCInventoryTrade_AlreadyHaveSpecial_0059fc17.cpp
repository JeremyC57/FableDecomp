// Leaf: ?AlreadyHaveSpecial@CTCInventoryTrade@@AAE_NJ@Z
// Flags: /O2 /Oy /W3
// Inline-budget: 0059FD88 calls the physical 44-byte tattoo conflict predicate. Its visible read-only body and the 34-byte basic-string equality preserve the card and list size across the loop. The vector destructor uses its native size-mode, frame-pointer-omitted profile.
// FableWin 02306D6C has the real enum queries and a single unsigned loop counter.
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

#ifndef FABLE_TEST_DECLARATIONS_0059FC17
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

#pragma optimize("ty",on)

template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CBasicString<char>::operator==(const CBasicString<char>& other) const
{
    if (StringLength != other.StringLength)
        return false;
    return Compare(PData, other.PData) == 0;
}
#pragma optimize("sy",on)
inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CTattooDef::IsConflicting(const CTattooDef& other) const
{
    unsigned long shared = other.CoversBodyAreaFlags & CoversBodyAreaFlags;
    if (shared) {
        if (shared != 8) return true;
        if (other.SpecificCoversBodyAreaFlags & SpecificCoversBodyAreaFlags) return true;
        if (SpecificCoversBodyAreaFlags == 0) return true;
        if (other.SpecificCoversBodyAreaFlags == 0) return true;
    }
    return false;
}

#pragma optimize("sy",on)
namespace std {
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
vector<CDefPointer<const CTattooDef> >::~vector() {
    _Destroy(this->_M_start, this->_M_finish);
}
}
#pragma optimize("s",on)
#pragma optimize("y",off)
bool CTCInventoryTrade::AlreadyHaveSpecial(long def_index)
{
    CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(def_index);
    if (!phair_card_def.IsNull()) {
        CTCHeroAttachableAppearanceModifiers* ptc_modifiers;
        if (GetParentThing().GetTC(&ptc_modifiers) &&
            ptc_modifiers->IsWearingAppearanceModifier(phair_card_def->HairObject, APPEARANCE_HAIR))
            return true;
    }
    CDefPointer<const CTattooDef> ptattoo_card_def = CTCInventoryItem::GetTattooCardDef(def_index);
    if (!ptattoo_card_def.IsNull()) {
        CTCHeroMorph* ptc_morph;
        GetParentThing().GetTC(&ptc_morph);
        if (ptc_morph) {
            std::vector<CDefPointer<const CTattooDef> > tattoos;
            ptc_morph->GetTattoos(tattoos);
            if (tattoos.empty()) {
                if (ptattoo_card_def->RemovesAllTattoos)
                    return true;
                return false;
            }
            if (ptattoo_card_def->RemovesAllTattoos) {
                if (tattoos.size() == 1 && ptc_morph->HasAPermanentTattooCoveringArea())
                    return true;
                return false;
            }
            for (unsigned long count = 0; count < tattoos.size(); ++count) {
                if (tattoos[count]->BankIndex == ptattoo_card_def->BankIndex) {
                    if (tattoos[count]->BankIndex == -1 && ptattoo_card_def->BankIndex == -1) {
                        if (tattoos[count]->CustomFileName == ptattoo_card_def->CustomFileName)
                            return true;
                    } else {
                        return true;
                    }
                } else if (tattoos[count]->Permanent && tattoos[count]->IsConflicting(*ptattoo_card_def)) {
                    return true;
                }
            }
        }
    }
    CDefPointer<const CThingBaseDef> pbase_def;
    CDefPointer<const CHeroTitleDef> ptitle_def;
    if (GetDefinitionManager().GetDef(def_index, &pbase_def) && pbase_def->GetSubDef(&ptitle_def)) {
        CTCHero* ptc_hero;
        GetParentThing().GetTC(&ptc_hero);
        if (ptc_hero && ptc_hero->GetHeroTitleDefIndex() == def_index)
            return true;
    }
    return false;
}

#endif
