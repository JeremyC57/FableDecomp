// NScript::CPersonalScript_EmptyScript::CVillager::Main() -- the empty personal script's "Villager": under "Me, Crate and CrateHomeTarget are alive" take Me under scripted control, then whenever the crate is near home and carried by nobody, pick it up, and if Me carries it walk it to CrateHomeTarget, drop it and unsheathe
// Leaf: ?Main@CVillager@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF8D30, 1013 bytes, thiscall, plain `ret` (ends 0x00EF9124).
// Identity: slot 1 of the entity-script vtable 0x012F6518, stored by the landed CVillager::Alloc 0x00EF48A0 (slot 3 = the landed
//   CVillager::Init 0x00EF49A0, which fills Crate); Ego_r.pdb ?Main@CVillager@CPersonalScript_EmptyScript@NScript@@EAEXXZ
//   (private virtual, the sibling spelling of the landed CUndeadFellow::Main 0x00EF87D0).
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, CScriptThing copy 0x004ABE90 / ~ 0x004AA840, ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC, CPredicate_And ctors 0x00E24760 / 0x00EF5BC0, ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, CScriptGameResourceObjectScriptedThingBase IsValid
//   0x00CD23B9 / Release 0x00CD2770 / MoveToThing 0x007E7300 / MoveToAndPickUpGenericBox 0x007E7420 / DropGenericBox 0x007E7430 /
//   UnsheatheWeapons 0x007E7440 / IsPerformingScriptTask 0x007E7450 / implicit dtor 0x007E74D0, IsDistanceBetweenThingsOver
//   0x00CBE3EA; CGameScriptInterfaceBase slots 7, 8 StartScriptingEntity, 72; CScriptThing slots 1 GetName, 63 IsBeingCarriedBy.
//   Literal "CrateHomeTarget" 0x012F68C0, "" 0x0122D70E.
// Shape: the landed CUndeadFellow::Main model over the shared engine/CIsThingAlive.h / CPredicateBase.h / CEntityScriptBase.h
//   headers, without its inline_depth regions: with
//   engine/CScriptThing.h and a plain inline dtor VC7.1 itself expands ~CScriptThing at the first return only and calls
//   0x004AA840 at every later exit. The crate test is an early `continue` (retail materialises `!Over || Carried("")` into bl
//   and jumps to the shared NewScriptFrame); the positive `&&` form inverts the byte and reshuffles registers (85 lines).
// Unit: this Main is a part of register_scripts.obj (FableWin.pdb), behind CCinemaMan::Main 0x00EF5FF0 in Fable.exe. VC7.1 writes the shared predicate and
//   handle functions by who comes first (CTraderToEscort::Main 0x00E20600), so this file includes the landed file of 0x00EF5FF0, which includes the one of 0x00E1ED50.
#define FABLE_RETAIL_VILLAGER_ORIGINAL_MEMBERS
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"

namespace NScript {
// The constructor and Main are written in the class header (inline): the debug register_scripts.obj (Ego_r.pdb) has the constructor as a function of its own, FableWin.pdb and Fable.exe have it
//   expanded in Alloc; Main is in the same object.
inline CPersonalScript_EmptyScript::CVillager::CVillager(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
    : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
inline void CPersonalScript_EmptyScript::CVillager::Main()
{
    CScriptThing home = Game.GetThingWithScriptName("CrateHomeTarget");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(Crate) && CIsThingAlive(home));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase object;
    if (object.IsValid())
        object.Release();
    while (!Game.StartScriptingEntity(Me, object, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!IsActiveThreadTerminating()) {
        if (!IsDistanceBetweenThingsOver(Crate, home, 10.0f) || Crate.IsBeingCarriedBy("")) {
            Game.NewScriptFrame();
            continue;
        }
        if (IsActiveThreadTerminating())
            return;
        object.MoveToAndPickUpGenericBox(Crate, (EScriptEntityMoveType)1, false);
        while (object.IsPerformingScriptTask()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (Crate.IsBeingCarriedBy(Me.GetName())) {
            if (IsActiveThreadTerminating())
                return;
            object.MoveToThing(home, 0.0f, (EScriptEntityMoveType)1, true, true, false, true);
            object.DropGenericBox();
            while (object.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            object.UnsheatheWeapons();
            while (object.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
        Game.NewScriptFrame();
    }
}
}   // namespace NScript

// Fidelity: scaffolding, not retail: it stands for Alloc (a row of its own), which constructs the entity, so that the compiler writes its table and its Main here.
//   A template instance, so that no second strong function enters the program.
namespace {
template <class Entity> CEntityScriptBase* CreateEntity(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new Entity(parent, data, me);
}
template CEntityScriptBase* CreateEntity<NScript::CPersonalScript_EmptyScript::CVillager>(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
}
