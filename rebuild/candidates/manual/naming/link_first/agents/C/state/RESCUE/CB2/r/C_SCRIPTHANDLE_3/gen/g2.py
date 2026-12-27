import sys,os,glob,itertools; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/gen')
from lib import *
CLR='template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0\n'
def var(a,v,pre,body,fl=''):
    open(R+'var/%s.%s.cpp'%(a,v),'w').write('//@ /O2 /Oy /W3 %s\n'%fl+head(a)+('// Flags: %s\n'%fl if fl else '')+'#include "fable_compiler.h"\n'+pre+'\n'+body)
for f in glob.glob(R+'var/*'): os.remove(f)
HERO=H+' seh_hero;\nGame.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);\n'
def cast(*p): return CAST+' mymap;\n'+''.join('mymap["%s"] = %s;\n'%x for x in p)
RUN='Game.FixMovieSequenceCamera(true);\nRunCutsceneMacro(name, mymap, 0, &csargs, false, true);\nGame.FixMovieSequenceCamera(false);\n'
FN='void NScript::%s::PlayCutscene(%s)\n{\n%s}\n'
P={}
P['00d823a0']=(('CQ_HeroSoulsBriarScript.h',),(),FN%('CQ_HeroSoulsBriarScript','CCharString name',ind(4,HERO+cast(('HERO','seh_hero'),('ROSE','seh_BriarRose'))+MOVIE+RUN+'csargs.clear();\n')))
P['00e68b20']=(('NScript_CV_ChickenKickingScript.h',),(),FN%('CV_ChickenKickingScript','CCharString name',ind(4,HERO+cast(('HERO','seh_hero'),('CHICKEN','seh_Chicken'),('ORGANISER','seh_ChickenMaster'))+RUN+'csargs.clear();\n')))
P['00ee2db0']=(('CV_TravellingHeroesScript.h',),('CV_TRAVELLINGHEROESSCRIPT_THUNDER',),FN%('CV_TravellingHeroesScript','CCharString name',ind(4,HERO+cast(('HERO','seh_hero'),('RIVAL','seh_Rival'),('GIRL','seh_Girl'),('BOY','seh_Boy'))+MOVIE+RUN+'csargs.clear();\n')))
SK='if (skippable) {\n    if (IsActiveThreadTerminating()) return;\n    Game.SetCutsceneSkippableWhilePaused(%s);\n}\n'
r=RUN.split('\n')
P['00e3e720']=(('CV_BordelloScript.h',),(),FN%('CV_BordelloScript','CCharString name, bool skippable',ind(4,'CutscenePlaying = true;\n'+HERO+cast(('HERO','seh_hero'),('BOSS','seh_Boss'),('GUARD','seh_Guard'),('MADAM','seh_Madam'),('WHORE','seh_Whore'))+r[0]+'\n'+SK%'true'+r[1]+'\n'+SK%'false'+r[2]+'\nCutscenePlaying = false;\ncsargs.clear();\n')))
r=[x.replace('mymap','cs_chars').replace('csargs','cs_args') for x in r]
P['00e2a900']=(('CQS_ScytheInfoScript.h',),('SCYTHE_INFO_PASS30','SCYTHE_INFO_CUTSCENE_MEMBER_PASS32','STLP_TREE_CLEAR_OUTOFLINE'),FN%('CQS_ScytheInfoScript','CCharString name, bool inMovieSequence',ind(4,HERO+'cs_chars["HERO"] = seh_hero;\n'+r[0]+'\nif (inMovieSequence) {\n'+ind(4,MOVIE+r[1]+'\n')+'} else\n    '+r[1]+'\n'+r[2]+'\ncs_args.clear();\ncs_chars.clear();\n')))
if __name__=='__main__':
    for a,(inc,sw,body) in P.items():
        for asg,ct,fl in itertools.product('fn','01',('','/d2inlT400','/d2inlT1000')):
            pre=D(*BASE,*sw,*((STB+'FORCEINLINE_ASSIGN',) if asg=='f' else ()),*MAPIN,*(('CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR',) if ct=='1' else ()),*MOV)+I(*INC0,'stlport/fable_map.h','engine/CScriptGameResourceObjectScriptedThingBase.h',*['engine/'+x for x in inc],*INC1,*CUT)+CLR
            if a in('00e68b20','00e3e720') and ct=='1': continue
            body=body.replace('Game.','Game->').replace('Please(Game)','Please(*Game)')
            var(a,asg+ct+(fl[7:] or '0'),pre,body,fl)
