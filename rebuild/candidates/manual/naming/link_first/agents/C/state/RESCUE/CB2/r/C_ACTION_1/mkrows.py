# mkrows.py : hand texts of the small rows of C_ACTION_1 (Clone, default constructor, copy constructor) on the shared headers. Comment head of the landed row stays.
import re,glob
A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_1/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
def land(a): return open(glob.glob(W+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0],encoding='latin-1',newline='').read().replace('\r\n','\n')
PRE='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
'''
INC='''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
'''
def head(a,leaf,note=''):
    t=land(a); l=[]
    for x in t.split('\n'):
        if not x.startswith('//'): break
        if x.startswith('// Leaf:'): continue
        l.append(x)
    l.insert(1,'// Leaf: '+leaf); l.append('// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail\'s 81 slots.'+note)
    return '\n'.join(l)+'\n'
def put(a,t): open(A+'e/%s.cpp'%a,'w',encoding='latin-1',newline='').write(t)
SPEC=[l.rstrip('\n').split('|') for l in open(A+'spec.txt') if l.strip() and l[0]!='#']   # row|class|kind|switches|includes before the class header
for q in SPEC:
    a,c,k,sw=q[:4]; ex=q[4] if len(q)>4 else ''
    s=''.join('#define FABLE_RETAIL_%s\n'%x for x in sw.split())+'#define FABLE_RETAIL_VT_CCOMBATACTIONBASE\n'
    i=INC+''.join('#include "engine/%s.h"\n'%x for x in ex.split())+'#include "engine/%s.h"\n'%c
    if k=='clone': leaf='?Clone@%s@@%sBEPAVCCreatureActionBase@@XZ'%(c,'E' if 'PRIV' in q[-1] else 'U'); b='CCreatureActionBase* %s::Clone() const\n{\n    return new %s(*this);\n}\n'%(c,c)
    elif k=='ctor':
        leaf='??0%s@@QAE@XZ'%c; b='''namespace {
#pragma inline_depth(0)
void* ReferenceConstructor() { return new %s(); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
'''%c
    elif k=='copy':
        leaf='??0%s@@QAE@ABV0@@Z'%c; ms,bs=q[5].split(':'); s='#define FABLE_RETAIL_%s_COPY_CTOR\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n'%c.upper()+s
        b='%s::%s(const %s& other)\n    : %s(other)\n%s{\n}\n'%(c,c,c,bs,''.join('    , %s(other.%s)\n'%(m,m) for m in ms.split(',')))
    put(a,head(a,leaf)+PRE+s+i+b)

F=('#include "engine/CCreatureActionBase.h"\n','class CThingCreatureBase; class CSoundPair;\n#include "engine/CCreatureActionBase.h"\n')
EXTRA={   # rows whose landed text stays; switches in front of the first #include (and a changed line)
 '00718710':('VT_CCREATUREACTION_RELOADMISSILEWEAPON',[]),
 '0074ace0':('VT_CCOMBATACTIONBASE VT_CCREATUREACTION_RISEUP VT_CCREATUREACTION_UNDEADRISEUP',[F]),
 '00951430':('VT_CCOMBATACTIONBASE VT_CCREATUREACTION_DRAGONBURNINATEINTO',[F]),
 '009537b0':('VT_CCOMBATACTIONBASE VT_CCREATUREACTION_DRAGONBURNINATEINTO',[]),
}
for a,(sw,ch) in EXTRA.items():
    t=land(a)
    for o,n in ch: assert t.count(o)==1,(a,o); t=t.replace(o,n)
    d='// Class table (account C, 2026-12-25): the switches give the class its whole list of virtual functions.\n'+''.join('#define FABLE_RETAIL_%s\n'%x for x in sw.split())
    i=t.index('#include'); put(a,t[:i]+d+t[i:])
# the two sequences: form of the landed neighbour 0x00909CB0 on the shared headers
_n=land('00909cb0'); _code=_n[_n.index('#define FABLE_RETAIL_CCHARSTRING'):]
for a,c,k in (('00909e30','CCombatSequenceWhisperAttackBigCombo',4),('0090a1f0','CCombatSequenceJacksCombo',3)):
    x=_code.replace('CCombatSequenceWhisperAttackCombo',c).replace('CCOMBATSEQUENCEWHISPERATTACKCOMBO',c.upper())
    s=x[x.index('    action.CreatureAction.Reset('):]; s=s[:s.index('    PushAction(action);\n')+len('    PushAction(action);\n')]; assert x.count(s)==2; x=x.replace(s+s,s*k)
    x=x.replace('#include "fable_string.h"','#define FABLE_RETAIL_VT_CCOMBATACTIONBASE\n#define FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLEMIDATTACK\n#include "fable_string.h"',1)
    h=[l for l in land(a).split('\n')]; h=h[:next(i for i,l in enumerate(h) if not l.startswith('//'))]
    h=[l.replace('CCombatActionBase(CThingCreatureBase*, CThing*,','CCombatActionBase(CThingCreatureBase&, CThing&,') for l in h]
    put(a,'\n'.join(h)+'\n// Class (account C, 2026-12-25): the shared headers in place of the local copies, as in 0x00909CB0; the class table has retail\'s 81 slots.\n'+x)
t=land('008b9010'); i=t.index('class CCreatureAction_CastWillDrainLifeSpell : public'); j=t.index('};\n',i)+3
t=t[:i]+'#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"\n'+t[j:]; i=t.index('#include')
put('008b9010',t[:i]+'// Class table (account C, 2026-12-25): the switches give the classes their whole list of virtual functions.\n#define FABLE_RETAIL_VT_CCOMBATACTIONBASE\n#define FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERDRAINOUTOF\n#define FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERDRAINATTACK\n'+t[i:])

# rows whose object holds the deleting destructor: Fable.exe has the implicit destructor expanded in it
for a,c in (('009680d0','CCreatureAction_PickUpJug'),('006dfcb0','CCreatureAction_ShowToSheatheTrophy'),('00953df0','CCreatureAction_DragonBurninateInto'),('009537b0','CCreatureAction_DragonBurninateInto')):
    t=open(A+'e/%s.cpp'%a,encoding='latin-1',newline='').read(); assert 'ReferenceDestructor' not in t
    put(a,t.rstrip('\n')+'\n\nnamespace {\nvoid ReferenceDestructor(%s& action) { action.%s::~%s(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it\n}\n'%(c,c,c))
