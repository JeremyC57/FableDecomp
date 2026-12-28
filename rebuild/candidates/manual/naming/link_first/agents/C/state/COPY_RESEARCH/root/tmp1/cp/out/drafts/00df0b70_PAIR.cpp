// NScript::CQ_SecretPassageScript::PrisonEscape() -- once the secret passage is loaded and the hero reaches the cutscene marker: stop the mother following, play the "Jack captures" cutscene (hero + mother cast) and fade out, remove every live follower, make the tortured mother follow the hero by region, remove her and hand the hero the prison escape quest card
// Leaf: ?PrisonEscape@CQ_SecretPassageScript@NScript@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members PImp_Data->Data, PImp_Info->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF0B70, 1281 bytes (int3 padded to 1296).
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940, IsDistanceBetweenThingsUnder
//   0x00CBE2FF, ~CScriptThing 0x004AA840, operator delete 0x00BFE9BC, CBaseObject 0x0099A380 / ~ 0x0099A430, scripted-thing
//   object ~ 0x007E74D0 / operator= 0x008ABD10, ~CMovieImpPointer 0x006E7AB0, cast map Construct 0x00CDBF70 / Destroy 0x00CDBFB0
//   / operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D, ~vector<CScriptThing> 0x008AC970; Game slots 7, 8, 11, 70, 72, 108,
//   230, 231, 295, 370, 373, 376, 379, 480, 697.
// Layout (retail = Ego_r.pdb - 0x14): GlobalMymap +0x54 (cast map), FlagMap +0x60. CQ_SunnyvaleMasterData (no shift):
//   HenchmanOverrideState +0x0c.
// Model: shared headers only. ScriptedThingBase and MovieBase keep their implicit destructors, so the class table's ??_G 0x007E7520 and
//   ~ScriptedThingBase 0x007E74D0 are the homes' bytes. ~CCountedPointer<MovieBase> 0x006E7AB0 is called in retail: declared only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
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
#include "engine/CRGBColour.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// Retail expands these at this row's sites: defined inline after the header.
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
struct CQ_SunnyvaleMasterData {
    unsigned char _pad[0x0c];
    long HenchmanOverrideState;                         // +0x0c
};
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
struct CQ_SecretPassageScript : CScriptBase {
    CGameScriptInterface*   Game;                       // +0x40
    CQ_SunnyvaleMasterData* PMasterData;                // +0x44
    unsigned char           _pad48[0x54 - 0x48];
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>        GlobalMymap;                // +0x54
    std::map<CCharString, bool>        FlagMap;                    // +0x60
    void PrisonEscape();
};
}

void NScript::CQ_SecretPassageScript::PrisonEscape()
{
    while (!Game->IsLevelLoaded("PrisonSecretPassage")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing marker = Game->GetThingWithScriptName("CUTSCENE_MARKER");
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), marker, 2.5f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing mother = Game->GetThingWithScriptName("MotherTorture");
    Game->EntityStopFollowing(mother);
    Game->StopOverrideMusic(false);
    {
        CScriptGameResourceObjectScriptedThingBase hero;
        CScriptGameResourceObjectScriptedThingBase motherObject;
        Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
        Game->StartScriptingEntity(mother, motherObject, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        GlobalMymap["Hero"] = hero;
        GlobalMymap["Mother"] = motherObject;
        {
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterface* game = Game;
            game->PauseAllNonScriptedEntities(true);
            RunCutsceneMacro("CS_JACK_CAPTURES", GlobalMymap, &FlagMap, 0, false, true);
            Game->FadeScreenOut(0.5f, 0.0f, CRGBColour(0, 0, 0, 255));
            game->PauseAllNonScriptedEntities(false);
        }
    }
    std::vector<CScriptThing> followers;
    Game->GetFollowingEntityList(Game->GetHero(), followers);
    PMasterData->HenchmanOverrideState = 2;
    Game->Pause(1.0f);
    for (unsigned int i = 0; i < followers.size(); ++i) {
        if (followers[i].IsAlive())
            Game->RemoveThing(followers[i], false, true);
    }
    mother = Game->GetThingWithScriptName("MotherTorture");
    Game->SetEntityAsRegionFollowing(Game->GetHero(), mother, false);
    Game->RemoveThing(mother, false, true);
    Game->GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_PRISON_ESCAPE", "Q_PrisonEscapeRescueMother", false);
}
