// NScript::CPersonalScript_EmptyScript::CStealthGuard::Main() -- the stealth-course guard: find the GameRestart and ReachedGoalRestart markers, guard the thread with "the guard and both markers are alive", run one script frame and, unless the thread is terminating, read the guard's position (the value is unused)
// Leaf: ?Main@CStealthGuard@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF7600, 500 bytes, thiscall, plain `ret` (private virtual, entity vtable slot 1).
// Identity (proven): the row is referenced once, from slot 1 (Main) of the RTTI-less entity vtable 0x012F6238 (0x012F623C),
//   which the landed NScript::CPersonalScript_EmptyScript::CStealthGuard::Alloc 0x00EF2820 stores (site 0x00EF2856); Ego_r.pdb
//   gives CStealthGuard exactly Alloc, Init, GetParentScript and ?Main@CStealthGuard@CPersonalScript_EmptyScript@NScript@@EAEXXZ
//   (private virtual); the vtable follows the "TestTheInventory" literal. Catalog `sub_00ef7600`.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, CScriptThing copy 0x004ABE90, ~CBaseClass
//   0x0099A2E0, operator delete 0x00BFE9BC, CPredicate_And<CIsThingAlive, CIsThingAlive>(const CIsThingAlive&, const
//   CIsThingAlive&) 0x00E24760, CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>(...) 0x00EF5BC0,
//   ~CIsThingAlive 0x00E241B0, CEntityScriptBase::SetPredicate 0x00F35B10 / IsActiveThreadTerminating 0x00F35B30; CScriptThing
//   slot 6 GetPos; CGameScriptInterface slots 7 NewScriptFrame, 72 GetThingWithScriptName (ghidra_out/cgsi_slots_aligned.tsv).
// Data: "GameRestart" 0x012F680C, "ReachedGoalRestart" 0x012F67F8 (paired with retail by relocation, rel.py); vtables
//   CIsThingAlive 0x012C32F0, CPredicate_And<CIsThingAlive, CIsThingAlive> 0x012E1B70, CPredicate_And<CPredicate_And<...>,
//   CIsThingAlive> 0x012F6628, CPredicateBase 0x012C2FF4, CScriptThing 0x01238C8C.
// Layout: Ego_r.pdb CStealthGuard (28 bytes = the landed Alloc's new size): CEntityScriptBase {vptr, Game +4, Me +8},
//   ParentClass +0x14, PMasterData +0x18.
// Shape: the landed CCrate1::Main 0x00EF54A0 model. `(Alive(Me) && Alive(a)) && Alive(b)` builds both CPredicate_And levels
//   through the out-of-line ctors (operands right to left) and runs both inline dtors; `Me.GetPos();` is a discarded virtual
//   call (`mov edx,[edi] ; call [edx+18h]`); the two markers' inline CScriptThing dtors run at the one shared exit. First grade.
// Unit: this Main is a part of register_scripts.obj (FableWin.pdb), behind CCinemaMan::Main 0x00EF5FF0 in Fable.exe. VC7.1 writes the shared predicate and
//   handle functions by who comes first (CTraderToEscort::Main 0x00E20600), so this file includes the landed file of 0x00EF5FF0, which includes the one of 0x00E1ED50.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"

namespace NScript {
// The constructor and Main are written in the class header (inline): the debug register_scripts.obj (Ego_r.pdb) has the constructor as a function of its own, FableWin.pdb and Fable.exe have it
//   expanded in Alloc; Main is in the same object.
inline CPersonalScript_EmptyScript::CStealthGuard::CStealthGuard(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
    : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
inline void CPersonalScript_EmptyScript::CStealthGuard::Main()
{
    CScriptThing gameRestart = Game.GetThingWithScriptName("GameRestart");
    CScriptThing goalRestart = Game.GetThingWithScriptName("ReachedGoalRestart");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(gameRestart) && CIsThingAlive(goalRestart));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Me.GetPos();
}
}   // namespace NScript

// Fidelity: scaffolding, not retail: it stands for Alloc (a row of its own), which constructs the entity, so that the compiler writes its table and its Main here.
//   A template instance, so that no second strong function enters the program.
namespace {
template <class Entity> CEntityScriptBase* CreateEntity(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new Entity(parent, data, me);
}
template CEntityScriptBase* CreateEntity<NScript::CPersonalScript_EmptyScript::CStealthGuard>(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
}
