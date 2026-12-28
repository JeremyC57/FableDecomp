// NScript::CQ_WaspBossScript::WatchForCutscene() -- script thread: wait for the queen hornet to attack, then cast the hero (HERO) in CS_WASPBOSS_QUEEN inside a paused movie sequence, turn the hero towards the queen, reset the camera and mark the cut-scene finished
// Leaf: ?WatchForCutscene@CQ_WaspBossScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E12330, 586 bytes, thiscall, plain `ret`.
// Identity (proven): the landed CQ_WaspBossScript::Main 0x00E0EA40 spawns this body (function pointer at 0x00E0F17C)
//   under the thread name "WatchForCutscene"; Ego_r.pdb / FableWin.pdb ?WatchForCutscene@CQ_WaspBossScript@NScript@@QAEXXZ
//   (void, no arguments). The catalog's "CScriptGameResourceObjectScriptedThingBase_HandleQueenHornetCutscene" is a
//   placeholder.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, CBaseObject ctor / operator= / dtor 0x0099A380 / 0x0099A3B0 / 0x0099A430 (all protected, Ego_r.pdb),
//   malloc 0x00BFEA0E (the map header node), operator delete 0x00BFE9BC (CCPPointerInfo), map<CCharString,
//   CScriptGameResourceObjectScriptedThingBase>::operator[] 0x00CD3D2E and ~map 0x00CDBFB0 (Ego_r.pdb spellings),
//   RunCutsceneMacro 0x00CBFB7D (__fastcall, Ego_r.pdb), CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer
//   0x006E7AB0 (FableWin.pdb), ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0, ~CScriptThing 0x004AA840; the quest
//   interface (+0x40) slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName,
//   370 StartMovieSequence, 379 PauseAllNonScriptedEntities, 416 CameraDefault, 475 EntitySetFacingAngleTowardsThing,
//   512 EntitySetCutsceneBehaviour.
// Strings: "QueenHornet" 0x012E0198, "HERO" 0x01255174, "" 0x0122D70E, "CS_WASPBOSS_QUEEN" 0x012E05A0.
// Layout (retail = Ego_r.pdb - 0x14, as the landed WaspIntro 0x00E12F20): QueenHornetAttacks +0x4b (PDB +0x5f),
//   CutsceneFinished +0x4c (PDB +0x60).
// Shape: the landed WaspIntro sibling, with the cast map spelled as the real STLport 4.6 std::map (inline constructor:
//   malloc'd header node; out-of-line operator[] and destructor).
// Model: shared headers only. ScriptedThingBase and MovieBase keep their implicit destructors, so the class table's ??_G 0x007E7520 and
//   ~ScriptedThingBase 0x007E74D0 are the homes' bytes. ~CCountedPointer<MovieBase> 0x006E7AB0 is called in retail: declared only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the kept copy 0x007E70E0 clears Data first
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
enum ECutsceneBehaviour { };
namespace NScript {

class CQ_WaspBossScript : public CScriptBase {
public:
    CGameScriptInterface* GSI;                          // +0x40
    void*                 PMasterData;                  // +0x44
    unsigned char         _pad48[3];
    bool                  QueenHornetAttacks;           // +0x4b (PDB +0x5f)
    bool                  CutsceneFinished;             // +0x4c (PDB +0x60)
    void WatchForCutscene();
};

void CQ_WaspBossScript::WatchForCutscene()
{
    while (!QueenHornetAttacks) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing queen = GSI->GetThingWithScriptName("QueenHornet");
    GSI->EntitySetCutsceneBehaviour(queen, (ECutsceneBehaviour)2);
    CScriptGameResourceObjectScriptedThingBase hero;
    GSI->StartScriptingEntity(GSI->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["HERO"] = hero;
    CScriptGameResourceObjectMovieBase movie;
    GSI->StartMovieSequence("", movie);
    CGameScriptInterface* game = GSI;
    game->PauseAllNonScriptedEntities(true);
    RunCutsceneMacro("CS_WASPBOSS_QUEEN", cast, 0, 0, false, true);
    GSI->EntitySetFacingAngleTowardsThing(GSI->GetHero(), queen, true);
    GSI->CameraDefault();
    CutsceneFinished = true;
    game->PauseAllNonScriptedEntities(false);
}
}   // namespace NScript
