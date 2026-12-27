// CTCDNavigationSeed::Create(def_index, position) -- creates a thing for player 4 on the map under the position, places its navigation seed there and activates it;
//   a thing without a navigation seed is killed; null when a step fails
// Leaf: ?Create@CTCDNavigationSeed@@SIPAVCThing@@JABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00778DE0, 94 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Class: it stands behind Construct 0x00778D60, which it calls, and before CThing::GetTCDriver<CTCDNavigationSeed> 0x00778E40; the three stand together in
//   tcd_navigation_seed.obj of FableWin.pdb. The bit it tests is interface 88, TCI_NAVIGATION_SEED.
// Callees: CWorldMap::GetMapNumberAt (slot 16), CThing::Create 0x004CA1D0, CTCDNavigationSeed::Construct 0x00778D60, CThing::DoActivationSequence 0x004C9CA0,
//   CThing::Kill 0x004C9B80. Nothing in Fable.exe calls this function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_CREATE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTC_DRIVER_BASE
#define FABLE_RETAIL_CTCDNAVIGATIONSEED_CONSTRUCT
#define FABLE_RETAIL_CTCDNAVIGATIONSEED_CREATE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCDNavigationSeed.h"

CThing* FABLE_FASTCALL CTCDNavigationSeed::Create(long def_index, const C3DVector& position)
{
    CThing* thing = CThing::Create(def_index, 4, CThing::GetPCurrentThingManager()->GetWorldMap().GetMapNumberAt(position), true);
    CThing* result = 0;
    if (thing) {
        CTCDNavigationSeed* seed;
        if (thing->GetTCDriver(&seed)) {
            seed->Construct(position);
            if (thing->DoActivationSequence())
                result = thing;
        }
        else
            thing->Kill(false);
    }
    return result;
}
