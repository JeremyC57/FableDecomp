// CWorldMap::PostRegionLoad(long region) -- for every village thing in the world: populate it with villagers the first time (else create any missing dummy villagers), fill its crate stacks and add its crate tasks, bracketed by loading-progress ticks; then re-enable sound themes
// Leaf: ?PostRegionLoad@CWorldMap@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005064C0, 542 bytes, `ret 4` (virtual; the region argument is unused).
//   Ego_r.pdb / FableWin.pdb ?PostRegionLoad@CWorldMap@@UAEXJ@Z.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list header and vector storage),
//   CThingSearchTools::GetAllThings<CThing, list<CThing*>, CThingFilter_HasTC> 0x004ACD70 (same-TU body; World->PThingSearchTools,
//   +0x20) -> CThingSearchTools::PeekClassList 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0,
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, __fastcall NProgressDisplay::DisplayProgress 0x009E9F40,
//   CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inline CThing::GetTC<CTCVillage>, TC 0x22),
//   CWorldMap::PopulateRegionWithVillagers(CThing&) 0x00502E90, CTCVillage::CreateDummyVillagersIfNecessary 0x00658603,
//   static __fastcall CTCCrateStack::FillStacks(const CTCVillage&, long) 0x007B6B10,
//   vector<long>::_M_insert_overflow 0x00440990 (same-TU body), CTCVillage::AddCrateTasksFromAndTo 0x00659C7E.
// Layout: retail CThing interface bitset +0x20 (TC 0x22 = word +0x24 bit 2), interface map +0x44, ThingTypeFlags +0x6C,
//   scan bits +0x91; CTCVillage PopulatedOnce byte +0x7A; CWorldMap World +0x08, SoundThemesDisabled +0x4C.
// Shape: the same-TU noinline bodies of GetAllThings and _M_insert_overflow (real retail callees, STLport 4.6 / the CThing
//   search template, shared headers) let VC7.1 see the list and the vectors do not escape, so it keeps their pointers in registers and
//   hoists the push_back constants as retail does; the STLport _List_base ctor builds the header in a local first.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_APOLOGISE
#define FABLE_RETAIL_VILLAGE_CRATE_TASKS_PASS33
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_POPULATE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCVillage.h"
#include "engine/CTCCrateStack.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/NProgressDisplay.h"

void CWorldMap::PostRegionLoad(long region)
{
    std::list<CThing*> villages;
    World.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(TCI_VILLAGE), villages);
    for (std::list<CThing*>::iterator it = villages.begin(); it != villages.end(); ++it)
    {
        NProgressDisplay::DisplayProgress("World Map: Post Region Load Villages", -1.0f, false, false);
        CThing* thing = *it;
        CTCVillage* village = 0;
        thing->GetTC(&village);
        if (!village->HasBeenInitiallyPopulated)
        {
            PopulateRegionWithVillagers(*thing);
            village->HasBeenInitiallyPopulated = true;
        }
        else
            village->CreateDummyVillagersIfNecessary();
        CTCCrateStack::FillStacks(*village, 2);
        std::vector<long> from;
        from.push_back(2);
        std::vector<long> to;
        to.push_back(0);
        to.push_back(3);
        village->AddCrateTasksFromAndTo(from, to);
        NProgressDisplay::DisplayProgress("World Map: Post Region Load Villages End", -1.0f, false, false);
    }
    SoundThemesDisabled = false;
}
