#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVE
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ADDCLOTHINGTOTHING
#define FABLE_RETAIL_STLP_FIND
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CThingBaseDef.h"
#include "stlport/fable_algorithm.h"
// Same-TU bodies of the def lookups retail's TU holds (out of line in retail: GetDef<CThingBaseDef> 0x0042AF3C, GetDef<CThingObjectDef>
// 0x0042B040, GetSubDef<CHeroSuitDef> 0x005935C4, GetSubDef<CAppearanceModifierDef> 0x0057FF92).
#pragma auto_inline(off)
template <class T>
bool CDefClassBase::GetSubDef(CDefPointer<const T>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(T::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
template <class T>
bool CDefinitionManager::GetDef(long index, CDefPointer<const T>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (!def.IsNull()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
// STLport 4.6 _list.h _List_base constructor / destructor bodies (retail keeps them out of line: 0x0042AB58 / 0x0042AB73).
template <class _Tp, class _Alloc>
std::_List_base<_Tp, _Alloc>::_List_base(const _Alloc&) : _M_node(allocator<_List_node<_Tp> >(), 0)
{
    _List_node<_Tp>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
#pragma auto_inline(on)

void CTCInventoryClothing::AddClothingToThing(long item, CThing* thing)
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (thing->GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers)) {
        CDefPointer<const CThingBaseDef> itemDef;
        GetDefinitionManager().GetDef(item, &itemDef);
        CDefPointer<const CHeroSuitDef> suitDef;
        std::list<long> worn;
        modifiers->GetAppearanceModifierList(worn, APPEARANCE_CLOTHING);
        if (itemDef->GetSubDef(&suitDef)) {
            std::list<long>::iterator node = worn.begin();
            std::vector<EClothingSuitPart> keptParts;
            for (; node != worn.end(); ++node) {
                CDefPointer<const CThingBaseDef> wornDef;
                CDefPointer<const CAppearanceModifierDef> wornModifier;
                if (GetDefinitionManager().GetDef(*node, &wornDef)) {
                    if (wornDef->GetSubDef(&wornModifier)) {
                        if (wornModifier->IsRemoveable)
                            modifiers->RemoveAppearanceModifier(*node);
                        else
                            keptParts.push_back(wornModifier->SuitPart);
                    }
                }
            }
            for (std::map<EClothingSuitPart, long>::const_iterator part = suitDef->SuitParts.begin(); part != suitDef->SuitParts.end(); ++part) {
                if (GetNumberOfItemsOfTypeInInventory(part->second) > 0) {
                    EClothingSuitPart* kept = std::find(keptParts.begin(), keptParts.end(), part->first);
                    if (kept == keptParts.end())
                        modifiers->AddAppearanceModifierWithReplace(part->second);
                }
            }
        } else {
            CDefPointer<const CAppearanceModifierDef> clothing;
            EClothingSuitPart suitPart = CLOTHING_SUIT_HEAD;
            if (itemDef->GetSubDef(&clothing))
                suitPart = clothing->SuitPart;
            std::list<long>::iterator it = worn.begin();
            while (it != worn.end()) {
                CDefPointer<const CThingBaseDef> wornDef;
                CDefPointer<const CAppearanceModifierDef> wornModifier;
                if (GetDefinitionManager().GetDef(*it, &wornDef)) {
                    if (wornDef->GetSubDef(&wornModifier)) {
                        if (wornModifier->SuitPart == suitPart) {
                            if (!wornModifier->IsRemoveable)
                                return;
                            it = worn.erase(it);
                        } else
                            ++it;
                    }
                }
            }
            modifiers->RemoveAllAppearanceModifiers(APPEARANCE_CLOTHING);
            modifiers->AddAppearanceModifierWithReplace(item);
            if (ParentThing == thing && !clothing.IsNull() && !clothing->IsRemoveable) {
                std::vector<std::pair<EClothingSuitPart, NUISystem::CComponent*> >::iterator entry = ClothingMenuEntries.begin();
                while (entry != ClothingMenuEntries.end()) {
                    if (entry->first == clothing->SuitPart) {
                        NUISystem::CComponent* arrow = entry->second->FindChild("PC_MENU_ENTRY_ARROW");
                        if (arrow) {
                            NUISystem::CDeletion deletion;
                            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                            arrow->SetDeletion(deletion);
                        }
                        entry->second->MakeUnavailableDynamically();
                        entry = ClothingMenuEntries.erase(entry);
                    } else
                        ++entry;
                }
            }
            for (std::list<long>::iterator node = worn.begin(); node != worn.end(); ++node)
                modifiers->AddAppearanceModifierWithReplace(*node);
        }
    }
}