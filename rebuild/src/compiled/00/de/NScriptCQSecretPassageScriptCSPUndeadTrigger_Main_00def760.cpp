// NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::Main() -- the secret-passage undead trigger: spawn the parent quest's SwitchDoorsOnAndOff once, wait until the hero is within 2.5 units of Me, then turn every "SP_UndeadSpawnPoint<data>" marker into an undead soldier that hunts the hero (a "BlockADoor" marker also blocks the doors), wait until all of them are dead, unblock the doors and remove Me
// Leaf: ?Main@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountBlock (= CCPPointerInfo) members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DEF760, length 944 bytes, plain `ret`.
// Callees: IsActiveThreadTerminating 0x00F35B30; operator new 0x00BFEA1A; CCharString(const char*, long) 0x0099EBF0 /
// ~CCharString 0x0099EAE0, operator+(const CCharString&, const CCharString&) 0x0099F570 and operator+(const char*, const
// CCharString&) 0x0099F690 (both __fastcall); CSpawnedFuncBase 0x00CDD450 (CSpawnedFunc vtable 0x012DDC54),
// CScriptBase::AddSpawnedFunction 0x00CB7E50, CQ_SecretPassageScript::SwitchDoorsOnAndOff 0x00DEFB10;
// IsDistanceBetweenThingsUnder 0x00CBE2FF / AreAllThingsInVectorDead 0x00CBED00 (__fastcall); ~CScriptThing
// 0x004AA840, CScriptThing::operator= 0x008AB980 (inline at its first use, out of line at the second), operator
// delete 0x00BFE9BC, CBasicString<char>::Compare 0x00411570 (the inlined CCharString == "BlockADoor"); CScriptThing slots
// 3 GetDataString, 6 GetPos; CGameScriptInterface slots 7 NewScriptFrame, 70 GetHero, 75 GetAllThingsWithScriptName,
// 91 CreateCreature, 108 RemoveThing, 451 GiveThingBestEnemyTarget.
// Literals "SwitchDoorsOnAndOff" 0x012DDF78, "ParentClass." 0x012C9934, "" 0x0122D70E, "SP_UndeadSpawnPoint"
// 0x012DDF64, "EnemySeekingHero" 0x012DDD98, "CREATURE_OK_UNDEAD_SOLDIER_SWORD" 0x0127D594, "BlockADoor" 0x012DDF58.
// Layout: Ego_r.pdb CSP_UndeadTrigger: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18,
// UndeadVec +0x1c (12-byte STLport vector in retail), TempCreature +0x28. CQ_SecretPassageScript is retail = PDB - 0x14:
// DoorsBlocked +0x4c, DoorsBeingDone +0x4d.
// Shape: CScriptThing::operator= and its CCountedPointer::operator= are __forceinline (the counted-pointer assignment
// caches the source Data/Info first, as the out-of-line 0x008AB980 body does); the second use, `UndeadVec[i] =
// TempCreature`, binds the element to a reference first and assigns under `#pragma inline_depth(0)` so only operator=
// stays out of line; the spawned function is the CUndeadRisingZombieAttacker::OnPredicateFail 0x00E0DE90 new-expression.
// Naming wave 35: identity Anniversary wave 2026-11-04 (high): vtable 0x012DDF3C slot 1; Anniversary RTTI NScript::CQ_SecretPassageScript::CSP_UndeadTrigger (string-literal match, validated 257/258); PDB name set has the Main member of NScript::CQ_SecretPassageScript::CSP_UndeadTrigger; slot layout from named TLC siblings; function referenced by this vtable only (2026-11-04_anniversary/labels_high.tsv); PDB ?Main@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CSP_UndeadTrigger@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
CCharString __fastcall operator+(const char* left, const CCharString& right);          // 0x0099F690
#include "engine/C3DVector.h"
void operator delete(void* p);                         // 0x00BFE9BC
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
#include "stlport/fable_containers.h"
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER
#include "engine/NScript_CQ_SecretPassageScript.h"
using NScript::CQ_SecretPassageScript;

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00CBED00 ?AreAllThingsInVectorDead@@YI_NABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z (was ?AreAllThingsInVectorDead@@YI_NABUCScriptThingVector@@@Z)
bool __fastcall AreAllThingsInVectorDead(std::vector<CScriptThing, std::allocator<CScriptThing> > const&);
void NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::Main()
{
    if (!ParentClass->DoorsBeingDone) {
        if (IsActiveThreadTerminating())
            return;
        ParentClass->AddSpawnedFunction(new CSpawnedFunc<CQ_SecretPassageScript>(CCharString("ParentClass.") + CCharString("SwitchDoorsOnAndOff"), 0, ParentClass, &CQ_SecretPassageScript::SwitchDoorsOnAndOff), CCharString(""));
        ParentClass->DoorsBeingDone = true;
    }
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 2.5f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CCharString spawnPointName = "SP_UndeadSpawnPoint" + Me.GetDataString();
    Game->GetAllThingsWithScriptName(spawnPointName, UndeadVec);
    for (unsigned int i = 0; i < UndeadVec.size(); ++i) {
        if (IsActiveThreadTerminating())
            return;
        TempCreature = Game->CreateCreature("CREATURE_OK_UNDEAD_SOLDIER_SWORD", UndeadVec[i].GetPos(), "EnemySeekingHero", true);
        Game->GiveThingBestEnemyTarget(TempCreature, Game->GetHero());
        if (UndeadVec[i].GetDataString() == "BlockADoor") {
            if (IsActiveThreadTerminating())
                return;
            ParentClass->DoorsBlocked = true;
        }
        CScriptThing& undead = UndeadVec[i];
#pragma inline_depth(0)
        undead = TempCreature;
#pragma inline_depth()
    }
    if (IsActiveThreadTerminating())
        return;
    while (!AreAllThingsInVectorDead(UndeadVec)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    ParentClass->DoorsBlocked = false;
    Game->RemoveThing(Me, false, true);
}
