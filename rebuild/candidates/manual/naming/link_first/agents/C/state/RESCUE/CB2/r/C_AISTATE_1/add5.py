import re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_1/'; H=S+'wt_cb2_g/rebuild/include/engine/'
sys.path.insert(0,L+'r/AIS/'); import genthin as T
def decl(cls,addr):   # R1: a switch that takes the declaration away
    t=open(H+cls+'.h',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    m=[x for x in re.finditer(r'(?m)^[ \t]*%s\(\);[^\r\n]*\r?\n'%cls,t)]; assert len(m)==1,(cls,len(m)); m=m[0]
    U='FABLE_RETAIL_'+cls.upper()+'_IMPLICIT_CTOR'
    a='#ifndef %s   // opt-in (account C, 2026-12-26; row 0x%s), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration%s'%(U,addr.upper(),nl)
    open(R+'inc/engine/'+cls+'.h','w',newline='').write(t[:m.start()]+a+m[0]+'#endif'+nl+t[m.end():]); return U
def inl(cls,addr,anchor):
    t=open(H+cls+'.h',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; anchor=anchor.replace('\n',nl); assert t.count(anchor)==1,(cls,t.count(anchor)); i=t.index(anchor)+len(anchor)
    U='FABLE_RETAIL_'+cls.upper()+'_CTOR_INLINE'
    a=('#ifdef %s\npublic:\n    // Opt-in (account C, 2026-12-26; row 0x%s), off by default: compiler-generated in Ego_r.pdb and FableWin.pdb; the class has no Alloc factory, so the body is written.\n    %s() { }\n%s#endif\n'%(U,addr.upper(),cls,'protected:\n' if cls=='CAIStateGroup_EnemyCreatureBase' else '')).replace('\n',nl)
    open(R+'inc/engine/'+cls+'.h','w',newline='').write(t[:i]+a+t[i:]); return U
decl('CAIStateGroup_SellToBuyer','009002a5'); decl('CAIStateGroup_LightHomeCandle','00900008')
inl('CAIStateGroup_EnemyCreatureBase','008ff720','class CAIStateGroup_EnemyCreatureBase:public CAIStateGroupBase {\n')
inl('CAIStateGroup_TrollBase','0090035d','#include "engine/C3DVector.h"\nclass CAIBrain; class CThingAICreature; class CThingCreatureBase; class CCharString;\nclass CAIStateGroup_TrollBase : public CAIStateGroupBase {\n')
t=open(H+'CAIStateGroup_MazeBase.h',newline='').read()
inl('CAIStateGroup_MazeBase','00900720','class CAIStateGroup_MazeBase : public CAIStateGroupBase {\n')
# Alloc rows
F=T.G.F
def al(a,sub):
    t=open(S+'wt_cb2_g/'+F[a]).read()
    for x,y in sub: assert t.count(x)==1,(a,x); t=t.replace(x,y)
    open(R+'e/%s.cpp'%a,'w').write(t)
al('009025b1',[('#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_ALLOC_DECLS\n','#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_ALLOC_DECLS\n#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_IMPLICIT_CTOR   // R1\n')])
al('0090251c',[('#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_ALLOC_DECLS\n','''#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
''')])
def clean(a):
    p=R+'e/%s.cpp'%a; X=open(p).read().split('\n'); out=[]; skip=False
    for x in X:
        if re.match(r'// (Plan phase 5|Layout:|Shape:|History:|NF\d)',x): skip=True; continue
        if skip and x.startswith('//   '): continue
        skip=False; out.append(x)
    return '\n'.join(out)
for a,p in (('009002a5','009025b1'),('00900008','0090251c')):
    T.thin('C_AISTATE_1',a,p); t=clean(a); open(R+'e/%s.cpp'%a,'w').write(t)
SC='''
namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) %(c)sScaffold : public %(c)s { public: %(c)sScaffold(); };
#pragma inline_depth(0)
%(c)sScaffold::%(c)sScaffold() { }
#pragma inline_depth()
}
'''
def base(a,cls,defs,inc):
    old=open(S+'wt_cb2_g/'+F[a]).read(); hd=[]
    skip=False
    for x in old.split('\n'):
        if not x.startswith('//'): break
        if re.match(r'// (Plan phase 5|Layout:|Shape:|History:|NF\d)',x): skip=True; continue
        if skip and x.startswith('//   '): continue
        skip=False; hd.append(x)
    hd.append('// Class (account C, 2026-12-26): on engine/%s.h; both PDBs mark the constructor compiler-generated, its body stands in the class.'%cls)
    open(R+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'+defs+'#define FABLE_RETAIL_%s_CTOR_INLINE\n#include "engine/%s.h"\n'%(cls.upper(),cls)+SC%dict(c=cls))
S1='#pragma optimize("s",on)\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n'
base('008ff720','CAIStateGroup_EnemyCreatureBase','#pragma optimize("s",on)\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\nclass CThingCreatureBase;\n#include "engine/fable_ai_action_enums.h"\n#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n'+''.join('#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE%s\n'%x for x in ('','_VSLOTS','_PURE_ISCOMBATSTATEGROUP','_RTTI_DECLS','_OVERRIDES')),None)
base('0090035d','CAIStateGroup_TrollBase',S1+'#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS\n#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE\n#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS\n',None)
base('00900720','CAIStateGroup_MazeBase',S1+'''#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
class CThing;                                                            // PTargetThing's pointee (CIntelligentPointer<CThing>)
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
''',None)
