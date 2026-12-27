import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/gen')
from lib import *; from g2 import var; import itertools
q=R+'inc/engine/CQ_AmbushTradersScript.h'; t=open(q).read()
if 'SENTRY_CLASS' not in t:
    def cls(sw,n,sz,alloc,main,gps,persist,init,extra,vt,fail):
        return '''#if defined(%s) && defined(FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN)
// Retail opt-in (row %s): the nested entity script %s (Ego_r.pdb: %d bytes%s), class table %s. Names: Ego_r.pdb and FableWin.pdb,
// the virtual functions private.
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_AmbushTradersScript::%s : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AmbushTradersScript&, CScriptDataBase*, const CScriptThing&); // %s
    virtual CScriptBase* GetParentScript() const;                        // %s
private:
    virtual void Main();                                                 // %s
    virtual void Init();                                                 // %s
    virtual void OnPersist(CPersistContext&);                            // %s
%sprotected:
    CQ_AmbushTradersScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
%s};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_AmbushTradersScript::%s)==0x%x);
#endif
'''%(sw,main,n,sz,', the last member SentrySeenSpy' if extra else '',vt,n,alloc,gps,main,init,persist,('    virtual void OnPredicateFail();                                      // %s\n'%fail if fail else ''),extra,n,sz)
    add=cls('FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_SENTRY_CLASS','CAT_Sentry',32,'0x00F04510','0x00F045E0','0x00F045B0','0x00F0A930','0x00F08E90','private:\n    bool SentrySeenSpy;                                                  // +0x1c\n','0x012F7E30','')
    add+=cls('FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_PHASE3GUARD_CLASS','CAT_Phase3Guard',28,'0x00F050E0','0x00F051D0','0x00F05180','0x00F05190','0x00F09530','','0x012F7E68','0x00F051A0')
    i=t.rindex('#endif'); t=t[:i]+add+t[i:]; open(q,'w').write(t)
q=R+'inc/engine/CShowTargetedThingHealthScript.h'; t=open(q).read()
if 'ShowTargetedThingsHealth' not in t:
    a='    virtual void Main();                                    // slot 2  0x00EFF8A0\n'; assert t.count(a)==1
    open(q,'w').write(t.replace(a,a+'    void ShowTargetedThingsHealth();                        // 0x00EFF930 (the script\'s thread; both PDBs)\n'))
open(R+'inc/engine/CPersonalScript_AardvarkScript.h','w').write('''#ifndef FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
#define FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
// NScript::CPersonalScript_AardvarkScript, the script "PersonalScript_Aardvark". Layout: Ego_r.pdb (96 bytes) less the 0x14 by which retail's
// CScriptBase is smaller = 0x4C, the size the landed Alloc 0x00EFC8D0 asks for; its one member is ScriptVar. Class table 0x012F6CA8.
// Methods: Ego_r.pdb and FableWin.pdb.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CPersonalScript_AardvarkScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CPersonalScript_AardvarkScript(CScriptDataBase*, CGameScriptInterfaceBase&);                      // 0x00EFC4C0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00EFC8D0
    virtual void RegisterMain();                            // slot 1  0x00EFC7E0
    virtual void Main();                                    // slot 2  0x00EFC500
    virtual void Init();                                    // slot 3  0x00EFC4F0
    virtual void OnPersist(CPersistContext&);               // slot 4  0x00EFC8A0
    long ScriptVar;                                         // +0x48
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CPersonalScript_AardvarkScript) == 0x4C);
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
''')
HT='HAUNTED_THING_MEMBERS_PASS31'
OVER='bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE32F\n'
FADE='void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing& thing, float seconds, bool killAfterFade, bool killPersistent);   // 0x00CBE716\n'
CPY='inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }\n'
CPYF='FABLE_FORCEINLINE CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }\n'
fn=lambda n,b,a='': 'void NScript::%s(%s)\n{\n%s}\n'%(n,a,ind(4,b))
PRED='SetPredicate(CIsThingAlive(Me));\nGame.NewScriptFrame();\n'+T
Q={}
Q['00f14770']=(('engine/CQ_ArenaScript.h',),(),'',fn('CQ_ArenaScript::CCham::Main','TRetVoid _Fail_Val;\n'+H+' seh_me;\nGame.EntityUnsetAsOpinionSource(Me, false);\nGame.EntitySetInFaction(Me, "FACTION_HERO");\nGame.EntitySetAsKillable(Me, false, false);\nGame.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);\n'+wait('!ParentClass.ChamLeaving')+take('seh_me','Me')+'seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardingDoorMarkerLeft").GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);\n'+wait('seh_me.IsPerformingScriptTask()')+'Game.RemoveThing(Me, false, true);\n'),0)
Q['00efc500']=(('engine/CPersonalScript_AardvarkScript.h',),(),'',fn('CPersonalScript_AardvarkScript::Main','TRetVoid _Fail_Val;\nCScriptThing demon = Game.GetThingWithScriptName("DEMON");\n'+H+' seh_demon;\n'+wait('!Game.StartScriptingEntity(demon, seh_demon, (EScriptAIPriority)4)')+'{\n'+ind(4,MOVIE+'Game.Pause(1.0f);\nif (Game.GetHealth(seh_demon.GetScriptThing()) > 0.0f) {\n    seh_demon.Speak(Game.GetHero(), "Smack my bitch up", GROUP_SELECT_NONE, false, true, false);\n'+ind(4,wait('seh_demon.IsPerformingScriptTask()'))+'}\nGame.Pause(2.0f);\n')+'}\nseh_demon.Release();\n'),1)
Q['00ef3f00']=(('engine/CPersonalScript_EmptyScript.h','engine/CIsThingConscious.h','engine/fable_script_text.h'),('CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES',),'inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }\n',fn('CPersonalScript_EmptyScript::CLeader::Main','TRetVoid _Fail_Val;\n'+PRED.replace('Alive','Conscious')+'long marker = 1;\nwhile (!IsActiveThreadTerminating()) {\n    {\n'+ind(8,'CScriptThing target = Game.GetThingWithScriptName("Marker" + GFIntToCharString(marker));\n'+H+' seh_me;\n'+take('seh_me','Me')+'seh_me.MoveToThing(target, 0.5f, ENTITY_MOVE_WALK, true, true, false, true);\nGame.Pause(5.0f);\nif (++marker > 6) marker = 1;\n')+'    }\n    Game.NewScriptFrame();\n}\n'),0)
def kids(X,x):
    s='ParentClass.seh_%s'%X
    b='TRetVoid _Fail_Val;\n'+PRED+'Game.SetThingPersistent(Me, true);\nif (PMasterData->PostSavePosition > 900) {\n    '+T+'    Game.RemoveThing(Me, false, true);\n}\nGame.EntitySetAsUseMovementInActions(Me, false);\nGame.SetIsPushableByHero(Me, false);\n'+take(s,'Me')
    b+='CScriptThing thunder = Game.GetThingWithScriptName("TH_Thunder");\nGame.EntityTeleportToThing(Me, Game.GetThingWithScriptName("TH_Thunder%sMarker2"), false);\nGame.EntityForceToLookAtThing(Me, thunder);\nGame.SetLookForFiniteTime(Me, false);\nwhile (!ParentClass.ThunderSceneStarted) {\n    Game.NewScriptFrame();\n    '%X+T+'    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {\n'
    b+=ind(8,T+'ParentClass.ThunderKidsTalking = true;\n'+MOVIE+'if (Game.GetHealth(%s.GetScriptThing()) > 0.0f) {\n    %s.Speak(Game.GetHero(), "TEXT_QST_B14_THUNDER_%sCHAT", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);\n'%(s,s,X.upper())+ind(4,wait(s+'.IsPerformingScriptTask()'))+'}\nGame.EntitySetFacingAngleTowardsThing(Me, thunder, false);\nParentClass.ThunderKidsTalking = false;\n')+'    }\n}\n'+T+wait('!ParentClass.ThunderSceneDone')
    b+=s+'.MoveToThing(Game.GetThingWithScriptName("MK_TH_EXIT"), 1.0f, ENTITY_MOVE_RUN, false, true, false, true);\nwhile (true) {\n    if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), 10.0f) && !Game.IsCameraPosOnScreen(Me.GetPos())) {\n        '+T+'        Game.RemoveThing(Me, false, true);\n        return _Fail_Val.Return();\n    }\n    Game.NewScriptFrame();\n    '+T+'}\n'
    return fn('CV_TravellingHeroesScript::CTH_Thunder%s::Main'%X,b)
TH=('stlport/fable_map.h','engine/CV_TravellingHeroesScript.h','engine/CQ_SunnyvaleMasterData.h','engine/CIsThingAlive.h')
Q['00edf3a0']=(TH,('EMPTY_SCRIPT_ALIVE_CTOR_PASS31','STLP_MAP'),OVER,kids('Boy','boy'),2)
Q['00edfa00']=(TH,('EMPTY_SCRIPT_ALIVE_CTOR_PASS31','STLP_MAP'),OVER,kids('Girl','girl'),2)
SPYEX='CScriptThing exitPoint = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");\nif (exitPoint.IsAlive()) {\n'+ind(4,T+'if (seh_me.IsValid()) {\n    '+T+'    seh_me.MoveToPosition(exitPoint.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);\n}\n'+wait('!IsDistanceBetweenThingsUnder(Me, exitPoint, 2.0f)')+'FadeOutAndKillEntity(Me, 1.0f, true, true);\n')+'}\n'
AM=('engine/C3DVector.h','stlport/fable_map.h','engine/CQ_AmbushTradersScript.h','engine/fable_script_def_global.h','engine/CIsThingAlive.h')
P='ParentClass.'
Q['00f051d0']=(AM,('CQ_AMBUSHTRADERSSCRIPT_MAIN','CQ_AMBUSHTRADERSSCRIPT_PHASE3GUARD_CLASS','EMPTY_SCRIPT_ALIVE_CTOR_PASS31','STLP_MAP'),DIST+FADE,fn('CQ_AmbushTradersScript::CAT_Phase3Guard::Main','TRetVoid _Fail_Val;\n'+PRED+H+' seh_me;\nGame.SetWanderCentrePoint(Me, Me.GetPos());\nGame.SetWanderMinDistance(Me, 0.0f);\nGame.SetWanderMaxDistance(Me, pGlobalScriptDef->AmbushTradersPhase2GuardWanderDistance);\nGame.SetScriptingStateGroup(Me, (EScriptingStateGroups)4);\nCScriptThing spy = Game.GetThingWithScriptName("AT_ConvoySpy");\nfor (unsigned long i = 0; i < ParentClass.AllBandits.size(); ++i) {\n    if (ParentClass.AllBandits[i].IsAlive() && spy.IsAlive()) {\n        '+T+'        Game.EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[i]);\n        Game.EntitySetThingAsAllyOfThing(ParentClass.AllBandits[i], spy);\n    }\n}\nif (spy.IsAlive()) {\n    '+T+'    Game.EntitySetThingAsEnemyOfThing(Me, spy);\n    Game.EntitySetThingAsEnemyOfThing(spy, Me);\n}\nGame.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());\nGame.EntitySetThingAsEnemyOfThing(Game.GetHero(), Me);\nGame.MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");\n'+wait('!ParentClass.QuestFailed && !ParentClass.QuestFinished')+take('seh_me','Me')+SPYEX+'while (true) {\n    Game.NewScriptFrame();\n    '+T+'}\n'),2)
Q['00f045e0']=(AM,('CQ_AMBUSHTRADERSSCRIPT_MAIN','CQ_AMBUSHTRADERSSCRIPT_SENTRY_CLASS','STLP_MAP'),DIST+FADE,fn('CQ_AmbushTradersScript::CAT_Sentry::Main','TRetVoid _Fail_Val;\n'+H+' seh_me;\nCScriptThing spy = Game.GetThingWithScriptName("AT_ConvoySpy");\nwhile (true) {\n'+ind(4,T+'if (ParentClass.QuestFailed || ParentClass.QuestFinished) {\n'+ind(4,T+take('seh_me','Me')+SPYEX)+'}\nif (ParentClass.SentryAttackedByHero || Game.CanThingBe_Seen_ByOtherThing(Game.GetHero(), Me)) {\n'+ind(4,T+'Game.SetScriptingStateGroup(Me, (EScriptingStateGroups)0);\nif (!ParentClass.SpySeenBySentry) {\n    '+T+'    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());\n}\nGame.SetEntityAsRegionFollowing(Game.GetHero(), Me, true);\nif (seh_me.IsValid()) seh_me.Release();\nwhile (true) {\n    Game.NewScriptFrame();\n    '+T+'}\n')+
'}\nif (IsDistanceBetweenThingsUnder(Me, spy, pGlobalScriptDef->AmbushTradersSpySentryProximity) && !ParentClass.SpySeenBySentry) {\n    '+T+'    ParentClass.SpySeenBySentry = true;\n    Game.EntitySetAsScared(spy, true);\n}\nif (!SentrySeenSpy && ParentClass.SpySeenBySentry) {\n'+ind(4,T+'Game.EntitySetThingAsEnemyOfThing(Me, spy);\nGame.EntitySetThingAsEnemyOfThing(spy, Me);\nGame.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());\nGame.EntitySetThingAsEnemyOfThing(Game.GetHero(), Me);\nGame.GiveThingBestEnemyTarget(Me, spy);\nfor (unsigned long i = 0; i < ParentClass.AllBandits.size(); ++i) {\n    if (ParentClass.AllBandits[i].IsAlive()) {\n        '+T+'        Game.EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[i]);\n        Game.EntitySetThingAsAllyOfThing(ParentClass.AllBandits[i], spy);\n    }\n}\nSentrySeenSpy = true;\n')+'}\nGame.NewScriptFrame();\n')+'}\n'),2)
Q['00eff930']=(('engine/CShowTargetedThingHealthScript.h','engine/CRGBColour.h'),('CRGBCOLOUR',),'',fn('CShowTargetedThingHealthScript::ShowTargetedThingsHealth','TRetVoid _Fail_Val;\nCScriptThing target;\nCScriptThing previous;\nlong healthBar = -1;\nwhile (true) {\n'+ind(4,T+'target = Game.GetHeroTargetedThing();\nif ((target.IsAlive() && previous.IsAlive() && !(target == previous)) || (target.IsAlive() && previous.IsDead())) {\n    '+T+'    if (healthBar >= 0) {\n        '+T+'        Game.RemoveQuestInfoElement(healthBar);\n    }\n    Game.DisplayQuestInfo(true);\n    healthBar = Game.AddQuestInfoBarHealth(target, CRGBColour(255, 255, 255, 255), "", 1.0f);\n} else if (previous.IsAlive() && target.IsDead()) {\n    '+T+'    Game.RemoveQuestInfoElement(healthBar);\n}\nprevious = target;\nGame.NewScriptFrame();\n')+'}\n'),1)
r='CurrentGuardVector.'
Q['00d732f0']=(('stlport/fable_map.h','engine/CEntityScriptBase.h','engine/CQ_HangingTreeGoodScript.h','engine/CRGBColour.h'),('CQ_HANGINGTREEGOODSCRIPT','CRGBCOLOUR','STLP_MAP'),'',fn('CQ_HangingTreeGoodScript::RemoveParty','TRetVoid _Fail_Val;\n'+r+'clear();\nGame.GetAllThingsWithScriptName("HTG_Guard", CurrentGuardVector);\nCScriptThing exitCam = Game.GetThingWithScriptName("HTG_ExitCam");\nif (useExitCamera) {\n'+ind(4,T+MOVIE+'Game.CameraUseCameraPoint(exitCam, 0, 0, -1.0f, 0, -1);\nExitCutsceneStart = true;\nGame.Pause(3.0f);\nGame.FadeScreenOut(1.0f, 1.0f, CRGBColour(0, 0, 0, 255));\nGame.Pause(1.0f);\n')+'}\nwhile (!'+r+'empty()) {\n    if ('+r+'back().IsAlive()) Game.RemoveThing('+r+'back(), false, true);\n    '+r+'pop_back();\n}\nPrisoner = Game.GetThingWithScriptName("HTG_Prisoner");\nif (Prisoner.IsAlive()) Game.RemoveThing(Prisoner, false, true);\nExitCutsceneStart = false;\nif (useExitCamera) {\n    '+T+'    Game.CameraDefault();\n    Game.FadeScreenIn();\n}\nPartySuccessfullySetUp = false;\n','bool useExitCamera'),1)
if __name__=='__main__':
    for a,(inc,sw,decl,body,kind) in Q.items():
        if kind==1: body=body.replace('Game.','Game->').replace('Please(Game)','Please(*Game)')
        for h,c,fl in itertools.product('oi','012',('','/d2inlT400','/d2inlT1000')):
            pre=D(*BASE,*sw,HT,'SCRIPT_MOVE_ENUM',*((STB+'OUTOFLINE_DTOR',) if h=='o' else ()),*MOV)+I('fable_string.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CScriptGameResourceObjectScriptedThingBase.h',*inc,*INC1,'engine/ETextGroupSelectionMethod.h',*RET)+{'0':'','1':CPY,'2':CPYF}[c]+decl
            if a in ('00f14770','00efc500','00eff930','00d732f0') and c!='0': continue
            if a in ('00eff930','00d732f0') and h=='i': continue
            var(a,h+c+(fl[7:] or '0'),pre,body,fl)
