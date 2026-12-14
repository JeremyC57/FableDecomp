// CCreatureAction_RiseUp::RemoveUndergroundMode() -- take the creature out of mode 30 through its mode-manager component (interface type 0x31) and refresh the mini-map display
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B7640, length 96 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CVectorMap::LowerBound @ 0x0040F020 (the inlined GetInterface lookup for type 0x31 = bit 17 of the
// bitset dword at +0x24), CTCCreatureModeManager::RemoveMode(unsigned long) @ 0x0073ABA0 (landed naming), the game UI singleton at 0x013B8790: GetMiniMap(0) @ 0x00437CE0
// then CMiniMapDisplay::UpdateMarkers @ 0x0082B7C0 (the manifest's labels of those two are propagated). Shape: the mode manager is read from the frame slot even when absent (as 0x00849250).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008b7640 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveUndergroundMode@CCreatureAction_RiseUp@@IAEXXZ
#define FABLE_RETAIL_RISE_REMOVE_UNDERGROUND_PASS33
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCreatureAction_RiseUp.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CCreatureAction_RiseUp::RemoveUndergroundMode()
{
    CTCCreatureModeManager* modes;
    PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    modes->RemoveMode(30);
    CPlayerGui::Get().GetMiniMap().UpdateMarkers(false);
}
