// NScript::CBenTestScriptsScript::CBalvMarker::Main() -- spooky balverine marker: hold an alive filter over Me; each round create "CREATURE_BALVERINE_01" (script name "SpookyBalv") at the marker, take it under scripted control (priority 4), wait until the marker is on screen, play its "ATTACK_THEN_JUMP_INTO_SKY" combat animation, wait for it to finish, remove the creature, then wait until the marker is off screen again
// Leaf: ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFEB60, 751 bytes (752 with padding); entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor 0x004ABE90 / ~CScriptThing 0x004AA840 (out-of-line copy) / ~CBaseClass 0x0099A2E0,
//   ~CIsThingAlive 0x00E241B0 (out of line in this module, filter vtable 0x012C32F0), CEntityScriptBase::SetPredicate
//   0x00F35B10 / IsActiveThreadTerminating 0x00F35B30, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   CBaseObject ctor 0x0099A380 / dtor 0x0099A430, handle (vtable 0x0127094C) PlayCombatAnimation 0x007E73E0,
//   IsPerformingScriptTask 0x007E7450, out-of-line dtor 0x007E74D0, operator delete 0x00BFE9BC;
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity (result dropped), 91 CreateCreature,
//   108 RemoveThing, 421 IsCameraPosOnScreen; CScriptThing slot 6 GetPos.
//   Literals "SpookyBalv" 0x012F6F68, "CREATURE_BALVERINE_01" 0x012DFD08, "ATTACK_THEN_JUMP_INTO_SKY" 0x013AC86C.
// Layout: Ego_r.pdb CBalvMarker (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the inline-once destructor band (landed 0x00EDD060 idiom): retail expands both locals' destructors at the first-loop
//   return only and calls the out-of-line copies (0x007E74D0, 0x004AA840) elsewhere, so the locals are destructor-less
//   views and every exit destroys them by hand: __forceinline bodies at the first return, the out-of-line calls elsewhere.
// Naming wave 35: identity reg 00efe5c6 "BalvMarker" in 00efe4b0; Alloc 00efea80; vtable 012f6f4c slot 1; PDB ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@; refs=1; was under-qualified CBalvMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBalvMarker@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CBENTESTSCRIPTSSCRIPT_BALVMARKER
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CBenTestScriptsScript.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* thing = PImp.operator->(); if (!thing) return NullCoord; return thing->GetPos(); }   // 0x004AA980
class NScript::CBenTestScriptsScript::CBalvMarker : public CEntityScriptBase {
protected:
    CBenTestScriptsScript& ParentClass;                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CBenTestScriptsScript::CBalvMarker::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    for (; !IsActiveThreadTerminating(); Game->NewScriptFrame()) {
            CScriptThing balv = Game->CreateCreature("CREATURE_BALVERINE_01", Me.GetPos(), "SpookyBalv", false);
            CScriptGameResourceObjectScriptedThingBase scripted;
            Game->StartScriptingEntity(balv, scripted, SCRIPT_AI_PRIORITY_HIGHEST);
            while (!Game->IsCameraPosOnScreen(Me.GetPos())) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                return;
            }
            scripted.PlayCombatAnimation("ATTACK_THEN_JUMP_INTO_SKY", true, false, false, true, false, false);
            while (scripted.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                return;
            }
            Game->RemoveThing(balv, false, true);
            while (Game->IsCameraPosOnScreen(Me.GetPos())) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                return;
            }
    }
}