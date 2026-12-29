// CTCInventoryMap::ConstructPCMapList(bool check_only, bool* has_regions) -- build the PC map / teleport list: one branch entry per region to show (world-map regions, or teleporter regions plus quest-card and guild-seal recall targets), each with subtitle, description, zoom or teleport sub-list and mini map, the world-map zoom states and the region markers
// NF114 (2026-11-20, q11634..q11638): CUIScreenUnitConverter's five statics are private (`@@0`: Ego_d.pdb PUB32 + FableWin.pdb
//   LF_STMEMBER attrs = private; DefaultBackBufferWidth / Height are the original names of the 640 / 480 words 0x01375CD4 / 0x01375CD8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0060EEB0, 10,254 bytes, thiscall `ret 8`, esp frame 0x2B8 (no EH frame). Graded RELOCATION_MATCH (acctC agentC4) on today's rebuild/include + the agentC4 hdr/ overlay. Pair: the same-TU CreateMapMarkers 0x005FF190 body below must stay visible (without it the frame and colouring change); it is that row's source.
// Leaf: ?ConstructPCMapList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@_NPA_N@Z
// Out-of-line copies with the bodies of their homes (the switches with which the row 0x006224C0 carries its unit; engine/CTCInventoryQuests.h holds the CUIState map).
// Inline-budget: inline_depth(0) -- seven Reset calls of CreateMapMarkers that Fable.exe makes (0x005FF208 0x005FF454 0x005FF4E2 0x005FF571 0x005FF978 0x005FF9B3 0x005FF9E1);
// the size body would be expanded there, as it is at 0x005FF8EC and 0x005FFD4B.
// Inline-budget: inline_depth(0) -- the call of GetDef<CUIMiscThingsDef> 0x0042B312 at 0x0060F62B; CreateMapMarkers expands the same lookup (0x005FFEA0), so its body is
// visible, and without the pragma it would be expanded here too (10,332 for 10,254 bytes).
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- map<unsigned long, CUIState>::operator[] 0x0042D5B1 calls the tree walk 0x0042AD6C;
// with the switch the copy of it has the bytes of its home.
// Inline-budget: FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE (shared header) -- Fable.exe calls 0x0042D5B1 at every state lookup here; without it VC7.1 expands
// the size body in the copy of CreateMapMarkers 0x005FF190.
// Inline-budget: FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26 (shared header) -- the CUIState copy constructor 0x00429E29 expands the colour copy, as its own row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // this file only takes the addresses of the deleters 0x00429F43 (CAction) and 0x00428B10 (CComponent); no copies here
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33
#define FABLE_RETAIL_QUEST_UI_SIZE_OWNERS_PASS33
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CDATABANK
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
// Inline-budget: FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33 (shared header) -- the lookup of the quest card calls LowerBound 0x0040F020 at 0x0060F20D; CreateMapMarkers, whose body is
//   visible here, expands LowerBound, so without the switch it is expanded there too.
#define FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CSPRITE
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY_EXPANDED
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CRGBCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR_INLINE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE_MINIMAPGRAPHIC
#define FABLE_RETAIL_CTCINVENTORYMAP_QUESTMARKERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_ZOOM
#define FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER
#define FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND
#define FABLE_RETAIL_CTCINVENTORYMAP_PCMAPLIST
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORT
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION_ALL
#define FABLE_RETAIL_CTCINVENTORYMAP_GUILDSEALRECALLREGION
#define FABLE_RETAIL_CWORLDMAP_REGIONCOUNT
#define FABLE_RETAIL_CTCQUESTCARD_TELEPORTERREGIONNAME
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_ASSIGN
#define FABLE_RETAIL_CWORLD_GUILDSEALRECALLPOS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE
#define FABLE_RETAIL_CREGION_WORLDMAPNAMEGRAPHIC
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCINVENTORYMAP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
// Pick-any (NF361): CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) takes the engine/CDefinitionManager.h body
//   (GETDEF_GLOBAL_BODY with the retail re-reading SetDynamicCast) in place of the former same-TU template, and the NF349 size-body
//   opt-in gives the out-of-line GetDef<NUISystem::CUIMiscThingsDef> copy owner 0x0042B312's optimize("y", off) / ("s", on) body
//   (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "stlport/fable_containers.h"
#include "stlport/fable_action_params_list.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "fable_game_text_bank.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CZoomingComponent.h"
#include "engine/NUISystem_CComponentContainer.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/CText.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"
#include "engine/CQuestManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CTCInventoryQuests.h"

using namespace NUISystem;
#pragma auto_inline(off)
// (NF361) CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*): engine/CDefinitionManager.h GETDEF_GLOBAL_BODY (see the defines above).
#pragma auto_inline(on)
// The unit's earlier use of the implicit std::map<long, std::pair<long, long> >::~map (see the row 0x005FF190; never called).
inline void DefineRegionQuestMapDestructor() { std::map<long, std::pair<long, long> > counts; }
// Ego_r.pdb / FableWin.pdb ?GetGuildSealRecallRegion@CTCInventoryMap@@ABEJXZ (landed out of line at 0x005FA990, same text): retail
// calls it at 0x0060F458 and expands it in the two loops (0x0060FDCB..0x0060FE33, 0x00610048..0x006100B2).
inline long CTCInventoryMap::GetGuildSealRecallRegion() const
{
    const C3DVector& recallPos = PeekWorld().GetGuildSealRecallPos();
    if (recallPos.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        const CWorldMap& worldMap = PeekWorld().PeekWorldMap();
        return worldMap.GetRegionNumberMapIsIn(worldMap.GetMapNumberAt(recallPos));
    }
    return 0;
}

#pragma auto_inline(off)
void CTCInventoryMap::CreateMapMarkers(NUISystem::CComponent* parent, std::vector<CRegion>& regions)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> marker;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        marker.Reset(manager->CreateComponent("UI_HERO_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        NUISystem::CSprite* heroMarker = GFDebugPDynamicCast(marker.Get(), (NUISystem::CSprite*)0);
        C2DVector heroPosition = GetWorldMap().GetRegion(GetWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())).GetWorldMapOffset();
        marker->GetStates()[0].Position = heroPosition;
        CTCPhysicsBase* physics = hero->GetPhysicsTC();
        if (physics)
            heroMarker->SetAngle(1.0f - physics->GetFacingAngleXY());
        parent->AddChild(marker);
    }
    unsigned long i = 0;
    if (i < regions.size())
    for (; i < regions.size(); ++i) {
        const CCharString& regionName = regions[i].GetName();
        std::list<CIntelligentPointer<CThing> > cards = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetActiveQuestCards();
        std::list<CIntelligentPointer<CThing> >::iterator it = cards.begin();
        if (!cards.empty())
        for (; it != cards.end(); ++it) {
            CTCQuestCard* card;
            (*it)->GetTC(&card);
            CCharString teleporterRegion = card->GetTeleporterRegionName();
            if (card->GetTeleporterRegionName() == regionName) {
                if (card->IsCore()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    marker.Reset(manager->CreateComponent("UI_CORE_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    marker->GetStates()[0].Position = regions[i].GetWorldMapOffset();
                    parent->AddChild(marker);
                } else if (card->IsOptional()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    marker.Reset(manager->CreateComponent("UI_OPTIONAL_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    marker->GetStates()[0].Position = regions[i].GetWorldMapOffset();
                    parent->AddChild(marker);
                } else if (card->IsVignette()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    marker.Reset(manager->CreateComponent("UI_VIGNETTE_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    marker->GetStates()[0].Position = regions[i].GetWorldMapOffset();
                    parent->AddChild(marker);
                }
            }
        }
    }
    std::map<long, std::pair<long, long> > regionQuests;
    std::list<CIntelligentPointer<CThing> > cards = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetActiveQuestCards();
    std::list<CIntelligentPointer<CThing> >::iterator it = cards.begin();
    if (!cards.empty())
    for (; it != cards.end(); ++it) {
        CTCQuestCard* card;
        (*it)->GetTC(&card);
        long region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(card->GetRegionName());
        if (region) {
            std::map<long, std::pair<long, long> >::iterator found = regionQuests.find(region);
            if (found == regionQuests.end())
                regionQuests[region] = std::pair<long, long>(1, 0);
            else
                ++found->second.first;
        }
    }
    std::list<CIntelligentPointer<CThing> >::iterator it2 = cards.begin();
    if (!cards.empty())
    for (; it2 != cards.end(); ++it2) {
        CTCQuestCard* card;
        (*it2)->GetTC(&card);
        if (PeekWorld().PeekWorldMap().GetRegionNumberFromName(card->GetRegionName())) {
            if (card->IsCore())
                marker.Reset(manager->CreateComponent("UI_CORE_MARKER_MAIN", false));
            else if (card->GetPDef()->IsVignette)
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                marker.Reset(manager->CreateComponent("UI_VIGNETTE_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            else if (card->IsOptional())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                marker.Reset(manager->CreateComponent("UI_OPTIONAL_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            else
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                marker.Reset(manager->CreateComponent("UI_CORE_MARKER_MAIN", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            std::map<long, std::pair<long, long> >::iterator found = regionQuests.find(PeekWorld().PeekWorldMap().GetRegionNumberFromName(card->GetRegionName()));
            marker->GetStates()[0].Position = PeekWorld().PeekWorldMap().GetRegion(PeekWorld().PeekWorldMap().GetRegionNumberFromName(card->GetRegionName())).GetWorldMapOffset();
            if (found->second.first == 1 && found->second.second == 0) {
                parent->AddChild(marker);
            } else {
                switch (++found->second.second) {
                case 0: marker->GetStates()[0].Position.X -= 15.0f; break;
                case 1: marker->GetStates()[0].Position.X += 15.0f; break;
                case 2: marker->GetStates()[0].Position.Y -= 15.0f; break;
                case 3: marker->GetStates()[0].Position.Y += 15.0f; break;
                }
                parent->AddChild(marker);
            }
        }
    }
    for (unsigned long j = 0; j < regions.size(); ++j) {
        if (regions[j].IsOnWorldMap()) {
            CCountedPointer<NUISystem::CComponent> nameMarker(manager->CreateComponent("UI_REGION_NAME_MARKER", false));
            NUISystem::CSprite* nameSprite = GFDebugPDynamicCast(nameMarker.Get(), (NUISystem::CSprite*)0);
            nameSprite->SetGraphicIndex(regions[j].GetWorldMapNameGraphic());
            nameSprite->GetStates()[0].Position = regions[j].GetWorldMapOffset() - regions[j].GetNameGraphicOffset();
            parent->AddChild(nameMarker);
            const CWorldMap& worldMap = PeekWorld().PeekWorldMap();
            if (GetRegionTeleporter(regions[j]) && regions[j].IsOnWorldMap()) {
                marker.Reset(manager->CreateComponent("UI_TELEPORT_MARKER_MAIN", false));
                C2DVector position = regions[j].GetWorldMapOffset();
                marker->GetStates()[0].Position = position;
                parent->AddChild(marker);
            }
        }
    }
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscDef;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().CDefinitionManager::GetDef(index, &miscDef);
    for (std::list<std::pair<const CRegion*, const CRegion*> >::iterator path = RegionsCorrespondances.begin(); path != RegionsCorrespondances.end(); ++path) {
        long from = GetWorldMap().GetRegionNumberFromName(path->first->GetName());
        long to = GetWorldMap().GetRegionNumberFromName(path->second->GetName());
        std::map<unsigned long, unsigned long>::const_iterator graphic = miscDef->MapPaths.find(std::min(from, to) * 1000 + std::max(from, to));
        if (graphic != miscDef->MapPaths.end()) {
            CCountedPointer<NUISystem::CComponent> pathMarker(manager->CreateComponent("UI_REGION_PATH_MARKER", false));
            NUISystem::CSprite* pathSprite = GFDebugPDynamicCast(pathMarker.Get(), (NUISystem::CSprite*)0);
            pathSprite->SetGraphicIndex(graphic->second);
            pathSprite->GetStates()[0].Position = path->first->GetWorldMapOffset() + (path->second->GetWorldMapOffset() - path->first->GetWorldMapOffset()) / 2.0f;
            parent->AddChild(pathMarker);
        }
    }
}
#pragma auto_inline(on)
CComponent* CTCInventoryMap::ConstructPCMapList(bool check_only, bool* has_regions)
{
    PanMode = false;
    std::vector<CRegion> regions;
    MapRegions.clear();
    CCharString marker_name("");
    // FITTED (review): `regions` is still empty here, so VC7.1 folds this test to no code, but the branch halves c2's static
    // frequency of the gather, which retail's inline split needs (push_back called at 0x0060F168, Compare at 0x0060F39E / 0x0060F4CE,
    // the misc-def GetDef at 0x0060F629, the std::set destructor expanded at 0x0060F075); `regions.size() == 0`, `!regions.size()`,
    // `begin() == end()` and `if (true)` give the same calls but one x87 operand order (0x0060F752) differs. No PDB / string evidence.
    if (regions.empty()) {
        if (IsInventoryScreen()) {
            std::set<long> shown_regions;
            GetRegionsToDisplay(shown_regions);
            for (std::set<long>::iterator it = shown_regions.begin(); it != shown_regions.end(); ++it) {
                if (PeekWorld().PeekWorldMap().GetRegion(*it).IsOnWorldMap())
                    regions.push_back(PeekWorld().PeekWorldMap().GetRegion(*it));
                else if (*it == GetWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber()))
                    regions.push_back(PeekWorld().PeekWorldMap().GetRegion(*it));
            }
        } else {
            for (long region_number = 1; region_number < PeekWorld().PeekWorldMap().GetRegionCount(); ++region_number) {
                const CWorldMap& world_map = PeekWorld().PeekWorldMap();
                if (GetRegionTeleporter(PeekWorld().PeekWorldMap().GetRegion(region_number))
                    && world_map.GetLoadedRegion() != region_number
                    && PeekWorld().PeekWorldMap().GetRegion(region_number).IsOnWorldMap())
                    regions.push_back(PeekWorld().PeekWorldMap().GetRegion(region_number));
            }
            std::list<CIntelligentPointer<CThing> > quest_cards(CQuestManager::Get().GetActiveQuestCards());
            for (std::list<CIntelligentPointer<CThing> >::iterator card = quest_cards.begin(); card != quest_cards.end(); ++card) {
                CTCQuestCard* quest_card;
                (*card)->GetTC(CTCQuestCard::StatGetInterfaceType(), &quest_card);
                CCharString teleporter_region_name = quest_card->GetTeleporterRegionName();
                if (quest_card->GetTeleporterRegionName() != "") {
                    if (GetRegionTeleporter(PeekWorld().PeekWorldMap().GetRegion(
                            PeekWorld().PeekWorldMap().GetRegionNumberFromName(quest_card->GetTeleporterRegionName()))) != 0) {
                        const CRegion& region = PeekWorld().PeekWorldMap().GetRegion(
                            PeekWorld().PeekWorldMap().GetRegionNumberFromName(quest_card->GetTeleporterRegionName()));
                        marker_name = quest_card->GetTeleporterRegionName();
                        bool already_listed = false;
                        for (unsigned long j = 0; j < regions.size(); ++j) {
                            if (regions[j].GetRegionDefName() == region.GetRegionDefName()) {
                                already_listed = true;
                                break;
                            }
                        }
                        if (!already_listed
                            && region.GetRegionDefName() != PeekWorldMap().GetRegion(PeekWorldMap().GetLoadedRegion()).GetRegionDefName())
                            regions.push_back(region);
                    }
                }
            }
            if (!IsInventoryScreen()) {
                long recall_region = GetGuildSealRecallRegion();
                if (recall_region > 0) {
                    const CRegion& region = PeekWorld().PeekWorldMap().GetRegion(recall_region);
                    bool already_listed = false;
                    for (unsigned long j = 0; j < regions.size(); ++j) {
                        if (regions[j].GetRegionDefName() == region.GetRegionDefName()) {
                            already_listed = true;
                            break;
                        }
                    }
                    if (!already_listed)
                        regions.push_back(region);
                }
            }
        }
    }
    if (check_only && has_regions) {
        *has_regions = !regions.empty();
        return 0;
    }
    unsigned long num_regions = regions.size();
    if (num_regions == 0)
        return 0;

    CDefPointer<const CUIMiscThingsDef> misc_def;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    CGameDefinitionManager::Get().CDefinitionManager::GetDef(index, &misc_def);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    CManager* manager = CManager::GetInstance();
    CCountedPointer<CComponent> world_map(manager->CreateComponent("PC_WORLD_MAP", false));

    pmap_real = static_cast<CZoomingComponent*>(world_map.Get());
    C2DVector zoom_center = CUIScreenUnitConverter::ConvertVector(misc_def->HeroDollFrameTL_PC);
    zoom_center.Y += misc_def->HeroDollFrameEmulateListOffset * CManager::GetInstance()->GetUIScale().Y;
    zoom_center.X += misc_def->PCRingCenter.X * CManager::GetInstance()->GetUIScale().X;
    zoom_center.Y += misc_def->PCRingCenter.Y * CManager::GetInstance()->GetUIScale().Y;
    C2DVector min_zoom(0.2f, 0.2f);
    C2DVector max_zoom(1.5f, 1.5f);
    pmap_real->SetMaxZoom(max_zoom);
    pmap_real->SetMinZoom(min_zoom);
    pmap_real->SetZoomCenter(zoom_center);

    CList* list;
    if (IsInventoryScreen()) {
        list = static_cast<CList*>(manager->CreateComponent("PC_MAP_LIST", false));
        CComponent* dummy = list->FindChild("PC_LIST_POSITION_DUMMY");
        if (dummy) {
            CComponent* map_frame = list->FindChild("PC_UI_MAP_FRAME");
            if (map_frame)
                dummy->AddPositionChild(map_frame);
        }
    } else {
        list = static_cast<CList*>(manager->CreateComponent("PC_TELEPORT_LIST", false));
        CComponent* dummy = list->FindChild("PC_LIST_POSITION_DUMMY");
        if (dummy) {
            CComponent* map_frame = list->FindChild("PC_UI_MAP_FRAME");
            if (map_frame)
                dummy->AddPositionChild(map_frame);
        }
        CComponent* scroll_description_up = list->FindChild("SCROLL_DESCRIPTION_UP");
        if (scroll_description_up) {
            manager->AddObserver(scroll_description_up);
            scroll_description_up->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        CComponent* scroll_description_down = list->FindChild("SCROLL_DESCRIPTION_DOWN");
        if (scroll_description_down) {
            manager->AddObserver(scroll_description_down);
            scroll_description_down->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        CComponent* back_clickable = list->FindChild("PC_BACK_CLICKABLE");
        if (back_clickable) {
            manager->AddObserver(back_clickable);
            back_clickable->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        CComponent* close_clickable = list->FindChild("PC_CLOSE_CLICKABLE");
        if (close_clickable) {
            manager->AddObserver(close_clickable);
            close_clickable->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        CComponent* scroll_list_up = list->FindChild("SCROLL_LIST_UP");
        if (scroll_list_up) {
            manager->AddObserver(scroll_list_up);
            scroll_list_up->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        CComponent* scroll_list_down = list->FindChild("SCROLL_LIST_DOWN");
        if (scroll_list_down) {
            manager->AddObserver(scroll_list_down);
            scroll_list_down->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
    }
    MapList = list;
    CComponent* frame = MapList->FindChild("PC_UI_MAP_FRAME");
    CComponent* title = MapList->FindChild("PC_TITLE_WORLD_MAP");
    if (title)
        frame->AddPositionChild(title);
    title = MapList->FindChild("PC_TITLE_TELEPORT_REGIONS");
    if (title)
        frame->AddPositionChild(title);
    CCountedPointer<CComponent> movie_viewport(manager->CreateComponent("PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT", false));
    list->AddNonScrollingChild(movie_viewport);
    CCountedPointer<CComponent> description_viewport(manager->CreateComponent("PC_DESCRIPTION_VIEWPORT", false));
    list->AddNonScrollingChild(description_viewport);
    frame->AddPositionChild(movie_viewport.Get());
    frame->AddPositionChild(description_viewport.Get());
    list->InitialiseOffsets(num_regions);

    std::set<long> display_regions;
    std::vector<CRegion> marker_regions;
    GetRegionsToDisplay(display_regions);
    if (!IsInventoryScreen()) {
        for (unsigned long j = 0; j < num_regions; ++j)
            display_regions.insert(PeekWorld().PeekWorldMap().GetRegionNumberFromName(regions[j].GetName()));
    }
    for (std::set<long>::iterator it = display_regions.begin(); it != display_regions.end(); ++it) {
        if (PeekWorld().PeekWorldMap().GetRegion(*it).IsOnWorldMap())
            marker_regions.push_back(PeekWorld().PeekWorldMap().GetRegion(*it));
    }
    CreateMapMarkers(world_map.Get(), marker_regions);

    unsigned long i;
    long recall = -1;
    if (!IsInventoryScreen()) {
        long guild = -1;
        for (unsigned long j = 0; j < num_regions; ++j) {
            const CRegion& region = regions[j];
            if (PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName()) == GetGuildSealRecallRegion())
                recall = j;
            if (region.GetName() == CCharString("HeroGuildComplexInside"))
                guild = j;
        }
        CRegion temp;
        long next = 0;
        if (recall != -1) {
            temp = regions[recall];
            regions[recall] = regions[0];
            regions[0] = temp;
            next = 1;
        }
        if (guild != -1 && !(recall == 0 && guild == 1) && !(recall == 1 && guild == 0)) {
            temp = regions[guild];
            regions[guild] = regions[next];
            regions[next] = temp;
        }
        recall = -1;
    }

    for (i = 0; i < num_regions; ++i) {
        CRegion region = regions[i];
        CWideString text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(region.GetDisplayName());
        bool recall_entry = false;
        if (!IsInventoryScreen()) {
            long region_number = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
            if (region_number == GetGuildSealRecallRegion()) {
                text += L" " + CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_RECALL");
                recall_entry = true;
                recall = region_number;
            }
        }
        CCountedPointer<CComponent> entry(manager->CreateMenuEntryComponent(text, 0.0f, 1.0f, "PC_MENU_ENTRY_BRANCH_TEMPLATE",
                                                                            0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
        if (!IsInventoryScreen()) {
            CCountedPointer<CAction> close_action(new CAction);
            close_action->ActionType = UI_ACTION_TYPE_CLOSE_TELEPORT_MENU;
            entry->AddActionOnBack(close_action);
        } else {
            CCountedPointer<CAction> close_action(new CAction);
            close_action->ActionType = UI_ACTION_TYPE_CLOSE_ACTIVE_MENU;
            entry->AddActionOnBack(close_action);
        }
        list->AddScrollingChildAndSetOffsets(entry);
        CCountedPointer<CComponent> subtitle(manager->CreateComponent("PC_SUBTITLE_INDEPENDANT", false));
        CText* subtitle_text = static_cast<CText*>(subtitle.Get());
        subtitle_text->SetValue(text, true, true);
        entry->AddChild(subtitle);
        frame->AddPositionChild(subtitle_text);

        long region_number = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
        long hero_region = GetWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber());
        if (IsInventoryScreen()) {
            if (region_number == hero_region)
                list->SetDefaultChild((long)i);
        } else if (region_number == recall && recall != -1) {
            list->SetDefaultChild((long)i);
        } else if (recall == -1 && region.GetName() == CCharString("HeroGuildComplexInside")) {
            list->SetDefaultChild((long)i);
        } else if (marker_name != "" && region.GetName() == marker_name) {
            list->SetDefaultChild((long)i);
        }

        CCountedPointer<CComponent> description(manager->CreateComponent("PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT", false));
        ConstructRegionDescription(description.Get(), region, true);
        entry->AddChild(description);
        if (description.Get())
            frame->AddPositionChild(description.Get());
        if (description_viewport.Get())
            static_cast<CViewport*>(description_viewport.Get())->AddFakeChild(description.Get());

        if (IsInventoryScreen()) {
            CCountedPointer<CComponent> sub_list(manager->CreateComponent("PC_SUB_LIST", false));
            CCountedPointer<CList> sub_list_as_list;
            sub_list_as_list.SetStaticCast(sub_list);
            entry->AddChild(sub_list);
            CCountedPointer<CComponent> region_title(manager->CreateComponent("PC_TITLE_REGION_MAP", false));
            sub_list_as_list->AddNonScrollingChild(region_title);
            if (region_title.Get())
                frame->AddPositionChild(region_title.Get());
            CWideString zoom_text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_ZOOMED_REGION");
            CCountedPointer<CComponent> zoom_entry(manager->CreateMenuEntryComponent(zoom_text, 0.0f, 1.0f, "PC_MENU_ENTRY_TEMPLATE",
                                                                                     0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
            CCountedPointer<CComponent> mini_map(manager->CreateComponent("PC_MAP_MENU_MINI_MAP_TEMPLATE", false));
            frame->AddPositionChild(mini_map.Get());
            CViewport* viewport = static_cast<CViewport*>(movie_viewport.Get());
            CCountedPointer<CComponent> mini_map_sprite(manager->CreateComponent("PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE", false));
            frame->AddPositionChild(mini_map.Get());
            if (mini_map_sprite->GetType() == UI_TYPE_SPRITE)
                static_cast<CSprite*>(mini_map_sprite.Get())->SetGraphicIndex(GetMiniMapGraphic(region));
            mini_map->AddChild(mini_map_sprite);
            viewport->AddFakeChild(mini_map.Get());
            zoom_entry->AddChild(mini_map);
            sub_list_as_list->AddScrollingChild(zoom_entry);
            CreateMiniMapMarkers(mini_map.Get(), region);
        } else {
            CCountedPointer<CComponent> sub_list(manager->CreateComponent("PC_SUB_LIST", false));
            CCountedPointer<CList> sub_list_as_list;
            sub_list_as_list.SetStaticCast(sub_list);
            CCountedPointer<CComponent> teleport_title(manager->CreateComponent("PC_TITLE_TELEPORT", false));
            sub_list_as_list->AddNonScrollingChild(teleport_title);
            if (teleport_title.Get())
                frame->AddPositionChild(teleport_title.Get());
            entry->AddChild(sub_list);
            CWideString teleport_text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_TELEPORT");
            CCountedPointer<CComponent> teleport_entry(manager->CreateMenuEntryComponent(teleport_text, 0.0f, 1.0f, "PC_MENU_ENTRY_TEMPLATE",
                                                                                         0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
            sub_list_as_list->AddScrollingChild(teleport_entry);
            CCountedPointer<CAction> teleport_action(new CAction);
            if (recall_entry) {
                teleport_action->ActionType = UI_ACTION_TYPE_GUILD_SEAL_RECALL;
            } else {
                CThing* teleporter = GetRegionTeleporter(region);
                if (teleporter) {
                    teleport_action->ActionType = UI_ACTION_TYPE_TELEPORT;
                    const CWorldMap& teleporter_world_map = PeekWorldMap();
                    teleport_action->ThingActionParams.push_back(teleporter_world_map.GetRegionNumberMapIsIn(teleporter->GetCurrentMapNumber()));
                }
            }
            teleport_entry->AddAction(teleport_action);
            CCountedPointer<CComponent> mini_map(manager->CreateComponent("PC_MAP_MENU_MINI_MAP_TEMPLATE", false));
            frame->AddPositionChild(mini_map.Get());
            CViewport* viewport = static_cast<CViewport*>(movie_viewport.Get());
            CCountedPointer<CComponent> mini_map_sprite(manager->CreateComponent("PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE", false));
            if (mini_map_sprite->GetType() == UI_TYPE_SPRITE)
                static_cast<CSprite*>(mini_map_sprite.Get())->SetGraphicIndex(GetMiniMapGraphic(region));
            mini_map->AddChild(mini_map_sprite);
            viewport->AddFakeChild(mini_map.Get());
            teleport_entry->AddChild(mini_map);
            CreateMiniMapMarkers(mini_map.Get(), region);
        }

        CUIState state;
        std::pair<const long, CRegion> map_region(i, region);
        MapRegions.insert(map_region);
        C2DVector origin = CUIScreenUnitConverter::ConvertVector(misc_def->HeroDollFrameTL_PC);
        origin.Y += misc_def->HeroDollFrameEmulateListOffset * CManager::GetInstance()->GetUIScale().Y;
        state.Position = misc_def->PCRingCenter - region.GetWorldMapOffset();
        state.Position.X *= CManager::GetInstance()->GetUIScale().X;
        state.Position.Y *= CManager::GetInstance()->GetUIScale().Y;
        state.StateChangeType = (EStateChangeType)3;
        state.StateChangeFlag = 0x67;
        // FITTED: origin first (retail 0x00611334 `fld origin.X` ; 0x00611342 `fadd Position.X`); operator+= loads Position first.
        state.Position.X = origin.X + state.Position.X;
        state.Position.Y = origin.Y + state.Position.Y;
        state.UpdateTime = 0.5f;
        std::pair<const unsigned long, CUIState> map_state(i + 8, state);
        world_map->GetStates().insert(world_map->GetStates().begin(), map_state);
    }

    list->AddNonScrollingChild(world_map);
    return list;
}
