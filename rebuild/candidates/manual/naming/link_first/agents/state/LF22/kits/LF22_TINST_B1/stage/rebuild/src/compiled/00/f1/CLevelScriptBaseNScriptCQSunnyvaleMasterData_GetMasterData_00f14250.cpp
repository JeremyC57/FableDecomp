// public: class NScript::CQ_SunnyvaleMasterData * __thiscall CLevelScriptBase<class NScript::CQ_SunnyvaleMasterData>::GetMasterData(void)
// Leaf: ?GetMasterData@?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@QAEPAVCQ_SunnyvaleMasterData@NScript@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F14250; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00F0FB70 (NScript::CQ_ArenaScript::Main) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?DrawGetEnvironment@CWorld@@QAEPAXXZ.
// Model: the caller 0x00F0FB70's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
extern "C" int __cdecl rand();
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/EMusicSetType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/fable_script_cutscene.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
extern CGameScriptInterfaceBase* pDSTGame;
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::map();
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::~map();
template<> std::map<CCharString,CCharString>::map();
template<> std::map<CCharString,CCharString>::~map();
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
template <class T> inline T* CLevelScriptBase<T>::GetMasterData() { return MasterScriptData; }
#define T IsActiveThreadTerminating()
#define NSF Game->NewScriptFrame()
#define AR_WAIT_LEVEL(NAME) \
    while (!Game->IsLevelLoaded(NAME)) { \
        NSF; \
        if (T) return; \
    } \
    if (T) return;
#define AR_START(THING,HANDLE) \
    if (HANDLE.IsValid()) HANDLE.Release(); \
    while (!Game->StartScriptingEntity(THING,HANDLE,SCRIPT_AI_PRIORITY_HIGHEST)) { \
        NSF; \
        if (T) return; \
    } \
    if (T) return;
#define AR_CELL_WHISPER \
    if (ArenaRound>2) { \
        if (T) return; \
        if (!Game->GetThingWithScriptName("CellWhisper").IsAlive()) { \
            if (T) return; \
            Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_ARENA",Game->GetThingWithScriptName("FlickPoint").GetPos(),"CellWhisper",false); \
        } \
    } \
    else if (Game->GetThingWithScriptName("CellWhisper").IsAlive()) { \
        if (T) return; \
        Game->RemoveThing(Game->GetThingWithScriptName("CellWhisper"),false,true); \
    }
#define AR_OBJECTIVE(TEXT) \
    Game->SetQuestCardObjective(Game->GetActiveQuestName(),TEXT,"Arena","KnotholeGlade");
#define AR_TITLE(N,TEXT) \
    case N: \
        args["$HEROTITLE"]=TEXT; \
        break;
template NScript::CQ_SunnyvaleMasterData * CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>::GetMasterData();
