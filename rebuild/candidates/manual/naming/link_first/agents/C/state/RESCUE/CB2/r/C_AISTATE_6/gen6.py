# gen6.py : Alloc and GetName rows of the 17 classes on the new headers; constructor and slot 0 as thin rows of the Alloc row (run in a tree at HEAD)
import re,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_AISTATE_6/'
AL=dict(l.split() for l in open(R+'alloc.tsv')); GN=dict(l.split() for l in open(R+'getname.tsv'))
P=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
rows=[l.split('\t') for l in open(R+'rows0.tsv').read().split('\n') if l]
vt={}
for l in open(S+'lanes/CB2/tt/rttivt.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('CAIStateGroup_') and p[2]=='0': vt[p[0][14:]]=(p[3],p[1])
CT={}
for l in open(R+'ctor.tsv'): c,a=l.split(); CT[c]=a
B={'FireflyWander':['FLYINGTHINGBASE_CTOR'],'SmallBirdWander':['FLYINGTHINGBASE_CTOR'],'BirdFlyToFood':['FLYINGTHINGBASE_CTOR'],'ButterflyWander':['FLYINGTHINGBASE_CTOR'],'CleanWork':['CLEAN_CTOR'],'MinionSitAtSchool':['USESSEAT_VIRTUALS_PASS27','MINIONSITONSEATBASE_VIRTUAL_MODEL','MINIONSITONSEATBASE_REAL_POWNER']}
rebased=[]
def comments(t,drop=()):
    o=[]
    for l in t.split('\n'):
        if l.startswith('//') : o.append(l)
        elif l.startswith('#pragma optimize') or l=='' : continue
        else: break
    return [l for l in o if not any(re.search(d,l) for d in drop)]
for c,a in AL.items():
    t=open(P(a)).read(); n='CAIStateGroup_'+c; h=open(R+'inc/engine/%s.h'%n).read()
    cm=comments(t)
    k=next((i for i,l in enumerate(cm) if re.match(r'// (R1|Layout|Header|Class|BEST AFTER)',l)),len(cm)); cm=cm[:k]
    if not any('Leaf:' in l for l in cm): cm.insert(1,'// Leaf: ?Alloc@%s@@SIPAVCAIStateGroupBase@@XZ'%n)
    ptr=re.findall(r'CIntelligentPointer<([^>]+)> \w+;',h); d=[]
    cm.append('// Class (account C, 2026-12-26): engine/%s.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor%s, the class table 0x%s and slot 0.'%(n,' 0x'+CT[c].upper(),vt[c][1].upper()))
    o=cm[:1]+[l for l in cm[1:]]
    pre=[]
    if 'CThingCreatureBase' in ptr:
        pre=['// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915); the switch must stand before the pragma.','#define FABLE_RETAIL_CINTELLIGENTPOINTER','#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32','#include "engine/CIntelligentPointer.h"']
    o=o[:2]+pre+['#pragma optimize("s",on)']+o[2:]
    if ptr and not pre: o+=['#define FABLE_RETAIL_CINTELLIGENTPOINTER']
    if c=='MinionSitAtSchool': o+=['#define FABLE_RETAIL_CINTELLIGENTPOINTER']
    o+=['#define FABLE_RETAIL_CAISTATEGROUPBASE','#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS']+['#define FABLE_RETAIL_CAISTATEGROUP_'+x for x in B.get(c,[])]
    if c=='MinionBehaviourSad': o+=['#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE']+[l for l in t.split('\n') if re.match(r'#define FABLE_RETAIL_(CCHARSTRING|CCLASS|DEF_CLASS_BASE|CTHING|CTCBASE|CTCPERCEIVETHING\w*)$',l)]
    if any(t2=='C3DVector' for t2 in re.findall(r'^    (\w+) \w+;',h,re.M)): o+=['#define FABLE_RETAIL_C3DVECTOR']
    sp=[x for x in dict.fromkeys(ptr) if x in('CThing','const CThing')]
    if c=='MinionSitAtSchool' or c=='MinionBehaviourSad': pass
    if sp:
        assert len(sp)==1; x=sp[0]; home={'CThing':'0x004A9710','const CThing':'0x0048A4F0'}[x]
        o+=['// The deleting destructor of CIntelligentPointer<%s> is speed-mode code in Fable.exe (%s), this file is size-mode code.'%(x,home),'#include "rebuild_abi.h"','#include "engine/CIntelligentPointer.h"']
        if x.startswith('const'): o+=['class CThing;','#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED']
        o+=['#define FABLE_SPEED_DELETING_DTOR_ITEM '+x,'#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"']
    if c=='MinionBehaviourSad': o+=['#include "engine/CThing.h"']
    o+=['#include "engine/%s.h"'%n,'','CAIStateGroupBase* FABLE_FASTCALL %s::Alloc()'%n,'{','    return new %s;'%n,'}']
    open(R+'e/%s.cpp'%a,'w').write('\n'.join(o)+'\n')
    own=P(a)[len('rebuild/'):]
    for b,leaf,what,tail in ((CT[c],'??0%s@@QAE@XZ'%n,'%s::%s() -- default constructor, compiler-generated: the base constructor, the class table 0x%s%s'%(n,n,vt[c][1].upper(),', the pointer members' if ptr else ''),'Ego_r.pdb and FableWin.pdb mark it as compiler-generated'),
                       (vt[c][0],'??_G%s@@UAEPAXI@Z'%n,"%s::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the destructor, then operator delete when bit 0 of flags is set; returns this"%n,'slot 0 of the class table 0x%s (RTTI .?AV%s@@)'%(vt[c][1].upper(),n))):
        open(R+'e/%s.cpp'%b,'w').write('// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; %s.\n// Unit (account C, 2026-12-26): the file of %s::Alloc 0x%s, whose object writes this function (no code of its own).\n#include "../%s"\n'%(what,leaf,b.upper(),tail,n,a.upper(),own))
for c,a in GN.items():
    t=open(P(a)).read(); n='CAIStateGroup_'+c; cm=comments(t); lit=re.search(r'return CCharString\((".*?"), -1\)',t)[1]; h=open(R+'inc/engine/%s.h'%n).read(); ptr='CIntelligentPointer<' in h
    if not any('Leaf:' in l for l in cm): cm.insert(1,'// Leaf: ?GetName@%s@@SI?AVCCharString@@XZ'%n)
    o=cm+['// Class (account C, 2026-12-26): engine/%s.h; before, a local class of this name.'%n,'#define FABLE_RETAIL_CCHARSTRING','#define FABLE_RETAIL_CAISTATEGROUPBASE','#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS']
    if ptr or c=='MinionSitAtSchool': o+=['#define FABLE_RETAIL_CINTELLIGENTPOINTER']
    if c=='MinionSitAtSchool': o+=['#define FABLE_RETAIL_CAISTATEGROUP_'+x for x in B[c]]
    if c=='MinionBehaviourSad': o+=['#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE']+[l for l in open(P(AL[c])).read().split('\n') if re.match(r'#define FABLE_RETAIL_(CCLASS|DEF_CLASS_BASE|CTHING|CTCBASE|CTCPERCEIVETHING\w*)$',l)]
    if 'C3DVector ' in h: o+=['#define FABLE_RETAIL_C3DVECTOR']
    o+=['#include "fable_string.h"']+(['#include "engine/CThing.h"'] if c=='MinionBehaviourSad' else [])+['#include "engine/%s.h"'%n,'','CCharString FABLE_FASTCALL %s::GetName()'%n,'{','    return CCharString(%s, -1);'%lit,'}']
    open(R+'e/%s.cpp'%a,'w').write('\n'.join(o)+'\n')
print(len(os.listdir(R+'e')))
