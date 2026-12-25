# rows by hand
def raw(a): return show(SRC[a])
def note(t,s): 
    l=t.split('\n'); i=next(i for i,x in enumerate(l) if not x.startswith('//')); l.insert(i,'// Class %s: %s'%(D,s)); return '\n'.join(l)
def save(a,t): open(K.A+'e/%s.cpp'%a,'w').write(t); K.rows.append(a)
Z="the class table has retail's whole list."
c=X+'ForcePushInto'; K.put('008adfe0',c,'{U}_VIRTUAL_MODEL','@::@(CThingCreatureBase& creature)\n    : CCombatActionBase(creature, 150, CSoundPair())\n    , OnlyHitEnemies(false)\n{\n}\n')
c=X+'SheatheWeapons'; K.put('008cc370',c,'CAISTATEGROUP_GOSSIP','@::@(CThingCreatureBase& creature)\n    : CCombatActionBase(creature, 0, CSoundPair())\n    , PlayedSound(false)\n{\n}\n')
K.edit(X+'ForcePushInto',['CCreatureAction_ForcePushInto(CThingCreatureBase& creature);   // 0x008ADFE0'])
t=open(K.A+'e/008adfe0.cpp').read(); t=t.replace('FORCEPUSHINTO_VIRTUAL_MODEL\n','FORCEPUSHINTO_VIRTUAL_MODEL\n#define FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_CONSTRUCTORS\n',1); open(K.A+'e/008adfe0.cpp','w').write(t)
for a in ('0085ff10','00860150'):
    t=raw(a); l=[x for x in t.split('\n') if 'define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS' not in x and 'define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE' not in x]; t='\n'.join(l)
    x='#include "fable_string.h"\n'; assert t.count(x)==1; t=t.replace(x,''.join('#define %s%s\n'%(R,s) for s in ('CCREATUREACTIONBASE_FULL_MEMBERS','CCOUNTEDPOINTER','C3DVECTOR','KRAKEN_ROAR','VT_CCOMBATACTIONBASE','CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS','CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE') if '#define %s%s\n'%(R,s) not in t)+x)
    save(a,note(t,'the switches of the shared headers that declare every virtual function; '+Z))
c=X+'WaspQueenDie'
K.new(c,B,B,'''public:
    CCreatureAction_WaspQueenDie(CThingCreatureBase& creature, long loop_num)   // 0x008C5B30, FableWin.pdb: inline
        : CCombatActionBase(creature, 250, CSoundPair())
        , LoopNum(loop_num)
    {
    }
'''+vl(c)+'protected:\n    long LoopNum;    // +0x114\n','0x118','01280D84','82','LoopNum: both.',['CSoundPair'])
W=re.compile(r'(?ms)^class CCreatureAction_WaspQueenDie : public CCombatActionBase \{.*?^\};\n')
for a in ('008c5370','008c5b30'):
    t=raw(a); assert len(W.findall(t))==1; t=W.sub('',t); i=t.rindex('#include "engine/'); j=t.index('\n',i)+1; t=t[:j]+'#include "engine/%s.h"\n'%c+t[j:]
    if a=='008c5370':
        t=t.replace(' LoopNum (Ego_r.pdb +0x12c) is +0x114 in retail (CCombatActionBase is 0x114 bytes); modelled locally.',' LoopNum (Ego_r.pdb +0x12c) is +0x114 in retail (CCombatActionBase is 0x114 bytes).').replace(' CCreatureAction_WaspQueenDie has no shared header: it stays a row-local class on the\n//   shared CCombatActionBase with its FableWin.pdb inline ctor',' The class has the FableWin.pdb inline ctor')
        t=re.sub(r'#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS.*\n','#define FABLE_RETAIL_KRAKEN_ROAR\n#define FABLE_RETAIL_VT_CCOMBATACTIONBASE\n',t)
    save(a,note(t,'the shared header in place of the local class; '+Z))
