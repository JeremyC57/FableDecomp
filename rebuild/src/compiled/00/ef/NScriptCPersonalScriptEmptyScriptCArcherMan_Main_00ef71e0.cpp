// NScript::CPersonalScript_EmptyScript::CArcherMan::Main() -- acquire three living walk markers and repeatedly direct the archer through them.
// Leaf: ?Main@CArcherMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// The mains of CCinemaMan and CBanditWalker stand before this one in register_scripts.obj; their unit 0x00EF5FF0 is included.
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
inline void NScript::CPersonalScript_EmptyScript::CArcherMan::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing marker1=Game.GetThingWithScriptName("Walk1");
    CScriptThing marker2=Game.GetThingWithScriptName("Walk2");
    CScriptThing marker3=Game.GetThingWithScriptName("Walk3");
    SetPredicate(CIsThingAlive(Me)&&CIsThingAlive(marker1)&&CIsThingAlive(marker2)&&CIsThingAlive(marker3));
    Game.NewScriptFrame();
    if(IsActiveThreadTerminating())return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if(seh_me.IsValid())seh_me.Release();
    while(!Game.StartScriptingEntity(Me,seh_me,SCRIPT_AI_PRIORITY_HIGHEST)){
        Game.NewScriptFrame();
        if(IsActiveThreadTerminating())return _Fail_Val.Return();
    }
    if(IsActiveThreadTerminating())return _Fail_Val.Return();
    while(!IsActiveThreadTerminating()){
        seh_me.MoveToThing(marker1,0.0f,ENTITY_MOVE_WALK,true,true,false,true);
        seh_me.MoveToThing(marker2,0.0f,ENTITY_MOVE_WALK,true,true,false,true);
        seh_me.MoveToThing(marker3,0.0f,ENTITY_MOVE_WALK,true,true,false,true);
        Game.NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Retail's Alloc of the class creates the entity and so reaches its class table.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CArcherMan& other) { return new NScript::CPersonalScript_EmptyScript::CArcherMan(other); }
}
