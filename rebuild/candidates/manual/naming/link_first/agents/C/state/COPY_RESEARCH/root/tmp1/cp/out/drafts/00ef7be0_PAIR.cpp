// NScript::CPersonalScript_EmptyScript::CChatter1::Main() -- join the second chatter to a conversation, then repeat the four-step walking route.
// Leaf: ?Main@CChatter1@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// The mains of CCinemaMan and CBanditWalker stand before this one in register_scripts.obj; their unit 0x00EF5FF0 is included.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
inline void NScript::CPersonalScript_EmptyScript::CChatter1::Main()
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

// Fidelity: scaffolding, not retail. Retail's Alloc of the class creates the entity and so reaches its class table.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CChatter1& other) { return new NScript::CPersonalScript_EmptyScript::CChatter1(other); }
}
