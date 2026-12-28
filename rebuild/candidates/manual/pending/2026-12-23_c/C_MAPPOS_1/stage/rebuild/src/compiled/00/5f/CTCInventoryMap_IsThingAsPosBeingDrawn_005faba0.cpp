// CTCInventoryMap::IsThingAsPosBeingDrawn(const C3DVector& pos) const -- false when one of the four flags of the split mini maps leaves the position out
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FABA0, 118 bytes, thiscall, `ret 4`.
// Leaf: ?IsThingAsPosBeingDrawn@CTCInventoryMap@@IBE_NABVC3DVector@@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (protected; the only member of CTCInventoryMap with this signature).
// Shape: four `if (flag && compare) return false;`; the limits are Z 51 (0x01253D40) and Y 4740 (0x01257088).
// Unit: this file holds the text of four functions of tc_inventory_map.cpp (lines of FableWin.pdb): 0x005FABA0 (4436 to 4455), 0x005FBAA0 (2685 to 2735),
//   0x005FE840 (3257 to 3428) and 0x00603000 (2739 to 3253). The other three rows include it. 0x005FE840 and 0x00603000 equal Fable.exe only when the body of
//   0x005FBAA0 stands before them: VC7.1 then knows that the C2DVector it gets by reference does not escape, and keeps each marker's position in esi and edi across
//   AddChild (0x005FEC62 to 0x005FEC8E, 0x00603AE8 to 0x00603B51). With it only declared they have 2395 and 9665 bytes for 2379 and 9571.
//   0x00603000 also expands the body of 0x005FABA0; with that only declared it has 9474 bytes.
// Inline-budget: `#pragma inline_depth(0)` round five single statements -- the calls of CCountedPointer<CComponent>::Reset 0x00429C6F at 0x005FEBA1 and 0x005FEF10
//   (0x005FE840) and at 0x0060328E, 0x006034D7 and 0x00603838 (0x00603000); all other statements with Reset expand it, as Fable.exe does. /d2inlS1 to S8, S12 and
//   /d2inlT20 to T70 act on the whole function and give neither row.
//   FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS -- 0x0042AAB3 calls 0x00429950 itself, at 0x0042AAD4; 0x0042B467 has no call of operator<.
//   FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26 -- CUIState's copy constructor 0x00429E29 has no call. The own functions are equal without these two.
//   noinline: _M_find<CCharString> 0x0042B467 (0x0042BEF2 calls it at 0x0042BEF6), __uninitialized_copy 0x00613DD0 and __uninitialized_fill_n 0x00613E30 (0x006182F0 calls
//   them at 0x00618357, 0x006183C8 and 0x006183AC) and __find (FABLE_RETAIL_STLP_FIND_NOINLINE_BODY, in 0x00603000).
// Copies: stlport/fable_ui_size_copies.h gives the shared UI templates their size-built form; it must stand before engine/NUISystem_CSprite.h. Without it the copies are
//   speed-built, and 0x00603000 differs at +0xC23.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // 0x00428B10 is a strong function at its home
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
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NAMED_RESULT_SUB
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_INLINE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR_INLINE
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE_MINIMAPGRAPHIC
#define FABLE_RETAIL_CTCINVENTORYMAP_QUESTMARKERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_ZOOM
#define FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER
#define FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND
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
#define FABLE_RETAIL_CUISTATE_IMPLICIT_COPY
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
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CDEFSTRING_INLINE_EQ
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_CMINIMAPDISPLAY_GETNONAUTOMARKERS
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISDEMONDOOR
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CTHINGFILTER_ENEMYCREATURE_CTOR
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_STLP_MEM_FUN
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CTCBUYABLEHOUSE_ISFORSALE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOP_AVAILABLE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_C2DCOORDI_COPY
#define FABLE_RETAIL_CMAP_WORLDACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_STLP_LIST_BASE_CONVERT_ALLOCATOR
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_STATCLASSTYPENAME
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP
#define FABLE_RETAIL_CTHINGFILTER_HASTCOFLEAFTYPE_BODY
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTCDREGIONEXIT_MINIMAPLABEL
#define FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#include "fable_compiler.h"
#include "engine/CThingFilter_HasTCOfLeafType.h"
#include "engine/CTCDRegionExit.h"
#include "engine/CTCActionUseScriptedHook.h"
#include <string.h>
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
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
#include "stlport/fable_ui_size_copies.h"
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
#include "engine/CThingAICreature.h"
#include "engine/CThingMarker.h"
#include "engine/CThingBuilding.h"
#include "engine/CDefString.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CMiniMapDisplay.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CThingFilter_HasInformation.h"
#include "engine/CThingFilter_EnemyCreature.h"
#include "engine/CTCFollowed.h"
#include "engine/CTCTeleporter.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CTCWife.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/C3DVector.h"
#include "engine/CMap.h"
#include "engine/CGraphicDataBank.h"
#include "engine/ThingAlive.h"
using namespace NUISystem;
// 0x005FABA0
bool CTCInventoryMap::IsThingAsPosBeingDrawn(const C3DVector& pos) const
{
    if (MiniMapIsPrisonCourtyard1 && pos.Z > 51.0f)
        return false;
    if (MiniMapIsPrisonCourtyard2 && pos.Z <= 51.0f)
        return false;
    if (MiniMapIsHeadsmansHillNorth && pos.Y <= 4740.0f)
        return false;
    if (MiniMapIsHeadsmansHillSouth && pos.Y > 4740.0f)
        return false;
    return true;
}
// 0x005FBAA0; the notes stand in the row's own file, as those of the two below.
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
// 0x005FE840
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

#pragma inline_depth(0)
                psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
#pragma inline_depth()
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

#pragma inline_depth(0)
                    psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
#pragma inline_depth()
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
// 0x00603000
void CTCInventoryMap::CreateMiniMapMarkers(NUISystem::CComponent* pmini_map, CRegion& region)
{
    NUISystem::CManager* pmanager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> psprite;
    NUISystem::CSprite* psprite_real;
    const CPlayerGuiDef& player_gui_def = CPlayerGui::PeekGuiDef();
    MiniMapIsPrisonCourtyard1 = false;
    MiniMapIsPrisonCourtyard2 = false;
    MiniMapIsHeadsmansHillNorth = false;
    MiniMapIsHeadsmansHillSouth = false;
    std::map<CCharString, long>::const_iterator graphic = player_gui_def.MiniMapGraphics.find(region.GetMiniMapGraphic());
    if (graphic != player_gui_def.MiniMapGraphics.end()) {
        std::map<CCharString, long>::const_iterator prison_it = player_gui_def.MiniMapGraphics.find("MINIMAP_PRISONCOURTYARD1");
        std::map<CCharString, long>::const_iterator prison_it_2 = player_gui_def.MiniMapGraphics.find("MINIMAP_PRISONCOURTYARD2");
        std::map<CCharString, long>::const_iterator hill_it = player_gui_def.MiniMapGraphics.find("MINIMAP_EXECUTIONTREE");
        if (GetMiniMapGraphic(region) == (unsigned long)prison_it->second)
            MiniMapIsPrisonCourtyard1 = true;
        else if (GetMiniMapGraphic(region) == (unsigned long)prison_it_2->second) {
            MiniMapIsPrisonCourtyard1 = false;
            MiniMapIsPrisonCourtyard2 = true;
        } else if (GetMiniMapGraphic(region) == (unsigned long)hill_it->second)
            MiniMapIsHeadsmansHillNorth = true;
    }
    CThingPlayerCreature* phero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (phero && !phero->IsDead()) {
        if (MiniMapIsHeadsmansHillNorth && phero->GetPos().Y <= 4740.0f) {
            MiniMapIsHeadsmansHillNorth = false;
            MiniMapIsHeadsmansHillSouth = true;
        } else if (MiniMapIsHeadsmansHillSouth && phero->GetPos().Y > 4740.0f) {
            MiniMapIsHeadsmansHillNorth = true;
            MiniMapIsHeadsmansHillSouth = false;
        }
    }
    if (PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName()) != PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())) {
        // Not the hero's region: re-create the markers kept from the last visit.
        for (unsigned long count = 0; count < MiniMapMarkers.size(); ++count) {
            if (MiniMapMarkers[count].Region == PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName())) {
                const CUIMiniMapMarker& mini_map_marker = MiniMapMarkers[count];
#pragma inline_depth(0)
                psprite.Reset(pmanager->CreateComponent(mini_map_marker.UIDefName, false));
#pragma inline_depth()
                psprite->GetStates()[0].Position = MiniMapMarkers[count].Position;
                psprite_real = GFDebugPDynamicCast(psprite.Get(), (NUISystem::CSprite*)0);
                if (MiniMapMarkers[count].GraphicIndex)
                    psprite_real->SetGraphicIndex(MiniMapMarkers[count].GraphicIndex);
                psprite_real->SetAngle(MiniMapMarkers[count].Angle);
                pmini_map->AddChild(psprite);
            }
        }
        return;
    }
    std::vector<long> region_maps = region.GetMaps();
    if (region_maps.empty())
        return;
    for (unsigned long count = 0; count < region_maps.size(); ++count)
        if (!PeekWorld().PeekWorldMap().IsMapLoaded(region_maps[count]))
            return;
    for (std::vector<CUIMiniMapMarker>::iterator map_it = MiniMapMarkers.begin(); map_it != MiniMapMarkers.end(); ) {
        if (map_it->Region == PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName()))
            MiniMapMarkers.erase(map_it);
        else
            ++map_it;
    }
    if (phero && !phero->IsDead()) {
#pragma inline_depth(0)
        psprite.Reset(pmanager->CreateComponent("UI_HERO_MARKER", false));
#pragma inline_depth()
        psprite_real = GFDebugPDynamicCast(psprite.Get(), (NUISystem::CSprite*)0);
        C2DVector relative_pos;
        GetRelativePosOnMiniMap(region, phero->GetPos(), relative_pos);
        psprite->GetStates()[0].Position = relative_pos;
        // FITTED: AddChild in both arms (one cross-jumped AddChild in the bytes, 0x00603552; see the row's own file).
        if (phero->GetPhysicsTC()) {
            psprite_real->SetAngle(1.0f - phero->GetPhysicsTC()->GetFacingAngleXY());
            pmini_map->AddChild(psprite);
        } else
            pmini_map->AddChild(psprite);
    }
    // Creatures with information that are not the hero's body guards.
    for (unsigned long i = 0; i < region_maps.size(); ++i) {
        std::list<CThingAICreature*> creature_list;
        CThingFilter_HasInformation hasInformation;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(hasInformation, CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), creature_list);
        for (std::list<CThingAICreature*>::iterator it = creature_list.begin(); it != creature_list.end(); ++it) {
            CThingAICreature* pcreature = *it;
            std::vector<CThing*> followers;
            CTCFollowed* ptc_followed;
            if (GetParentThing().GetTC(&ptc_followed))
                ptc_followed->GetFollowers(followers);
            if (std::find(followers.begin(), followers.end(), pcreature) == followers.end()
                || !(pcreature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD")
                    || pcreature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_WEAK")
                    || pcreature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD")
                    || pcreature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD_WEAK"))) {
#pragma inline_depth(0)
                psprite.Reset(pmanager->CreateComponent("UI_INTERESTING_MARKER", false));
#pragma inline_depth()
                if (IsThingAsPosBeingDrawn(pcreature->GetPos())) {
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, pcreature->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                }
            }
        }
    }
    // Teleporters.
    for (unsigned long i = 0; i < region_maps.size(); ++i) {
        std::list<const CThingMarker*> marker_list;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingMarker>(GFFilter_Bind2(CThingFilter_HasTC(TCI_TELEPORTER), CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), marker_list);
        for (std::list<const CThingMarker*>::const_iterator it = marker_list.begin(); it != marker_list.end(); ++it) {
            if (IsThingAsPosBeingDrawn((*it)->GetPos())) {
                const CTCTeleporter* ptc_teleporter;
                (*it)->PeekTC(&ptc_teleporter);
                psprite.Reset(pmanager->CreateComponent("UI_TELEPORT_MARKER", false));
                C2DVector relative_pos;
                GetRelativePosOnMiniMap(region, (*it)->GetPos(), relative_pos);
                psprite->GetStates()[0].Position = relative_pos;
                pmini_map->AddChild(psprite);
                if (!ptc_teleporter->IsActive())
                    psprite->MakeUnavailable();
                CUIMiniMapMarker marker;
                marker.Position = relative_pos;
                marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                marker.UIDefName = CCharString("UI_TELEPORT_MARKER");
                marker.DefNameLength = marker.UIDefName.GetLength();
                marker.GraphicIndex = 0;
                MiniMapMarkers.push_back(marker);
            }
        }
    }
    // Houses owned by the hero or for sale.
    for (unsigned long i = 0; i < region_maps.size(); ++i) {
        std::list<const CThingBuilding*> building_list;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingBuilding>(GFFilter_Bind2(CThingFilter_HasTC(TCI_BUYABLE_HOUSE), CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), building_list);
        for (std::list<const CThingBuilding*>::const_iterator it = building_list.begin(); it != building_list.end(); ++it) {
            if (IsThingAsPosBeingDrawn((*it)->GetPos())) {
                const CTCBuyableHouse* pbuyable_house;
                (*it)->PeekTC(&pbuyable_house);
                CUIMiniMapMarker marker;
                if (pbuyable_house->GetOwnedByPlayer()) {
                    psprite.Reset(pmanager->CreateComponent("UI_HOUSE_OWNED_MARKER", false));
                    marker.UIDefName = CCharString("UI_HOUSE_OWNED_MARKER");
                } else if (pbuyable_house->IsForSale()) {
                    psprite.Reset(pmanager->CreateComponent("UI_HOUSE_FOR_SALE_MARKER", false));
                    marker.UIDefName = CCharString("UI_HOUSE_FOR_SALE_MARKER");
                }
                if (pbuyable_house->GetOwnedByPlayer() || pbuyable_house->IsForSale()) {
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, (*it)->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    marker.Position = relative_pos;
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    marker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
    // Wives and creatures attracted to the hero.
    for (unsigned long i = 0; i < region_maps.size(); ++i) {
        std::vector<CThingAICreature*> wives;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(CThingFilter_HasTC(TCI_WIFE), CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), wives);
        for (unsigned long count = 0; count < wives.size(); ++count) {
            if (IsThingAsPosBeingDrawn(wives[count]->GetPos())) {
                CTCWife* ptc_wife;
                wives[count]->GetTC(&ptc_wife);
                CUIMiniMapMarker marker;
                if (ptc_wife->IsMarriedToThePlayer()) {
                    psprite.Reset(pmanager->CreateComponent("UI_WIFE_MARKER", false));
                    marker.UIDefName = CCharString("UI_WIFE_MARKER");
                } else if (ptc_wife->IsAttractedToHero()) {
                    psprite.Reset(pmanager->CreateComponent("UI_ATTRACTED_MARKER", false));
                    marker.UIDefName = CCharString("UI_ATTRACTED_MARKER");
                }
                if (ptc_wife->IsMarriedToThePlayer() || ptc_wife->IsAttractedToHero()) {
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, wives[count]->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    marker.Position = relative_pos;
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    marker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
    // Enemies of the hero (not the guild sparrows).
    if (phero && !phero->IsDead()) {
        for (unsigned long i = 0; i < region_maps.size(); ++i) {
            std::vector<CThingAICreature*> enemies;
            PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(CThingFilter_EnemyCreature(*phero), CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), enemies);
            for (unsigned long count = 0; count < enemies.size(); ++count) {
                if (IsThingAsPosBeingDrawn(enemies[count]->GetPos()) && !(enemies[count]->GetDefName() == "CREATURE_BIRD_GUILD_SPARROW")) {
                    psprite.Reset(pmanager->CreateComponent("UI_ENEMY_MARKER", false));
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, enemies[count]->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    CUIMiniMapMarker marker;
                    marker.Position = relative_pos;
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    marker.UIDefName = CCharString("UI_ENEMY_MARKER");
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    marker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
    // Demon doors.
    std::list<const CThingCreatureBase*> demon_door_list;
    PeekWorld().PeekThingSearchTools().GetAllThings<CThingCreatureBase>(std::mem_fun_ref(&CThingCreatureBase::IsDemonDoor), demon_door_list);
    for (std::list<const CThingCreatureBase*>::const_iterator it = demon_door_list.begin(); it != demon_door_list.end(); ++it) {
        const CThingCreatureBase* pdemon_door = *it;
        if (IsThingAsPosBeingDrawn(pdemon_door->GetPos())) {
            psprite.Reset(pmanager->CreateComponent("UI_DEMON_DOOR_MARKER", false));
            C2DVector relative_pos;
            GetRelativePosOnMiniMap(region, pdemon_door->GetPos(), relative_pos);
            psprite->GetStates()[0].Position = relative_pos;
            pmini_map->AddChild(psprite);
            CUIMiniMapMarker marker;
            marker.Position = relative_pos;
            marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
            marker.UIDefName = CCharString("UI_DEMON_DOOR_MARKER");
            marker.DefNameLength = marker.UIDefName.GetLength();
            marker.GraphicIndex = 0;
            MiniMapMarkers.push_back(marker);
        }
    }
    ConstructRegionExitMarkers(pmini_map, region);
    // Traders whose shop keeper is in.
    for (unsigned long i = 0; i < region_maps.size(); ++i) {
        std::list<const CThingCreatureBase*> trader_list;
        PeekWorld().PeekThingSearchTools().GetAllThings<CThingCreatureBase>(GFFilter_Bind2(CThingFilter_HasTC(TCI_SHOP_KEEPER), CThingFilter_InMap(PeekWorld().PeekWorldMap(), region_maps[i])), trader_list);
        for (std::list<const CThingCreatureBase*>::const_iterator it = trader_list.begin(); it != trader_list.end(); ++it) {
            const CThingCreatureBase* ptrader = *it;
            if (IsThingAsPosBeingDrawn(ptrader->GetPos()) && IS_THING_ALIVE(ptrader) && ptrader->HasTC(TCI_SHOP)) {
                const CTCShopKeeper* ptc_shopkeeper;
                if (ptrader->PeekTC(&ptc_shopkeeper) && ptc_shopkeeper->GetShopTC() && ptc_shopkeeper->GetShopTC()->IsShopKeeperAvailable()) {
                    psprite.Reset(pmanager->CreateComponent("UI_TRADER_MARKER", false));
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, ptrader->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    CUIMiniMapMarker marker;
                    marker.Position = relative_pos;
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    marker.UIDefName = CCharString("UI_TRADER_MARKER");
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    marker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
    // Markers placed on the mini map by scripts.
    std::list<const CMiniMapDisplay::CMarkerInfo*> hud_markers;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetMiniMap().GetNonAutoMarkers(hud_markers);
    for (std::list<const CMiniMapDisplay::CMarkerInfo*>::iterator it = hud_markers.begin(); it != hud_markers.end(); ++it) {
        const CMiniMapDisplay::CMarkerInfo* pmarker = *it;
        C3DVector pos;
        if (pmarker->GetPThing())
            pos = pmarker->GetPThing()->GetPos();
        if (!IsThingAsPosBeingDrawn(pos))
            continue;
        psprite.Reset(pmanager->CreateComponent("UI_MINI_MAP_MARKER", false));
        C2DVector relative_pos;
        GetRelativePosOnMiniMap(region, pos, relative_pos);
        psprite->GetStates()[0].Position = relative_pos;
        GFDebugPDynamicCast(psprite.Get(), (NUISystem::CSprite*)0)->SetGraphicIndex(pmarker->GetGraphicIndex());
        pmini_map->AddChild(psprite);
    }
    // The hero's henchmen.
    std::vector<CThing*> followers;
    CTCFollowed* ptc_followed;
    if (GetParentThing().GetTC(&ptc_followed))
        ptc_followed->GetFollowers(followers);
    for (unsigned long i = 0; i < followers.size(); ++i) {
        CThing* phenchman = followers[i];
        if (IsThingAsPosBeingDrawn(phenchman->GetPos()))
            if (phenchman->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD")
                || phenchman->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_WEAK")
                || phenchman->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD")
                || phenchman->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD_WEAK")) {
            psprite.Reset(pmanager->CreateComponent("UI_HENCHMAN_MARKER", false));
            C2DVector relative_pos;
            GetRelativePosOnMiniMap(region, phenchman->GetPos(), relative_pos);
            psprite->GetStates()[0].Position = relative_pos;
            pmini_map->AddChild(psprite);
            CUIMiniMapMarker marker;
            marker.Position = relative_pos;
            marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
            marker.UIDefName = CCharString("UI_HENCHMAN_MARKER");
            marker.DefNameLength = marker.UIDefName.GetLength();
            marker.GraphicIndex = 0;
            MiniMapMarkers.push_back(marker);
        }
    }
}
#undef for
