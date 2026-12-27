// CV_GhostGrannyNecklaceScript::CreateBandit() -- wait until the hero knows about the necklace, switch off the GreatwoodLake creature generators, then each frame until the hero holds the necklace: when Greatwood_3 is loaded, the bandit is not killed and no live GhostGrannyBandit exists, create a bandit lieutenant at GhostGrannyBanditSpawn, attach it to the quest, spawn CheckBanditDead on it and wait for Greatwood_3 to unload; finally switch the generators back on
// Leaf: ?CreateBandit@CV_GhostGrannyNecklaceScript@NScript@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E8CB40, 0x3fc bytes, plain `ret`.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940, operator new 0x00BFEA1A,
//   CSpawnedFuncBase 0x00CDD450 (CSpawnedFunc1<CV_GhostGrannyNecklaceScript, CScriptThing> vtable 0x012EBC50, 0x48 bytes,
//   CheckBanditDead 0x00E8CF40), AddSpawnedFunction 0x00CB7E50, CScriptThing copy 0x004ABE90 / ~ 0x004AA840 (out of line),
//   CScriptThing virtual slots 6 GetPosition, 75 IsAlive; Game slots 7, 11 IsLevelLoaded, 70 GetHero,
//   72 GetThingWithScriptName, 91 CreateCreature, 184 IsObjectInThingsPossession, 465 EntityAttachToScript,
//   558 SetCreatureGeneratorsEnabled, 655 GetActiveQuestName.
// Shape: the outer wait is `while (!IsActiveThreadTerminating())` (entry check + bottom check, aligned loop head) with
//   the necklace test first and the post-loop statements inside its branch.
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, HeroKnowsAboutNecklace +0x49, BanditKilled +0x4b.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is the one of engine/CV_GhostGrannyNecklaceScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/C3DVector.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CV_GhostGrannyNecklaceScript.h"
using NScript::CV_GhostGrannyNecklaceScript;

void NScript::CV_GhostGrannyNecklaceScript::CreateBandit()
{
    while (!HeroKnowsAboutNecklace) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetCreatureGeneratorsEnabled("GreatwoodLake", false);
    while (!IsActiveThreadTerminating()) {
        if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
            if (IsActiveThreadTerminating())
                return;
            if (IsActiveThreadTerminating())
                return;
            Game->SetCreatureGeneratorsEnabled("GreatwoodLake", true);
            return;
        }
        if (Game->IsLevelLoaded("Greatwood_3") && BanditKilled != true && !Game->GetThingWithScriptName("GhostGrannyBandit").IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing bandit = Game->CreateCreature("CREATURE_BANDIT_LIEUTENANT", Game->GetThingWithScriptName("GhostGrannyBanditSpawn").GetPos(), "GhostGrannyBandit", false);
            Game->EntityAttachToScript(bandit, Game->GetActiveQuestName());
            AddSpawnedFunction(new CSpawnedFunc1<CV_GhostGrannyNecklaceScript, CScriptThing>("CheckBanditDead", 0, this, &NScript::CV_GhostGrannyNecklaceScript::CheckBanditDead, bandit), CCharString(""));
            while (!!Game->IsLevelLoaded("Greatwood_3")) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
        Game->NewScriptFrame();
    }
}
