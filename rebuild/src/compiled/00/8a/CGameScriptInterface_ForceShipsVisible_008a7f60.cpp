// CGameScriptInterface::ForceShipsVisible() const -- force every live thing with a Bob component visible
// Leaf: ?ForceShipsVisible@CGameScriptInterface@@UBEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A7F60, 164 bytes (`ret`), CGameScriptInterface vtable slot 751.
// NF562 (2026-12-01): was ?ForceShipsVisible@CGameScriptInterfaceMethods@@QBEXXZ on row-local ThingSearchMethods / HasTC /
//   ThingVector / CThingNative models (R499-2: its callee spellings ?GetAllWithTC@ThingSearchMethods / ??RHasTC / ThingRegistry were in
//   no PDB set); now the slot override of engine/CGameScriptInterface.h (FABLE_RETAIL_NSCRIPT, as the landed 0x008A89D0) on
//   engine/CThing.h (GETTC_EXPANDED), CWorld::GetThingSearchTools (FABLE_RETAIL_CWORLD), CThingSearchTools::GetAllThings<CThing>
//   (0x0048D400's define set: its copy here is pick-any and equal to retail 0x0048D400), CThingFilter_HasTC and CTCBob::SetForceVisible.
//   NF542-2: Ego_r 0x008DF990 / FableWin 0x02AB3340 ?ForceShipsVisible@CGameScriptInterface@@UBEXXZ call GetAllThings<CThing,
//   vector<CThing*>, CThingFilter_HasTC>, LowerBound, SetForceVisible in that order, as retail (FableWin also IS_THING_ALIVE, GetTC<CTCBob>).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CWorld.h"
#include "engine/CTCBob.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::ForceShipsVisible() const
{
    std::vector<CThing*> things;
    World->GetThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(TCI_BOB), things);
    for (std::vector<CThing*>::iterator it = things.begin(); it != things.end(); ++it)
    {
        CThing* thing = *it;
        if (thing && !thing->IsDead() && thing->HasTC(TCI_BOB))
        {
            CTCBob* bob;
            thing->GetTC(TCI_BOB, &bob);
            bob->SetForceVisible();
        }
    }
}
