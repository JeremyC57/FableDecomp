# hd.py : draft of the two headers and the three files, from wt_coord's HEAD (read only); then compiled in wt_cb2_h with the drafts laid over
import os
exec(open(os.environ['L']+'/r/C_UNDEADFELLOW_1/r31.py').read().split("\nif __name__=='__main__'")[0])
HD=S+'/wt_coord/'; OUT=os.environ['L']+'/r/C_EMPTYSCRIPT_1/'
P_='rebuild/include/engine/'; ES='CPersonalScript_EmptyScript.h'; TS='NScript_CQR_EscortTraderScript.h'
h=open(HD+P_+ES).read(); e=open(HD+P_+TS).read()
DO='FABLE_RETAIL_ENTITY_ALLOC_DECL_ONLY'
def declonly(t):
    def f(m): return '#ifdef %s\n%s;\n#else\n%s\n#endif'%(DO,m.group(1).rstrip(),m[0])
    return re.subn(r'(?m)^([ \t]*static CCountedPointer<CEntityScriptBase> (?:FABLE_FASTCALL|__fastcall) Alloc\(\s*[^)]*\))\s*\{\s*return[^}]*\}',f,t)
e2=e   # no change: the Alloc bodies may stay in sight, nothing refers to them here
def ind(b): return '\n'.join('    '+l if l.strip() else l for l in b.strip('\n').split('\n'))
def cls(t,c,sw,main,note):
    a='''    %s(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
'''%c
    i=t.index('class CPersonalScript_EmptyScript::%s : public'%c); j=t.index('\n};\n',i); s=t[i:j]; assert s.count(a)==1
    s=s.replace(a,'''#ifdef %s
    %s(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#else
    %s(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#endif
'''%(sw,c,c))
    k='    virtual void Main();'; assert s.count(k)==1
    s=s.replace(k,'#ifdef %s\n    // %s\n    virtual void Main()\n%s\n#else\n    virtual void Main();\n#endif'%(sw,note,ind(main))); return t[:i]+s+t[j:]
mt=hd22()[0]; q=mt.index('class CPersonalScript_EmptyScript::CUndeadFellow :'); q=mt.index('virtual void Main()\n',q)+len('virtual void Main()\n'); UM=mt[q:mt.index('\n};\n',q)]; UM='\n'.join(l[4:] for l in UM.split('\n'))
LM=rv(raw(*X['L']))
MM='''{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.EntitySetAsHavingBoundHands(Me, true);
        while (!Game.IsHeroNaked()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.EntitySetAsHavingBoundHands(Me, false);
        Game.SetStealStealableItems(Me, true);
        Game.SetCombatNearbyBreakOffRange(Me, 0.0f);
        while (Game.IsHeroNaked()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.ResetStealStealableItems(Me);
        Game.ResetCombatNearbyBreakOffRange(Me);
    }
}'''
h2=h; nh=ne=0
UC='''class CPersonalScript_EmptyScript::CUndeadFellow : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CUndeadFellow(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main()
'''+ind(UM)+'''
};
'''
h2=cls(h2,'CLookAtMe1','FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY',LM,'Row 0x00EF5CB0.')
h2=cls(h2,'CMeanBandit','FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY',MM,'Row 0x00EF4320.')
SW='FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY'
def mv(t,new,c,after):   # HEAD's text of the class keeps its place without the switch, so no other row reads another text; with it the class stands behind `after`
    a='class CPersonalScript_EmptyScript::%s : public'%c; i=t.index(a); j=t.index('\n};\n',i)+4; t=t[:i]+'#ifndef %s\n'%SW+t[i:j]+'#endif\n'+t[j:]
    i=t.index('class CPersonalScript_EmptyScript::%s : public'%after); j=t.index('\n};\n',i)+4
    return t[:j]+'#ifdef %s\n// Row 0x00EF87D0. Behind CCinemaMan, as in Fable.exe: before it the compiler writes the shared predicate functions in another order and this Main has 983 bytes for 1003.\n'%SW+new+'#endif\n'+t[j:]
h2=mv(h2,UC,'CUndeadFellow','CCinemaMan')
open(OUT+'inc/engine/'+ES,'w').write(h2); os.path.exists(OUT+'inc/engine/'+TS) and os.remove(OUT+'inc/engine/'+TS)
def head(ad): t=open(glob.glob(HD+'rebuild/src/compiled/00/ef/*_%s.cpp'%ad)[0]).read(); return [l for l in t.split('\n') if l.startswith('//')]
def top(ad,drop=('Inline-budget','Flags:')): return '\n'.join(l for l in head(ad) if not any(d in l for d in drop) and 'Naming (NF497' not in l and '(both sets, one' not in l)+'\n'
b1=HEAD1[HEAD1.index('#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31'):]
C2='''#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31
#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31
#define FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY
#define FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

'''
def scafE(k):
    if k=='E': return 'CScriptBase* CreateEscortTrader(CScriptDataBase* data, CGameScriptInterfaceBase& game)\n{\n    return new NScript::CQR_EscortTraderScript(data, game);\n}\n'
    p,c=RT[k]; return 'CEntityScriptBase* Create%s(%s& parent, CScriptDataBase* data, const CScriptThing& me)\n{\n    return new %s::%s(parent, data, me);\n}\n'%(c[1:],p,p,c)
def sc(ks): return '''// Fidelity: scaffolding, not retail: one helper per class constructs it, so that the compiler writes its table and its Main here; the Alloc of each entity stays in its own row.
namespace {
'''+''.join(scafE(k) for k in ks)+'}\n'
f87=top('00ef87d0').replace('\n// Retail:','\n// Flags: /O2 /Oy /W3\n// Retail:',1)+'''// Unit: this Main, CTraderToEscort::Main 0x00E20600, CAttackingBandit, CBanditWalker, CCinemaMan and CLookAtMe1 are parts of register_scripts.obj (FableWin.pdb). VC7.1 writes the
//   shared predicate functions by who comes first, and each of the classes is needed for their bytes. Thin row of this file: 0x00EF5CB0.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
'''+b1+C2+sc('ETABCUL')
n87=os.path.basename(glob.glob(HD+'rebuild/src/compiled/00/ef/*_00ef87d0.cpp')[0])
f5c=top('00ef5cb0',('Inline-budget','Flags:','Plan phase 3','Layout:','landed 00e86e60','Shape:',"copies' registers",'terminate checks')).replace('\n// Retail:','\n// Flags: /O2 /Oy /W3\n// Retail:',1)+'// TU: thin row of 0x00EF87D0 CUndeadFellow::Main (register_scripts.obj); included below with no code of its own.\n#include "../src/compiled/00/ef/%s"\n'%n87
f43=top('00ef4320').replace('\n// Retail:','\n// Flags: /O2 /Oy /W3\n// Retail:',1)+'''// ~CIsThingAlive is only declared here (home 0x00E241B0): with its body in sight the compiler expands it in this Main.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }
// The `for` macro of the unit: FableWin.exe tests a constant and jumps over the loop at the head of this Main (0x03AF3CA0) and of CLookAtMe1::Main (0x03AEB110).
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

'''+sc('M').replace('one helper per class constructs it','this helper constructs the class')
for a,t in (('00ef87d0',f87),('00ef5cb0',f5c),('00ef4320',f43)): open(OUT+'e/%s.cpp'%a,'w').write(t)
inc={TS:e2}
def rep(V):
    for n,o,m in map(run,V):
        if not os.path.exists(o): print(n,'NO',[l[-230:] for l in m.split('\n') if 'error' in l][:4]); continue
        x=fn(C.sect(o))
        for ad in ('00ef87d0','00ef5cb0','00ef4320'):
            hh=headrow(ad); k=[z for z in hh if z.startswith('?Main')][0]
            if k in x: print(n,ad,x[k][0],'EQUAL' if x[k]==hh[k] else 'DIFF')
        copies(n)
rep([('d_87d0',f87,h2,F,inc),('d_4320',f43,h2,F,inc)])
