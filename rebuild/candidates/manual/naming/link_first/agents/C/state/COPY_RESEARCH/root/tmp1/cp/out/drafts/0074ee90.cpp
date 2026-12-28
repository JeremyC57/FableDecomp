// CTCContainerRewardHero::RewardHeroWithItems() -- give the controlled hero the container's reward: its gold through CTCHeroStats::AddMoney and its items through CTCHeroReceiveItems::GiveItems; an empty container shows TXT_SIGN_NOTHING as a subtitle (unless the chest def turns that off) and reports false
// Leaf: ?RewardHeroWithItems@CTCContainerRewardHero@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074EE90, 484 bytes, thiscall plain `ret`, returns bool. Callers 0x007507F6 / 0x0081235B /
//   0x00898D35. Ego_r.pdb ?RewardHeroWithItems@CTCContainerRewardHero@@QAE_NXZ (the catalog label is right); it is the only
//   caller besides 0x0074EC77 of GetRewardItems 0x0074E860 (FableWin/Ego_r ?GetRewardItems@CTCContainerRewardHero@@IAEX...@Z).
// Callees (PDB spellings): CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970,
//   CPlayer::GetPControlledCreature 0x00487DC0 (`add ecx,2Ch ; jmp GetPItem`: Ego_r CPlayer::ControlledCreature +0x2C),
//   CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (non-const, out of line here; interfaces 0xCB
//   CTCHeroReceiveItems and 4 CTCHeroStats), CTCContainerRewardHero::GetRewardItems 0x0074E860,
//   CDefClassBase::GetSubDef<CChestDef> 0x0074F7D0, NGameText::CDataBank::GetTextBySymbol 0x009C95E0, CTCBase::PeekComponent
//   0x00686D60, CSubtitleRenderer::SetText 0x00492E4B, CTCHeroStats::AddMoney 0x0057B327, CTCHeroReceiveItems::GiveItems
//   0x007CA9E0, ~vector<pair<long, CCharString> > 0x004E34B2, CCharString 0x0099EBF0 / 0x0099EAE0, ~CWideString 0x0099B510.
// Layout: Ego_r CMainGameComponent PTextBank +0x14 (CCountedPointer<NGameText::CDataBank>), PCutSceneMainFont +0x1614C
//   (CCountedPointer<CFontBank>); CPlayerGui SubtitleRenderer +0x18; CChestDef DisplayMessageOnEmpty +0x2C; CThing interface
//   bits +0x20, interface map +0x44, PBaseDef +0x70, dead bit +0x91 bit 0.
// Globals: CMainGameComponent::PMainGameComponent 0x013B86A0 (ESTABLISHED_SPELLINGS; read through the inline static Get(), naming wave 18),
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790 (private static CCountedPointer<CPlayerGui>, read through the inline static Get()).
// Shape: the unit sees the bodies of CVectorMap::LowerBound (0x0040F020) and of GetRewardItems (0x0074E860, its true text), both called out of
//   line: LowerBound's register facts keep the zero in ebx across the lookup (the receiver spills to 0x18), and the visible GetRewardItems homes
//   the chest def and the subtitle temporaries in the dead gold/key slots (declared only: DIFFERENT at 0x44). `gold <= 0 &&
//   items.empty()` first, then the gold arm, then the items arm gives retail's jump-threaded block order; the hero
//   stats lookup leaves the local unwritten when the hero has no such component (its miss reads the receiver slot, as retail does); the
//   font and the text bank come through the Ego_r inline accessors CMainGameComponent::PeekCutSceneMainFont / GetTextBank.
// Inline-budget: noinline through FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE / _ERASE_RANGE_OUTOFLINE / _AT_OUTOFLINE and the GetDef / GetSubDef body
//   switches -- the calls 0x0074FE50, 0x0074FB20, 0x0074CBC0, 0x0074F760, 0x0042AF3C, 0x0074F6A0 and 0x006AE320 in this unit's copy of 0x0074E860
//   and GetSubDef<CChestDef> 0x0074F7D0 in the row (without the first two switches that copy has 1137 and 1089 bytes against 1005).
// The switches down to FABLE_RETAIL_CTCCONTAINERREWARDHERO_GETREWARDITEMS are those of the row of 0x0074E860.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_CCONTAINERREWARDHERODEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_CGOLDDEF_TYPENAME_INLINE   // PLAN3 N2 S2_SIZE2: inline StatGetTypeName, so the GetSubDef<CGoldDef> pick-any copy equals the home 0x006AE320 (was a call)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CGOLDDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF349: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_AT_OUTOFLINE
#define FABLE_RETAIL_CTCCONTAINERREWARDHERO_GETREWARDITEMS
#define FABLE_RETAIL_CTCCONTAINERREWARDHERO_REWARDHEROWITHITEMS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BOASTS
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_GIVEITEMS
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDATABANK
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGoldDef.h"
#include "engine/CTCGold.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCContainerRewardHero.h"
#include "engine/CContainerRewardHeroDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroReceiveItems.h"
#include "engine/CChestDef.h"
#include "fable_game_text_bank.h"

#include "engine/CObjectFamilyDef.h"
namespace std { template<> vector<pair<long, CCharString> >::~vector(); }   // 0x004E34B2, called out of line

// The true text of 0x0074E860 (its row holds the same): this unit's copy is pick-any and equal to the home.
inline void CTCContainerRewardHero::GetRewardItems(std::vector<std::pair<long,CCharString> >& items, long& gold)
{
    gold = 0;
    items.clear();
    const CTCGold* gold_tc;
    if (GetParentThing().PeekTC(&gold_tc))
        gold = gold_tc->GetGold();
    long potion_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("OBJECT_DYNAMIC_POTION_DUMMY");
    long resurrection_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("OBJECT_DYNAMIC_RESURRECTION_DUMMY");
    if (!ContainerItems.empty()) {
        for (unsigned long i = 0; i < ContainerItems.size(); ++i) {
            if (ContainerItems[i].first == potion_index) {
                long index = GetDynamicPotionDefIndex();
                if (index > 0)
                    items.push_back(std::pair<long,CCharString>(index, ContainerItems[i].second));
            } else if (ContainerItems[i].first == resurrection_index) {
                long index = GetDynamicResurrectionDefIndex();
                if (index > 0)
                    items.push_back(std::pair<long,CCharString>(index, ContainerItems[i].second));
                else
                    gold += 20;
            } else
                items.push_back(ContainerItems[i]);
        }
        ContainerItems.clear();
        return;
    }
    CDefPointer<const CContainerRewardHeroDef> def;
    if (GetParentThing().PeekBaseDef().GetSubDef(&def) && !def->ObjectFamilies.empty()) {
        long family = GFRandom(def->ObjectFamilies.size(), PeekWorld().GetWorldSeed());
        CDefPointer<const CObjectFamilyDef> family_def;
        if (GetDefinitionManager().GetDef(def->ObjectFamilies.at(family), &family_def)) {
            long index = family_def->GetRandomObject();
            if (index > 0) {
                CDefPointer<const CThingBaseDef> thing_def;
                if (GetDefinitionManager().GetDef(index, &thing_def)) {
                    CDefPointer<const CGoldDef> gold_def;
                    if (thing_def->GetSubDef(&gold_def)) {
                        CreateNewObject(index, GetParentThing().GetPos(), C3DVector(0.0f, 0.25f, 0.25f), "");
                        return;
                    }
                }
                if (index == potion_index)
                    index = GetDynamicPotionDefIndex();
                else if (index == resurrection_index) {
                    index = GetDynamicResurrectionDefIndex();
                    if (index == 0)
                        gold += 20;
                }
                if (index > 0)
                    items.push_back(std::pair<long,CCharString>(index, ""));
            }
        }
    }
}

bool CTCContainerRewardHero::RewardHeroWithItems()
{
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCHeroReceiveItems* receiver;
    if (hero && !hero->IsDead() && hero->GetTC(&receiver)) {
        long gold = 0;
        std::vector<std::pair<long, CCharString> > items;
        GetRewardItems(items, gold);
        if (gold <= 0 && items.empty()) {
            CDefPointer<const CChestDef> chestDef;
            bool found = GetParentThing().GetPBaseDef()->GetSubDef(&chestDef);
            if (!found || chestDef->DisplayMessageOnEmpty) {
                CWideString text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TXT_SIGN_NOTHING");
                CPlayerGui::Get().GetSubtitleRenderer().SetText(PeekComponent().PeekCutSceneMainFont(), text, 0x122, 0.0f, false, true);
            }
            return false;
        }
        if (gold > 0) {
            CTCHeroStats* stats;
            hero->GetTC(&stats);
            if (stats)
                stats->AddMoney(gold, true);
        }
        if (!items.empty()) {
            receiver->GiveItems(items, GetParentThing(), true);
            return true;
        }
    }
    return false;
}
