import sys,glob,os; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/gen')
from g3 import *
for f in glob.glob(R+'var/*'): os.remove(f)
W='while (!Game.StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {\n    Game.NewScriptFrame();\n    '+T+'}\n'+T
B='TRetVoid _Fail_Val;\nSetPredicate(CIsThingAlive(Me));\nGame.NewScriptFrame();\n'+T+'CScriptGameResourceObjectScriptedThingBase handle;\nif (handle.IsValid()) handle.Release();\n'+W+'''bool done = false;
long range = pGlobalScriptDef->TE_BalverineTimeToGoDistance;
while (!done) {
    Game.NewScriptFrame();
    '''+T+'''    if (!handle.IsPerformingScriptTask()) {
        '''+T+'''        handle.PlayLoopingAnimation("ST_MUNCH", -1, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
    }
    if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), (float)range)) {
        '''+T+'''        handle.ClearAllActionsIncludingLoopingAnimations();
        done = true;
    }
    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
        '''+T+'''        done = true;
    }
    if (ParentClass.MissionFailed) {
        '''+T+'''        break;
    }
}
'''+T+'''ParentClass.InfectedTraderCanGetUp = true;
handle.PlayCombatAnimation("LEAP_STRAIGHT_UP", true, false, false, true, false, false);
while (handle.IsPerformingScriptTask()) {
    Game.NewScriptFrame();
    '''+T+'''}
'''+T+'''Game.RemoveThing(Me, false, true);
'''
body=fn('CQ_TraderEscortScript::CInfectedBalverine::Main',B)
decl='bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF\nnamespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748\n'
c='inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }\n'
d='inline NScript::CIsThingAlive::~CIsThingAlive() { }\n'; q=lambda x: '#pragma inline_depth(1)\n'+x+'#pragma inline_depth()\n'
P={'b':c+d,'d':q(c)+d,'g':q(c)+q(d),'h':q(c+d),'n':q(c)+q(d).replace('(1)','(0)').replace('inline NS','FABLE_FORCEINLINE NS'),'m':q(c)+q(d).replace('inline NS','FABLE_FORCEINLINE NS'),'a':c,'c':'#pragma inline_depth(1)\n'+c+'#pragma inline_depth()\n'}
for h,p,cc in itertools.product('oi','bdghnm','0'):
    pre=D(*BASE,HT,'SCRIPT_MOVE_ENUM','CPREDICATEBASE_NOVTABLE',*((STB+'OUTOFLINE_DTOR',) if h=='o' else ()),*MOV)+I('fable_string.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CScriptGameResourceObjectScriptedThingBase.h','stlport/fable_map.h','engine/CEntityScriptBase.h','engine/CQ_TraderEscortScript.h','engine/CIsThingAlive.h','engine/EHeroAbility.h','engine/fable_script_def_global.h',*INC1,*RET)+(CPY if cc=='1' else '')+P[p]+decl
    var('00e02950',h+p+cc,pre,body,'')
