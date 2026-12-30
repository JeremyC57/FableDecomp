// CAIStateGroup_GameMaster::OfferPlayerAGame() -- play OFFER_GAME, speak the table game's banter at the hero until it finishes, then schedule the next reaction 5..14 seconds ahead
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094CE60, length 437 bytes.
// Leaf: ?OfferPlayerAGame@CAIStateGroup_GameMaster@@IAE_NXZ
// Callees: GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0,
//          CBaseIntelligentPointer GetPItem @ 0x00A01B50 / ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90, CVectorMap::LowerBound
//          @ 0x0040F020 (interface 0xcf), CTCTavernGame::GetBanter @ 0x005EA3C0, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0,
//          CCreatureAction_PlayAnimation @ 0x008424F0, ~CCreatureActionBase @ 0x00693EF0 (manifest "CPhysicsMeshInfo" is
//          propagated), AIAction_PerformAction @ 0x0097D8B0, AIAction_SpeakAISpeechToTarget @ 0x009812C0, Terminate
//          @ 0x008FCF40, GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, CWorld::GetFrame @ 0x0049D870 (manifest
//          "GFGetPreMainMemoryUsed" is propagated), CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Shape: the bitset::test GetInterface (bool materialised to a frame byte, ternary end/hit pick straight into ecx; the miss
//          path reads the never-written slot); the animation string is a temporary of the PerformAction statement, and the lookup key
//          shares its slot; `do { r = Speak(...) } while (r == 4)`; the random seconds and a NAMED fps local are taken
//          before CWorld::GetFrame (fps rides in ebx across the call).
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/ThingAlive.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_GameMaster.h"

bool CAIStateGroup_GameMaster::OfferPlayerAGame()
{
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero == 0 || !IS_THING_ALIVE(PTable))
        return false;
    CTCTavernGame* game;
    PTable->GetTC(&game);
    long banter = game->GetBanter();
    AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "OFFER_GAME", CSoundPair(), false, true, false, 0, 0));
    EAIActionReturn result;
    do {
        result = AIAction_SpeakAISpeechToTarget(ACTION_REPEAT_CALLBACK, &GetCreature(), hero, banter, false, 0x22);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result == AI_ACTION_TERMINATE_PROCESS) {
        Terminate();
        return false;
    }
    unsigned long seconds = GFRandom(10, GetPWorldSeed());
    long fps = CMainGameComponent::GetConstantFPS();
    TimeNextReactToPlayer = CWorld::GetFrame() + (seconds + 5) * fps;
    return true;
}
