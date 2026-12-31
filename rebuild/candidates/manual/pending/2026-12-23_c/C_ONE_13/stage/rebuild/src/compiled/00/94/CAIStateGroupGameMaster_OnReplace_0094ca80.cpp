// Leaf: ?OnReplace@CAIStateGroup_GameMaster@@MAEXXZ
// CAIStateGroup_GameMaster::OnReplace() -- release the game-table component (interface 0xcf) of the tracked
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// thing, run the seat base's OnReplace, then clear the creature's interface-0xd2 component pointer at +0xc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094CA80, length 180 bytes (+ int3 padding). Vtable slot 10.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice on the pointer at +0x24), CVectorMap::LowerBound
// @ 0x0040F020 (inlined GetInterface: 0xcf = bit 15 of +0x38, 0xd2 = bit 18 of +0x38), the 0xcf component's
// CTCTavernGame::UnRegisterGameMaster @ 0x0094D480, the base
// OnReplace @ 0x009498B0 (manifest label CAIStateGroup_GoToPub::OnReplace: the shared seat-group base body).
// Shape: two inlined GetInterface lookups whose results are used unconditionally (miss path reads the
// never-written slot shared with the key temporary); the final store is duplicated on both paths.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_UNREGISTERGAMEMASTER_ONE
#define FABLE_RETAIL_CTCTAVERNGAMEMASTER_SETGAME
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_GameMaster.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameMaster.h"

void CAIStateGroup_GameMaster::OnReplace()
{
    if (PTable.GetPItem()) {
        CTCTavernGame* game;
        ((CThing*)PTable.GetPItem())->GetTC(TCI_TAVERN_GAME, &game);
        game->UnRegisterGameMaster();
    }
    CAIStateGroup_GoToPub::OnReplace();
    CTCTavernGameMaster* master;
    PBrain->Creature->GetTC(TCI_TAVERN_GAME_MASTER, &master);
    master->SetGame(0);
}
