// NScript::CPersonalScript_EmptyScript::CChatter1::Main() -- join the second chatter to a conversation, then repeat the four-step walking route.
// Leaf: ?Main@CChatter1@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Unit: this Main is a part of register_scripts.obj (FableWin.pdb), behind CCinemaMan::Main 0x00EF5FF0 in Fable.exe. VC7.1 writes the shared predicate and
//   handle functions by who comes first (CTraderToEscort::Main 0x00E20600), so this file includes the landed file of 0x00EF5FF0, which includes the one of 0x00E1ED50.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"

namespace NScript {
// The constructor and Main are written in the class header (inline): the debug register_scripts.obj (Ego_r.pdb) has the constructor as a function of its own, FableWin.pdb and Fable.exe have it
//   expanded in Alloc; Main is in the same object.
inline CPersonalScript_EmptyScript::CChatter1::CChatter1(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
    : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
inline void CPersonalScript_EmptyScript::CChatter1::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing marker1=Game.GetThingWithScriptName("ChatPath11");
    CScriptThing marker2=Game.GetThingWithScriptName("ChatPath12");
    CScriptThing marker3=Game.GetThingWithScriptName("ChatPath13");
    SetPredicate(CIsThingAlive(Me)&&CIsThingAlive(marker1)&&CIsThingAlive(marker2)&&CIsThingAlive(marker3));
    Game.NewScriptFrame();
    if(IsActiveThreadTerminating())return _Fail_Val.Return();
    CScriptThing chatter2=Game.GetThingWithScriptName("Chatter2");
    if(chatter2.IsAlive()){
        if(IsActiveThreadTerminating())return _Fail_Val.Return();
        long conversation_index=Game.AddNewConversation(Me,false,false);
        Game.AddPersonToConversation(conversation_index,chatter2);
    }
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if(seh_me.IsValid())seh_me.Release();
    while(!Game.StartScriptingEntity(Me,seh_me,(EScriptAIPriority)4)){
        Game.NewScriptFrame();
        if(IsActiveThreadTerminating())return _Fail_Val.Return();
    }
    if(IsActiveThreadTerminating())return _Fail_Val.Return();
    while(!IsActiveThreadTerminating()){
        seh_me.MoveToThing(marker1,0.0f,(EScriptEntityMoveType)0,true,false,false,true);
        seh_me.MoveToThing(marker2,0.0f,(EScriptEntityMoveType)0,true,false,false,true);
        seh_me.MoveToThing(marker3,0.0f,(EScriptEntityMoveType)0,true,false,false,true);
        seh_me.MoveToThing(marker2,0.0f,(EScriptEntityMoveType)0,true,false,false,true);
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
template CEntityScriptBase* CreateEntity<NScript::CPersonalScript_EmptyScript::CChatter1>(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
}
