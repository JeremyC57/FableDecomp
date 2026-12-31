import sys,re; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
from base import *
S='w/06'
def head(a): return open(W+'rebuild/src/compiled/'+ent[a]['Source'],encoding='latin1').read()
def com(a):                                       # the leading comment lines of HEAD's text
    o=[]
    for l in head(a).split('\n'):
        if not l.startswith('//'): break
        o.append(l)
    return '\n'.join(o)+'\n'
PRO='''#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
'''
new(S,'00ef29e0',com('00ef29e0')+PRO+'''void NScript::CPersonalScript_EmptyScript::CGoalChest::Main()
{
    { NScript::CIsThingAlive alive(Me); SetPredicate(alive); }
    Game.NewScriptFrame();
    if (!IsActiveThreadTerminating()) {
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (!IsActiveThreadTerminating()) ParentClass.ReachedGoalInStealthMission = true;
    }
}
''')
new(S,'00ef2150',com('00ef2150')+PRO+'''void NScript::CPersonalScript_EmptyScript::CKillMan::Main()
{
    { NScript::CIsThingAlive alive(Me); SetPredicate(alive); }
    Game.NewScriptFrame();
    if (!IsActiveThreadTerminating())
        Game.EntitySetAsKillable(Me, false, true);
}
''')
new(S,'00ef3000',com('00ef3000')+PRO+'''void NScript::CPersonalScript_EmptyScript::CDoor::Main()
{
    { NScript::CIsThingAlive alive(Me); SetPredicate(alive); }
    Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return;
    while (!IsActiveThreadTerminating()) {
        while (!Game.IsHeroHandLampLit()) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        Game.OpenDoor(Me);
        while (Game.IsHeroHandLampLit()) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        Game.CloseDoor(Me); Game.NewScriptFrame();
    }
}
''')
# plain, strong Main: no inline destructors, no scaffolding, no pragmas (C's texts in keep/ED6/orig_scripts)
import glob
for a in ('00e4a060','00ec46b0'):
    t=open(glob.glob(os.environ['S']+'/keep/ED6/orig_scripts/*%s.cpp'%a)[0],encoding='latin1').read()
    t=re.sub(r'inline CScriptThing::~CScriptThing\(\) \{ \}[^\n]*\n','',t); t=re.sub(r'inline NScript::CIsThingAlive::~CIsThingAlive\(\) \{ \}[^\n]*\n','',t)
    t=re.sub(r'(// Fidelity: scaffolding[^\n]*\n)?namespace \{\n[^\n]*\n\}\n','',t); t=re.sub(r'#ifdef _MSC_VER\n#pragma inline_depth\([01]?\)\n#endif\n','',t); t=re.sub(r' // Inline-budget: inline_depth[^\n]*\n','',t); t=re.sub(r'inline (void [^\n]*::Main\(\))',r'\1',t)
    new(S,a,t)
P2='''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/%s.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EScriptAIPriority.h"
inline NScript::%s::%s(const CScriptThing& thing) : Thing(thing) { }
inline NScript::%s::~%s() { }
'''
ENT='''namespace NScript {
class %s {    // the PDB owner script; only its nested entity class is modelled here
public:
%s    class %s;
};
class %s::%s : public CEntityScriptBase {
public:
    %s* Parent; void* Master;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}
'''
c='CIsThingConscious'
# 00d408b0: open, see STATE
c='CIsThingAlive'
new(S,'00d864b0',com('00d864b0')+P2%((c,)*5)+ENT%('CQ_HeroSoulsGuildmasterScript','''    unsigned char BaseState[0x48];
    bool PlayedBriarCS, PlayedGuildMasterCS, PlayedGuildCS, OutsideWoodGuardsAttack, GiveWarningCutscene;
    fable_i32 GuardInWoodsCount, DistanceReached;
''','CGuardInWoods','CQ_HeroSoulsGuildmasterScript','CGuardInWoods','CQ_HeroSoulsGuildmasterScript')+'''FABLE_STATIC_ASSERT(offsetof(NScript::CQ_HeroSoulsGuildmasterScript,PlayedGuildMasterCS)==0x49);
void NScript::CQ_HeroSoulsGuildmasterScript::CGuardInWoods::Main()
{
    SetPredicate(NScript::CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (!IsActiveThreadTerminating()) {
        while (!Parent->PlayedGuildMasterCS) {
            Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return;
        }
        if (!IsActiveThreadTerminating()) {
            Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
            do { Game->NewScriptFrame(); } while (!IsActiveThreadTerminating());
        }
    }
}
''')
ed(S,'00e82950',('''struct CScriptThingCopy : CBase {                       // CScriptThing as the filter holds it: out-of-line copy and destructor
    virtual void s001();
    CCountedPointer<CScriptThingImpl> PImp;             // +0x04
    CScriptThingCopy(const CScriptThing& other);        // 0x004ABE90
    ~CScriptThingCopy();                                // 0x004AA840
};
''',''),('    CScriptThingCopy m_thing;                           // +0x04','    CScriptThing m_thing;                               // +0x04, built and destroyed out of line'))
