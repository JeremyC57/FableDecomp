#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
// Grade: RELOCATION_MATCH (1393) -- held: RELOC_CONFLICT set<long> find 00616580 v landed 00b2eb20 (BLOCKED.md)
#define FABLE_RETAIL_STLP_LIST_BASE_CONVERT_ALLOCATOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
// Flags: /Gr
// Leaf: ?InitialiseRegionExitMarkers@CMiniMapDisplay@@IAEXXZ
// Original iterator scope expansion is visible on mini_map_display.cpp lines 687, 718 and 750.
#define FABLE_RETAIL_MINIMAP_FOR if (false) {} else for
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_STATCLASSTYPENAME
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTCOFLEAFTYPE_BODY
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCDREGIONEXIT_MINIMAPLABEL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUIDEF_MINIMAPMARKERGRAPHICS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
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
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::InitialiseRegionExitMarkers()
{
    if (PRegion != 0)
    {
        const CWorld& world = CMainGameComponent::Get()->PeekWorld();
        const CWorldMap& world_map = world.PeekWorldMap();
        const long current_region = world_map.GetLoadedRegion();


        std::set<long> core_quest_next_regions;
        std::set<long> optional_quest_next_regions;
        const std::list<CIntelligentPointer<CThing> >& active_quest_cards = CQuestManager::Get().GetActiveQuestCards();
        FABLE_RETAIL_MINIMAP_FOR (std::list<CIntelligentPointer<CThing> >::const_iterator quest_card_it = active_quest_cards.begin(); quest_card_it != active_quest_cards.end(); ++quest_card_it)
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

        FABLE_RETAIL_MINIMAP_FOR (std::list<const CThing*>::const_iterator it = exit_list.begin(); it != exit_list.end(); ++it)
        {
            const CThing* pthing = *it;

            const CTCDRegionExit* ptcd_region_exit;
            pthing->PeekTCDriver(&ptcd_region_exit);

            if (ptcd_region_exit->IsActive() && !ptcd_region_exit->IsHiddenOnMiniMap())
            {
                long graphic_id = 11;
                long connected_region_id = world_map.GetRegionNumberFromName(ptcd_region_exit->GetNameOfRegionConnectingTo());

                if (pthing->GetScriptName() != "NoQuestRoute")
                {
                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        graphic_id = 12;
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        graphic_id = 13;
                    }
                }

                AddAutoMarker(*pthing, CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[graphic_id]);
            }
        }


        std::list<const CThing*> objects_list;
        world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>(), objects_list);

        FABLE_RETAIL_MINIMAP_FOR (std::list<const CThing*>::const_iterator it = objects_list.begin(); it != objects_list.end(); ++it)
        {
            const CThing* pthing = *it;

            const CTCActionUseScriptedHook* ptc_scripted_hook;
            pthing->PeekTC(&ptc_scripted_hook);
            if (!ptc_scripted_hook->IsHiddenOnMiniMap())
            {
                CThing* pentrance = ptc_scripted_hook->GetPEntranceConnectedTo();
                if (IS_THING_ALIVE(pentrance))
                {
                    long graphic_id = 11;
                    long connected_region_id = world_map.GetRegionNumberMapIsIn(world_map.GetMapNumberAt(pentrance->GetPos()));

                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        graphic_id = 12;
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        graphic_id = 13;
                    }

                    AddAutoMarker(*pthing, CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[graphic_id]);
                }
            }
        }
    }
}
