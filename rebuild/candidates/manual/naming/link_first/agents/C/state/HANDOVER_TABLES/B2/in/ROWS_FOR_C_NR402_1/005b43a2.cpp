// CTCInventoryClothing::AddClothingToThing(long, CThing*) -- dress a thing in a clothing item or a whole hero suit, replacing the worn pieces it displaces
// Leaf: ?AddClothingToThing@CTCInventoryClothing@@QAEXJPAVCThing@@@Z
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_FIND
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"   // free 0x00BFEA14

#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// STLport 4.6 list<long> (stlport/fable_containers.h): _List_base constructor 0x0042AB58 / destructor 0x0042AB73 out of line
// (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE), erase(iterator) out of line at 0x00429B02 (explicit specialisation, declared only).
template<> std::list<long>::iterator std::list<long>::erase(std::list<long>::iterator position);   // 0x00429B02
#include "engine/EClothingSuitPart.h"
template<> void std::vector<EClothingSuitPart>::push_back(const EClothingSuitPart&);   // 0x005BBA94
// std::find<EClothingSuitPart*, EClothingSuitPart> 0x005BA7F9, declared by FABLE_RETAIL_STLP_FIND
#include "stlport/fable_algorithm.h"
// The definitions and their lookups come from the shared headers. GetDef<CThingBaseDef> 0x0042AF3C is the shared body. The bodies of
// GetSubDef<CHeroSuitDef> 0x005935C4 and GetSubDef<CAppearanceModifierDef> 0x0057FF92 are the ones the landed 0x005B8743 has; Fable.exe calls all three
// out of line. The two stand here as specialisations because the function needs them in sight: with declarations alone it has 1,015 bytes. No keyword or
// pragma is needed, VC7.1 calls them by itself.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CThingBaseDef.h"
#pragma optimize("s", on)                                    // below the includes: the headers' own inline functions stay as their homes have them
template <> bool CDefClassBase::GetSubDef<CHeroSuitDef>(CDefPointer<const CHeroSuitDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CHeroSuitDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
template <> bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CAppearanceModifierDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
// NF51 (round 7): the UI component and the deletion come from the shared headers (were local CComponentList / SActionParamPair /
// NUISystem::CComponent models; the string is fable_string.h). The 8-byte "pair<unsigned long, list<CComponent*> >" is
// NUISystem::CDeletion {Method, AssociatedParents} (engine/NUISystem_CDeletion.h): it goes to CComponent slot 62 (+0xF8)
// SetDeletion(NUISystem::CDeletion) by value (engine/NUISystem_CComponent.h), so 0x0042BED4 / 0x0042CD84 are
// ??0CDeletion@NUISystem@@QAE@XZ / ??0CDeletion@NUISystem@@QAE@ABV01@@Z (FABLE_RETAIL_CDELETION) and Method 1 = UI_DELETE_THIS_INSTANCE;
// slot 3 is FindChild(CCharString), slot 93 MakeUnavailableDynamically (was Slot93). The AssociatedParents destructor call is
// _List_base<CComponent*>::~_List_base 0x0042ABCA (NF241, 2026-11-22: was an explicit `~list()` specialisation binding
// ??1?$list there; retail 0x0042B6D2 is list<CComponent*>'s own `~list() {}`, a 5-byte `jmp 0x0042ABCA`), declared out of line by
// FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE like this TU's list<long> base.
#define FABLE_RETAIL_CDELETION
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CDeletion.h"
// The erase of ClothingMenuEntries is called out of line, 0x005BAAE3.
typedef std::pair<EClothingSuitPart, NUISystem::CComponent*> TClothingMenuEntry;
template<> std::vector<TClothingMenuEntry>::iterator std::vector<TClothingMenuEntry>::erase(std::vector<TClothingMenuEntry>::iterator position);
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33            // GetTC calls bitset<274>::test 0x00410DE0
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED      // declares GetNumberOfItemsOfTypeInInventory
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ADDCLOTHINGTOTHING
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_EDIT
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER       // 0x0040F020 is compiled for speed
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#pragma optimize("s", on)                                    // the opt-in above ends in the command line's mode
// R&D I-3: the list ctor's same-TU out-of-line body (it builds only the sentinel) lets the default allocator
// temporary be homed in the dead byte of the `thing` argument slot, as in retail.
template<> std::_List_base<long, std::allocator<long> >::_List_base(const std::allocator<long>&)
    : _M_node(std::allocator<std::_List_node<long> >(), 0)
{
    std::_List_node<long>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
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
            EClothingSuitPart suitPart = (EClothingSuitPart)0;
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
                std::vector<TClothingMenuEntry>::iterator entry = ClothingMenuEntries.begin();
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
