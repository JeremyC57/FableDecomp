// CTCInventoryMap::ConstructRegionExitMarkers(NUISystem::CComponent* pmini_map, CRegion& region) -- add a mini-map marker for every drawn active region exit and scripted entrance hook (core / optional quest-route marker for exits on an active quest card's route) and record each in MiniMapMarkers
// Grade: RELOCATION_MATCH (2379 bytes)
// Leaf: ?ConstructRegionExitMarkers@CTCInventoryMap@@AAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FE840, 2379 bytes, thiscall `ret 8`.
// Shape: FableWin.pdb (module tc_inventory_map.obj, S_GPROC32 ConstructRegionExitMarkers): function-scope locals world, world_map,
//   current_region, psprite, pmanager, psprite_real, the two route sets, active_quest_cards, exit_list, objects_list; each loop's
//   S_BLOCK32 chain (pquest_card / ptc_quest_card + quest_region_id / next_region; pthing / ptcd_region_exit / connected_region_id +
//   marker + relative_pos; pthing / ptc_scripted_hook / pentrance / connected_region_id + marker + relative_pos); the TU's
//   `#define for if (0) {} else for` (FableWin's `je; jmp` before each loop; without it the set find split changes, 2696 v 2379);
//   FableWin's three SUCCESS asserts ("Failed success assert on" PeekTC / PeekTCDriver / PeekTC) in their release form, the plain call.
// Same-TU bodies: IsThingAsPosBeingDrawn 0x005FABA0 and GetRelativePosOnMiniMap 0x005FBAA0 are compiled before this row in retail's
//   TU; their landed texts (as rebuild/src/compiled/00/60/CTCInventoryMap_CreateMiniMapMarkers_00603000.cpp carries them) let VC7.1
//   see that the C2DVector out-parameter does not escape, so each marker position stays in esi/edi across AddChild
//   (0x005FEC62..0x005FEC8E, 0x005FEFD3..0x005FEFFF). Declaration only: DIFFER(2427v2379), 60 hunks. Strong duplicate definitions
//   of landed rows (R3 2026-11-27, same-class siblings): byte copies of the owners, see NOTES.md.
// Pick-any: scaffolding opt-ins (Fidelity: scaffolding, not retail; EXTRA_RULES 2026-11-20 / 2026-11-21; the leaf is RELOCATION_MATCH
//   without them too): FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RELEASEDATA_SIZE_BODY / _RESET_SIZE_BODY (NF352: owners 0x004291DE /
//   0x00429C6F; same TU precedent 0x00605570), FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28 + _GETSIZE_OUTOFLINE + STLP_TREE_BOUNDS_OUTOFLINE
//   (owners 0x0042D5B1 / 0x0042D4D3 / 0x0042AA96, the set row 0x00533D30 uses), STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (owner 0x004294E2).
//   With them every leaf-reached copy is EQ (pickany_vs_retail 39 EQ; transitive walk 19 EQ). Two NEQ copies remain, neither
//   referenced by the leaf and both bound at HEAD (debt): ~CCountedPointer<NUISystem::CComponent> 0x00429C53 (NF352: not fixable by
//   the size bodies) and vector<CUIMiniMapMarker>::_M_insert_overflow 0x006182F0 (reached through the EQ push_back copy 0x00618CA0).
// Header opt-ins: FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE (fable_string.h, FableWin 0x0186D390's if / else text of
//   ?GetLength@CCharString@@QBEJXZ: retail's `xor eax,eax` arm at 0x005FEC97 / 0x005FF008; the default ?: spelling reuses the ebx
//   zero, DIFFER(2395v2379)); FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP / FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP
//   (FableWin accessors read in place at 0x005FEBFF / 0x005FEF6E).
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY
#define FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_STLP_LIST_BASE_CONVERT_ALLOCATOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_STATCLASSTYPENAME
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTCOFLEAFTYPE_BODY
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCDREGIONEXIT_MINIMAPLABEL
#define FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DCOORDI_COPY
#define FABLE_RETAIL_CMAP_WORLDACCESSORS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_MINIMAPGRAPHIC
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_HasTCOfLeafType.h"
#include "engine/CTCDRegionExit.h"
#include "engine/CTCActionUseScriptedHook.h"
#include "engine/CTCQuestCard.h"
#include "engine/CQuestManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CMap.h"
#include "engine/CGraphicDataBank.h"
template <> void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::_M_insert_overflow(CTCInventoryMap::CUIMiniMapMarker *, CTCInventoryMap::CUIMiniMapMarker const &, std::__false_type const &, unsigned int, bool);   // 0x006182F0

// Same-TU body (retail 0x005FABA0, landed rebuild/src/compiled/00/5f/CTCInventoryMap_IsPositionInsideClipEdges_005faba0.cpp, text verbatim with the header member names).
extern const float g_mapEdgeZ;                     // 0x01253D40
extern const float g_mapEdgeY;                     // 0x01257088
bool CTCInventoryMap::IsThingAsPosBeingDrawn(const C3DVector& pos) const
{
    if (MiniMapIsPrisonCourtyard1 && pos.Z > g_mapEdgeZ)
        return false;
    if (MiniMapIsPrisonCourtyard2 && pos.Z <= g_mapEdgeZ)
        return false;
    if (MiniMapIsHeadsmansHillNorth && pos.Y <= g_mapEdgeY)
        return false;
    if (MiniMapIsHeadsmansHillSouth && pos.Y > g_mapEdgeY)
        return false;
    return true;
}
// Same-TU body (retail 0x005FBAA0, compiled before this row; landed text rebuild/src/compiled/00/5f/CTCInventoryMap_GetRelativePosOnMiniMap_005fbaa0.cpp
// verbatim): VC7.1 then knows the C2DVector out-parameter does not escape and keeps each marker position in esi/edi across
// AddChild (retail 0x00603AE8..0x00603B51).
void CTCInventoryMap::GetRelativePosOnMiniMap(CRegion& region, const C3DVector& position, C2DVector& relative) const
{
    std::vector<long> maps = region.GetMaps();
    C2DCoordI tl = PeekWorld().PeekWorldMap().PeekMap(maps[0]).GetWorldPosition();
    C2DCoordI br;
    br.X = PeekWorld().PeekWorldMap().PeekMap(maps[0]).GetWorldSizeX() + tl.X;
    br.Y = PeekWorld().PeekWorldMap().PeekMap(maps[0]).GetWorldSizeY() + tl.Y;
    for (unsigned int i = 1; i < maps.size(); ++i) {
        const CMap& map = PeekWorld().PeekWorldMap().PeekMap(maps[i]);
        if (tl.X > map.GetWorldPosition().X)
            tl.X = map.GetWorldPosition().X;
        long top = map.GetWorldPosition().Y;
        if (tl.Y > top)
            tl.Y = top;
        if (br.X < map.GetWorldPosition().X + map.GetWorldSizeX())
            br.X = map.GetWorldPosition().X + map.GetWorldSizeX();
        if (br.Y < map.GetWorldSizeY() + top)
            br.Y = map.GetWorldSizeY() + top;
    }
    relative.X = position.X - tl.X;
    relative.Y = position.Y - tl.Y;
    long width = br.X - tl.X;
    long height = br.Y - tl.Y;
    relative.X /= (float)width;
    relative.Y /= (float)height;
    float scale[2];
    for (int k = 0; k < 2; ++k)
        scale[k] = 1.0f;
    if (width > height)
        scale[1] = (float)height / (float)width;
    else if (width < height)
        scale[0] = (float)width / (float)height;
    relative.X *= scale[0];
    relative.Y *= scale[1];
    float graphicWidth = (float)CMainGameComponent::Get()->PeekEngineGraphics().GetGraphicFrameWidth(GetMiniMapGraphic(region), 0);
    float graphicHeight = (float)CMainGameComponent::Get()->PeekEngineGraphics().GetGraphicFrameHeight(GetMiniMapGraphic(region), 0);
    relative.X = (relative.X * region.GetMiniMapScale() - 0.5f) * graphicWidth;
    relative.Y = ((1.0f - relative.Y) * region.GetMiniMapScale() - 0.5f) * graphicHeight;
    relative.X += region.GetMiniMapOffset().X * region.GetMiniMapScale();
    relative.Y += region.GetMiniMapOffset().Y * region.GetMiniMapScale();
}

#define for if (0) {} else for

void CTCInventoryMap::ConstructRegionExitMarkers(NUISystem::CComponent* pmini_map, CRegion& region)
{
    const CWorld& world = CMainGameComponent::Get()->PeekWorld();
    const CWorldMap& world_map = world.PeekWorldMap();
    const long current_region = world_map.GetRegionNumberFromName(region.GetName());
    CCountedPointer<NUISystem::CComponent> psprite;
    NUISystem::CManager* pmanager = NUISystem::CManager::GetInstance();
    NUISystem::CSprite* psprite_real;

    std::set<long> core_quest_next_regions;
    std::set<long> optional_quest_next_regions;
    const std::list<CIntelligentPointer<CThing> >& active_quest_cards = CQuestManager::Get().GetActiveQuestCards();
    for (std::list<CIntelligentPointer<CThing> >::const_iterator quest_card_it = active_quest_cards.begin(); quest_card_it != active_quest_cards.end(); ++quest_card_it)
    {
        const CThing* pquest_card = quest_card_it->Get();
        if (IS_THING_ALIVE(pquest_card))
        {
            const CTCQuestCard* ptc_quest_card = 0;
            pquest_card->PeekTC(&ptc_quest_card);

            long quest_region_id = world_map.GetRegionNumberFromName(ptc_quest_card->GetRegionName());
            if (quest_region_id > 0)
            {
                long next_region = world_map.GetNextRegionOnRouteTo(current_region, quest_region_id);
                if (next_region > 0)
                {
                    if (ptc_quest_card->IsCore())
                    {
                        core_quest_next_regions.insert(next_region);
                    }
                    else if (ptc_quest_card->IsRouteToAppearOnMinimap())
                    {
                        optional_quest_next_regions.insert(next_region);
                    }
                }
            }
        }
    }

    std::list<const CThing*> exit_list;
    world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(CTCDRegionExit::StatGetInterfaceType()), exit_list);
    for (std::list<const CThing*>::const_iterator it = exit_list.begin(); it != exit_list.end(); ++it)
    {
        const CThing* pthing = *it;
        if (IsThingAsPosBeingDrawn(pthing->GetPos()))
        {
            const CTCDRegionExit* ptcd_region_exit;
            pthing->PeekTCDriver(&ptcd_region_exit);
            if (ptcd_region_exit->IsActive() && !ptcd_region_exit->IsHiddenOnMiniMap())
            {
                CUIMiniMapMarker marker;
                marker.UIDefName = CCharString("UI_EXIT_MARKER");
                marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                long connected_region_id = world_map.GetRegionNumberFromName(ptcd_region_exit->GetNameOfRegionConnectingTo());

                if (pthing->GetScriptName() != "NoQuestRoute")
                {
                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_CORE_MARKER");
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_OPTIONAL_MARKER");
                    }
                }

                psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
                psprite_real = (NUISystem::CSprite*)psprite.Get();
                marker.UIDefName = CCharString("UI_EXIT_MARKER");
                if (pthing->GetPhysicsTC())
                {
                    marker.Angle = 1.0f - pthing->GetPhysicsTC()->GetFacingAngleXY();
                    psprite_real->SetAngle(marker.Angle);
                    if (ptcd_region_exit->IsReversedOnMiniMap())
                    {
                        marker.Angle += 0.5f;
                        psprite_real->SetAngle(marker.Angle);
                    }
                }
                C2DVector relative_pos;
                GetRelativePosOnMiniMap(region, pthing->GetPos(), relative_pos);
                psprite->GetStates()[0].Position = relative_pos;
                pmini_map->AddChild(psprite);
                marker.Position = relative_pos;
                marker.DefNameLength = marker.UIDefName.GetLength();
                MiniMapMarkers.push_back(marker);
            }
        }
    }

    std::list<const CThing*> objects_list;
    world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>(), objects_list);
    for (std::list<const CThing*>::const_iterator it = objects_list.begin(); it != objects_list.end(); ++it)
    {
        const CThing* pthing = *it;
        if (IsThingAsPosBeingDrawn(pthing->GetPos()))
        {
            const CTCActionUseScriptedHook* ptc_scripted_hook;
            pthing->PeekTC(&ptc_scripted_hook);
            if (!ptc_scripted_hook->IsHiddenOnMiniMap())
            {
                CThing* pentrance = ptc_scripted_hook->GetPEntranceConnectedTo();
                if (IS_THING_ALIVE(pentrance))
                {
                    CUIMiniMapMarker marker;
                    marker.UIDefName = CCharString("UI_EXIT_MARKER");
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    long connected_region_id = world_map.GetRegionNumberMapIsIn(world_map.GetMapNumberAt(pentrance->GetPos()));

                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_CORE_MARKER");
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_OPTIONAL_MARKER");
                    }

                    psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
                    psprite_real = (NUISystem::CSprite*)psprite.Get();
                    marker.UIDefName = CCharString("UI_EXIT_MARKER");
                    if (pthing->GetPhysicsTC())
                    {
                        marker.Angle = 1.0f - pthing->GetPhysicsTC()->GetFacingAngleXY();
                        psprite_real->SetAngle(marker.Angle);
                        if (ptc_scripted_hook->IsReversedOnMiniMap())
                        {
                            marker.Angle += 0.5f;
                            psprite_real->SetAngle(marker.Angle);
                        }
                    }
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, pthing->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    marker.Position = relative_pos;
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
}