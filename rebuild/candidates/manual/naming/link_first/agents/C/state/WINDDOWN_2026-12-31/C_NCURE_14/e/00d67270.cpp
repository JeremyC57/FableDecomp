// CQ_GuildTrainingWoodsMeleeScript::CScorpionHome::Main() -- show the beetle counter and start a 5-second nag timer; while the parent's scorpions are alive: if the hero is not carrying the training stick when the timer runs out, have him say the stick reminder and re-arm the timer for 8 seconds; count the live guild scorpions, update the counter, and whenever fewer than three are about either finish (none alive and none left to spawn: scorpions gone, master data flag set) or spawn another stag beetle at the spawn point furthest from the hero; finally remove the counter
// Leaf: ?Main@CScorpionHome@CQ_GuildTrainingWoodsMeleeScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D67270, 1224 bytes (int3 padded to 1232).
// Callees: CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30 (manifest "CCreatureAction_TrollWhackGroundBase::Initialise" is
//   propagated), CCharString 0x0099EBF0 / ~ 0x0099EAE0, __ftol2 0x00BFEA70, CCountedPointer<CScriptThing>::operator=
//   0x00704580, ~vector<CScriptThing> 0x008AC970 (IsDone exit; inline copy with free 0x00BFEA14 at the loop end);
//   CScriptThing::GetPos / SetToKillOnLevelUnload inlined (imp slots 6, 70); pGlobalScriptDef 0x0143E90C
//   (GUI_MeleeBeetles +0xF10); pDSTGame 0x0143E8F8 timer slots 87..90, zero vector 0x0143E8E0; Game slots 7, 70, 75, 78, 91, 194, 321, 327, 335, 338, 364, 366, 465.
// Layout: entity-script base {vptr, Game +4, CScriptThing Me +8}; Ego_r.pdb CScorpionHome ParentClass +0x14,
//   PMasterData +0x18, ScorpionsLeft +0x1c; parent CQ_GuildTrainingWoodsMeleeScript (PDB - 0x14) ScorpionsAlive +0x4b;
//   CQ_SunnyvaleMasterData ScorpionsDestroyed +0x9c.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there, and CScorpionHome is nested in it as Ego_r.pdb spells it
//   (?Main@CScorpionHome@CQ_GuildTrainingWoodsMeleeScript@NScript@@EAEXXZ, a private virtual; FableWin ?OnPredicateFail@/?GetParentScript@ the same) (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING                       // agentNF60: was a local CWideString stand-in (ctor 0x0099B6B0, dtor 0x0099B510)
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
// CCountedPointer and CScriptThing are the shared classes; operator= 0x00704580 is called. This row expands two of the virtual functions of CScriptThing.
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "engine/CScriptThing.h"
inline const C3DVector& CScriptThing::GetPos() const             // text of 0x004AA980
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return NullCoord;
    return imp->GetPos();
}
inline void CScriptThing::SetToKillOnLevelUnload(bool kill)      // text of 0x004AB0C0
{
    CScriptThing* imp = PImp.Data;
    if (imp)
        imp->SetToKillOnLevelUnload(kill);
}
// agentNF60: std::vector is the shared STLport 4.6 vector (stlport/fable_containers.h; was a local namespace-std stand-in).
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CTimer.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_GUILDTRAININGWOODSMELEESCRIPT_SCORPIONHOME
#include "engine/CQ_GuildTrainingWoodsMeleeScript.h"

void NScript::CQ_GuildTrainingWoodsMeleeScript::CScorpionHome::Main()
{
    long counter = Game->AddQuestInfoCounter("HUD_BEETLE_ICON", (long)pGlobalScriptDef->GUI_MeleeBeetles, 1.0f);
    Game->DisplayQuestInfo(true);
    CTimer nagTimer;
    nagTimer = 5;
    while (ParentClass->ScorpionsAlive) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (!Game->IsPlayerCarryingItemOfType("OBJECT_HERO_STICK") && nagTimer.GetTime() <= 0) {
            if (IsActiveThreadTerminating())
                return;
            long conversation = Game->AddNewConversation(Game->GetHero(), false, false);
            Game->AddLineToConversation(conversation, "TEXT_QST_028_GUILDMASTER_PREMELEE_STICK_REPEAT", false, Game->GetHero(), Game->GetHero());
            nagTimer = 8;
        }
        std::vector<CScriptThing> scorpions;
        Game->GetAllThingsWithScriptName("GuildScorpions", scorpions);
        Game->UpdateQuestInfoCounter(counter, (long)(pGlobalScriptDef->GUI_MeleeBeetles - ScorpionsLeft - scorpions.size()), -1);
        if (scorpions.size() < 3) {
            if (IsActiveThreadTerminating())
                return;
            if (scorpions.size() == 0 && ScorpionsLeft == 0) {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass->ScorpionsAlive = false;
                PMasterData->ScorpionsDestroyed = true;
            } else if (ScorpionsLeft > 0) {
                if (IsActiveThreadTerminating())
                    return;
                CScriptThing spawn = Game->GetFurthestWithScriptName(Game->GetHero(), "ScorpionSpawn");
                spawn = Game->CreateCreature("CREATURE_GUILD_STAG_BEETLE", spawn.GetPos(), "GuildScorpions", false);
                spawn.SetToKillOnLevelUnload(false);
                Game->EntityAttachToScript(spawn, "Q_GuildTrainingWoodsMelee");
                --ScorpionsLeft;
            }
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveQuestInfoElement(counter);
    Game->DisplayQuestInfo(false);
}