// CGameScriptInterface::CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world, CPlayerManager& players, CDisplayEngine& display) -- the interface of the scripts: keep the services of the engine, no current player, no script, an empty hero thing and no timers
// Leaf: ??0CGameScriptInterface@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCDisplayEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7740; its one call is 0x004A6638. Writes the class tables 0x01260F0C (918 slots) and 0x0126009C (917).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_IMPLICIT_DTORS
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_HEROSTHING
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_LOGBOOK_CATEGORY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"

inline CScriptThing::CScriptThing() { }
extern CGameScriptInterface* g_pGameScriptInterfaceInstance;           // 0x0143E8F0
void __fastcall SetDSTGame(CGameScriptInterfaceBase&);                 // 0x00CBE0C0

CGameScriptInterface::CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions,
                                           CWorld& world, CPlayerManager& players, CDisplayEngine& display)
    : World(&world), Component(&component), DisplayEngine(&display), DefinitionManager(const_cast<CGameDefinitionManager*>(&definitions)), PlayerManager(&players),
      ThingSearchTools(&world.GetThingSearchTools()), CurrentPlayer(-1), CurrentLevelID(0), CurrentScriptLevelID(0), CurrentScriptID(0),
      InMovieSequence(false), AllowScreenFadingIfAlreadyFaded(false), CameraResetToViewBehindHeroCount(-1), CreateCreatureDelayFrames(0)
{
    g_pGameScriptInterfaceInstance = this;
    SetDSTGame(*this);
}

// The copies of the timer map's parts that the link keeps (0x004DD287 0x004DB948 0x004DB91F 0x004DA2AC) come from units built for size.
#pragma optimize("s", on)
