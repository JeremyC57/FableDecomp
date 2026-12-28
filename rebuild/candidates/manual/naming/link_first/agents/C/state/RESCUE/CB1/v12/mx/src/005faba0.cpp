// CTCInventoryMap::IsThingAsPosBeingDrawn(const C3DVector& pos) const -- false when one of the four flags of the split mini maps leaves the position out
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FABA0, 118 bytes, thiscall, `ret 4`.
// Leaf: ?IsThingAsPosBeingDrawn@CTCInventoryMap@@IBE_NABVC3DVector@@@Z
// Name: Ego_r.pdb and FableWin.pdb (protected; the only member of CTCInventoryMap with this signature).
// Shape: four `if (flag && compare) return false;`; the limits are Z 51 (0x01253D40) and Y 4740 (0x01257088).
// Unit: this file holds the text of four functions of tc_inventory_map.cpp (lines of FableWin.pdb): 0x005FABA0 (4436 to 4455), 0x005FBAA0 (2685 to 2735),
//   0x005FE840 (3257 to 3428) and 0x00603000 (2739 to 3253). The other three rows include it. 0x005FE840 and 0x00603000 equal Fable.exe only when the body of
//   0x005FBAA0 stands before them: VC7.1 then knows that the C2DVector it gets by reference does not escape, and keeps each marker's position in esi and edi across
//   AddChild (0x005FEC62 to 0x005FEC8E, 0x00603AE8 to 0x00603B51). With it only declared they have 2395 and 9665 bytes for 2379 and 9571.
// Inline-budget: forced are CCharString::operator< (FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS: 0x0042AAB3 calls 0x00429950 itself, at 0x0042AAD4) and the colour's copy
//   constructor with Initialise (FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26: CUIState's copy constructor 0x00429E29 has no call); both change only those two
//   copies. noinline are _M_find<CCharString> 0x0042B467 (0x0042BEF2 calls it at 0x0042BEF6), __uninitialized_copy 0x00613DD0 and __uninitialized_fill_n 0x00613E30
//   (0x006182F0 calls them at 0x00618357, 0x006183C8 and 0x006183AC) and __find (FABLE_RETAIL_STLP_FIND_NOINLINE_BODY, in 0x00603000).
// Copies: stlport/fable_ui_size_copies.h gives the shared UI templates their size-built form; it must stand before engine/NUISystem_CSprite.h, elsewhere two loads at
//   0x00603C23 change places. The copy of CCountedPointer<CComponent>::Reset stays the speed-built one: with a size-built Reset 0x00603000 does not equal Fable.exe.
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
// Listed debt, as in 0x00603000 before: ~CSubDefClassBase is user-declared here (engine/CSubDefClassBase.h; both PDBs mark it compiler-generated). With the
// implicit one VC7.1 changes the order of two loads in 0x00603000.
#define FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR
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
#undef for
// 0x00603000
void CTCInventoryMap::CreateMiniMapMarkers(NUISystem::CComponent* parent, CRegion& region)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> marker;
    const CPlayerGuiDef& guiDef = CPlayerGui::PeekGuiDef();
    MiniMapIsPrisonCourtyard1 = false;
    MiniMapIsPrisonCourtyard2 = false;
    MiniMapIsHeadsmansHillNorth = false;
    MiniMapIsHeadsmansHillSouth = false;
    std::map<CCharString, long>::const_iterator graphic = guiDef.MiniMapGraphics.find(region.GetMiniMapGraphic());
    if (graphic != guiDef.MiniMapGraphics.end()) {
        std::map<CCharString, long>::const_iterator courtyard1 = guiDef.MiniMapGraphics.find("MINIMAP_PRISONCOURTYARD1");
        std::map<CCharString, long>::const_iterator courtyard2 = guiDef.MiniMapGraphics.find("MINIMAP_PRISONCOURTYARD2");
        std::map<CCharString, long>::const_iterator executionTree = guiDef.MiniMapGraphics.find("MINIMAP_EXECUTIONTREE");
        if (GetMiniMapGraphic(region) == (unsigned long)courtyard1->second)
            MiniMapIsPrisonCourtyard1 = true;
        else if (GetMiniMapGraphic(region) == (unsigned long)courtyard2->second) {
            MiniMapIsPrisonCourtyard1 = false;
            MiniMapIsPrisonCourtyard2 = true;
        } else if (GetMiniMapGraphic(region) == (unsigned long)executionTree->second)
            MiniMapIsHeadsmansHillNorth = true;
    }
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        if (MiniMapIsHeadsmansHillNorth && hero->GetPos().Y <= 4740.0f) {
            MiniMapIsHeadsmansHillNorth = false;
            MiniMapIsHeadsmansHillSouth = true;
        } else if (MiniMapIsHeadsmansHillSouth && hero->GetPos().Y > 4740.0f) {
            MiniMapIsHeadsmansHillNorth = true;
            MiniMapIsHeadsmansHillSouth = false;
        }
    }
    if (PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName()) != PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())) {
        // Not the hero's region: re-create the markers cached by the last visit.
        for (unsigned long i = 0; i < MiniMapMarkers.size(); ++i) {
            if (MiniMapMarkers[i].Region == PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName())) {
                marker.Reset(manager->CreateComponent(MiniMapMarkers[i].UIDefName, false));
                marker->GetStates()[0].Position = MiniMapMarkers[i].Position;
                NUISystem::CSprite* sprite = GFDebugPDynamicCast(marker.Get(), (NUISystem::CSprite*)0);
                if (MiniMapMarkers[i].GraphicIndex)
                    sprite->SetGraphicIndex(MiniMapMarkers[i].GraphicIndex);
                sprite->SetAngle(MiniMapMarkers[i].Angle);
                parent->AddChild(marker);
            }
        }
        return;
    }
    std::vector<long> maps = region.GetMaps();
    if (maps.empty())
        return;
    if (!maps.empty())
        for (unsigned long i = 0; i < maps.size(); ++i)
            if (!PeekWorld().PeekWorldMap().IsMapLoaded(maps[i]))
                return;
    for (std::vector<CUIMiniMapMarker>::iterator cached = MiniMapMarkers.begin(); cached != MiniMapMarkers.end(); ) {
        if (cached->Region == PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName()))
            cached = MiniMapMarkers.erase(cached);
        else
            ++cached;
    }
    if (hero && !hero->IsDead()) {
        marker.Reset(manager->CreateComponent("UI_HERO_MARKER", false));
        NUISystem::CSprite* heroMarker = GFDebugPDynamicCast(marker.Get(), (NUISystem::CSprite*)0);
        C2DVector heroPosition;
        GetRelativePosOnMiniMap(region, hero->GetPos(), heroPosition);
        marker->GetStates()[0].Position = heroPosition;
        CTCPhysicsBase* physics = hero->GetPhysicsTC();
        // FITTED: AddChild in both arms (one cross-jumped AddChild in the bytes, 0x00603552; see the row's own file).
        if (physics) {
            heroMarker->SetAngle(1.0f - physics->GetFacingAngleXY());
            parent->AddChild(marker);
        } else
            parent->AddChild(marker);
    }
    // Creatures with information that are not the hero's body guards.
    if (!maps.empty())
    for (unsigned long i = 0; i < maps.size(); ++i) {
        std::list<CThingAICreature*> creatures;
        CThingFilter_HasInformation hasInformation;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(hasInformation, CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), creatures);
        std::list<CThingAICreature*>::iterator it = creatures.begin();
        if (it != creatures.end())
        for (; it != creatures.end(); ++it) {
            CThingAICreature* creature = *it;
            std::vector<CThing*> followers;
            CTCFollowed* followed;
            if (ParentThing->GetTC(&followed))
                followed->GetFollowers(followers);
            if (std::find(followers.begin(), followers.end(), creature) == followers.end()
                || !(creature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD")
                    || creature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_WEAK")
                    || creature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD")
                    || creature->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD_WEAK"))) {
                marker.Reset(manager->CreateComponent("UI_INTERESTING_MARKER", false));
                if (IsThingAsPosBeingDrawn(creature->GetPos())) {
                    C2DVector position;
                    GetRelativePosOnMiniMap(region, creature->GetPos(), position);
                    marker->GetStates()[0].Position = position;
                    parent->AddChild(marker);
                }
            }
        }
    }
    // Teleporters.
    for (unsigned long i = 0; i < maps.size(); ++i) {
        std::list<const CThingMarker*> teleporters;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingMarker>(GFFilter_Bind2(CThingFilter_HasTC(TCI_TELEPORTER), CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), teleporters);
        for (std::list<const CThingMarker*>::iterator it = teleporters.begin(); it != teleporters.end(); ++it) {
            if (IsThingAsPosBeingDrawn((*it)->GetPos())) {
                const CTCTeleporter* teleporter;
                (*it)->PeekTC(&teleporter);
                marker.Reset(manager->CreateComponent("UI_TELEPORT_MARKER", false));
                C2DVector position;
                GetRelativePosOnMiniMap(region, (*it)->GetPos(), position);
                marker->GetStates()[0].Position = position;
                parent->AddChild(marker);
                if (!teleporter->IsActive())
                    marker->MakeUnavailable();
                CUIMiniMapMarker miniMapMarker;
                miniMapMarker.Position = position;
                miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                miniMapMarker.UIDefName = CCharString("UI_TELEPORT_MARKER");
                const long length = miniMapMarker.UIDefName.GetLength();
                miniMapMarker.DefNameLength = length;
                miniMapMarker.GraphicIndex = 0;
                MiniMapMarkers.push_back(miniMapMarker);
            }
        }
    }
    // Houses owned by the hero or for sale.
    for (unsigned long i = 0; i < maps.size(); ++i) {
        std::list<const CThingBuilding*> buildings;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingBuilding>(GFFilter_Bind2(CThingFilter_HasTC(TCI_BUYABLE_HOUSE), CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), buildings);
        for (std::list<const CThingBuilding*>::iterator it = buildings.begin(); it != buildings.end(); ++it) {
            if (IsThingAsPosBeingDrawn((*it)->GetPos())) {
                const CTCBuyableHouse* house;
                (*it)->PeekTC(&house);
                CUIMiniMapMarker miniMapMarker;
                if (house->GetOwnedByPlayer()) {
                    marker.Reset(manager->CreateComponent("UI_HOUSE_OWNED_MARKER", false));
                    miniMapMarker.UIDefName = CCharString("UI_HOUSE_OWNED_MARKER");
                } else if (house->IsForSale()) {
                    marker.Reset(manager->CreateComponent("UI_HOUSE_FOR_SALE_MARKER", false));
                    miniMapMarker.UIDefName = CCharString("UI_HOUSE_FOR_SALE_MARKER");
                }
                if (house->GetOwnedByPlayer() || house->IsForSale()) {
                    C2DVector position;
                    GetRelativePosOnMiniMap(region, (*it)->GetPos(), position);
                    marker->GetStates()[0].Position = position;
                    parent->AddChild(marker);
                    miniMapMarker.Position = position;
                    miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    const long length = miniMapMarker.UIDefName.GetLength();
                miniMapMarker.DefNameLength = length;
                    miniMapMarker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(miniMapMarker);
                }
            }
        }
    }
    // Wives and creatures attracted to the hero.
    for (unsigned long i = 0; i < maps.size(); ++i) {
        std::vector<CThingAICreature*> wives;
        PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(CThingFilter_HasTC(TCI_WIFE), CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), wives);
        for (unsigned long j = 0; j < wives.size(); ++j) {
            if (IsThingAsPosBeingDrawn(wives[j]->GetPos())) {
                CTCWife* wife;
                wives[j]->GetTC(&wife);
                CUIMiniMapMarker miniMapMarker;
                if (wife->IsMarriedToThePlayer()) {
                    marker.Reset(manager->CreateComponent("UI_WIFE_MARKER", false));
                    miniMapMarker.UIDefName = CCharString("UI_WIFE_MARKER");
                } else if (wife->IsAttractedToHero()) {
                    marker.Reset(manager->CreateComponent("UI_ATTRACTED_MARKER", false));
                    miniMapMarker.UIDefName = CCharString("UI_ATTRACTED_MARKER");
                }
                if (wife->IsMarriedToThePlayer() || wife->IsAttractedToHero()) {
                    C2DVector position;
                    GetRelativePosOnMiniMap(region, wives[j]->GetPos(), position);
                    marker->GetStates()[0].Position = position;
                    parent->AddChild(marker);
                    miniMapMarker.Position = position;
                    miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    const long length = miniMapMarker.UIDefName.GetLength();
                miniMapMarker.DefNameLength = length;
                    miniMapMarker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(miniMapMarker);
                }
            }
        }
    }
    // Enemies of the hero (not the guild sparrows).
    if (hero && !hero->IsDead()) {
        for (unsigned long i = 0; i < maps.size(); ++i) {
            std::vector<CThingAICreature*> enemies;
            PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingAICreature>(GFFilter_Bind2(CThingFilter_EnemyCreature(*hero), CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), enemies);
            for (unsigned long j = 0; j < enemies.size(); ++j) {
                if (IsThingAsPosBeingDrawn(enemies[j]->GetPos()) && !(enemies[j]->GetDefName() == "CREATURE_BIRD_GUILD_SPARROW")) {
                    marker.Reset(manager->CreateComponent("UI_ENEMY_MARKER", false));
                    C2DVector position;
                    GetRelativePosOnMiniMap(region, enemies[j]->GetPos(), position);
                    marker->GetStates()[0].Position = position;
                    parent->AddChild(marker);
                    CUIMiniMapMarker miniMapMarker;
                    miniMapMarker.Position = position;
                    miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    miniMapMarker.UIDefName = CCharString("UI_ENEMY_MARKER");
                    const long length = miniMapMarker.UIDefName.GetLength();
                miniMapMarker.DefNameLength = length;
                    miniMapMarker.GraphicIndex = 0;
                    MiniMapMarkers.push_back(miniMapMarker);
                }
            }
        }
    }
    // Demon doors.
    std::list<const CThingCreatureBase*> demonDoors;
    PeekWorld().PeekThingSearchTools().GetAllThings<CThingCreatureBase>(std::mem_fun_ref(&CThingCreatureBase::IsDemonDoor), demonDoors);
    for (std::list<const CThingCreatureBase*>::iterator door = demonDoors.begin(); door != demonDoors.end(); ++door) {
        const CThingCreatureBase* demonDoor = *door;
        if (IsThingAsPosBeingDrawn(demonDoor->GetPos())) {
            marker.Reset(manager->CreateComponent("UI_DEMON_DOOR_MARKER", false));
            C2DVector position;
            GetRelativePosOnMiniMap(region, demonDoor->GetPos(), position);
            marker->GetStates()[0].Position = position;
            parent->AddChild(marker);
            CUIMiniMapMarker miniMapMarker;
            miniMapMarker.Position = position;
            miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
            miniMapMarker.UIDefName = CCharString("UI_DEMON_DOOR_MARKER");
            const long length = miniMapMarker.UIDefName.GetLength();
            miniMapMarker.DefNameLength = length;
            miniMapMarker.GraphicIndex = 0;
            MiniMapMarkers.push_back(miniMapMarker);
        }
    }
    ConstructRegionExitMarkers(parent, region);
    // Traders whose shop keeper is in.
    for (unsigned long i = 0; i < maps.size(); ++i) {
        std::list<const CThingCreatureBase*> traders;
        PeekWorld().PeekThingSearchTools().GetAllThings<CThingCreatureBase>(GFFilter_Bind2(CThingFilter_HasTC(TCI_SHOP_KEEPER), CThingFilter_InMap(PeekWorld().PeekWorldMap(), maps[i])), traders);
        std::list<const CThingCreatureBase*>::iterator it = traders.begin();
        if (it != traders.end()) do {
            const CThingCreatureBase* trader = *it;
            const CTCShopKeeper* shopKeeper;
            if (IsThingAsPosBeingDrawn(trader->GetPos()) && trader && !trader->IsDead() && trader->HasTC(TCI_SHOP)
                && trader->PeekTC(&shopKeeper) && shopKeeper->GetShopTC() && shopKeeper->GetShopTC()->IsShopKeeperAvailable()) {
                marker.Reset(manager->CreateComponent("UI_TRADER_MARKER", false));
                C2DVector position;
                GetRelativePosOnMiniMap(region, trader->GetPos(), position);
                marker->GetStates()[0].Position = position;
                parent->AddChild(marker);
                CUIMiniMapMarker miniMapMarker;
                miniMapMarker.Position = position;
                miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                miniMapMarker.UIDefName = CCharString("UI_TRADER_MARKER");
                const long length = miniMapMarker.UIDefName.GetLength();
                miniMapMarker.DefNameLength = length;
                miniMapMarker.GraphicIndex = 0;
                MiniMapMarkers.push_back(miniMapMarker);
            }
        } while (++it != traders.end());
    }
    // Markers placed on the mini map by scripts.
    std::list<const CMiniMapDisplay::CMarkerInfo*> nonAutoMarkers;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetMiniMap().GetNonAutoMarkers(nonAutoMarkers);
    for (std::list<const CMiniMapDisplay::CMarkerInfo*>::iterator info = nonAutoMarkers.begin(); info != nonAutoMarkers.end(); ++info) {
        const CMiniMapDisplay::CMarkerInfo* markerInfo = *info;
        C3DVector pos;
        if (markerInfo->PThing.Get())
            pos = markerInfo->PThing->GetPos();
        if (MiniMapIsPrisonCourtyard1 && pos.Z > 51.0f)
            continue;
        if (MiniMapIsPrisonCourtyard2 && pos.Z <= 51.0f)
            continue;
        if (MiniMapIsHeadsmansHillNorth && pos.Y <= 4740.0f)
            continue;
        if (MiniMapIsHeadsmansHillSouth && pos.Y > 4740.0f)
            continue;
        marker.Reset(manager->CreateComponent("UI_MINI_MAP_MARKER", false));
        C2DVector position;
        GetRelativePosOnMiniMap(region, pos, position);
        marker->GetStates()[0].Position = position;
        GFDebugPDynamicCast(marker.Get(), (NUISystem::CSprite*)0)->SetGraphicIndex(markerInfo->GraphicIndex);
        parent->AddChild(marker);
    }
    // The hero's henchmen.
    std::vector<CThing*> followers;
    CTCFollowed* followed;
    if (ParentThing->GetTC(&followed))
        followed->GetFollowers(followers);
    for (unsigned long j = 0; j < followers.size(); ++j) {
        CThing* follower = followers[j];
        if (IsThingAsPosBeingDrawn(follower->GetPos()))
            if (follower->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD")
                || follower->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_WEAK")
                || follower->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD")
                || follower->GetDefGlobalIndex() == (unsigned long)CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD_WEAK")) {
            marker.Reset(manager->CreateComponent("UI_HENCHMAN_MARKER", false));
            C2DVector position;
            GetRelativePosOnMiniMap(region, follower->GetPos(), position);
            marker->GetStates()[0].Position = position;
            parent->AddChild(marker);
            CUIMiniMapMarker miniMapMarker;
            miniMapMarker.Position = position;
            miniMapMarker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
            miniMapMarker.UIDefName = CCharString("UI_HENCHMAN_MARKER");
            const long length = miniMapMarker.UIDefName.GetLength();
            miniMapMarker.DefNameLength = length;
            miniMapMarker.GraphicIndex = 0;
            MiniMapMarkers.push_back(miniMapMarker);
        }
    }
}