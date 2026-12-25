import re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; W=S+'/wt_coord/rebuild'; I=L+'/in/C_OTHTAB_3'
SRC={f[-12:-4]:f for f in glob.glob(W+'/src/compiled/00/*/*.cpp')}
BASE='''#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
'''
GT='virtual EEventType GetType() const;'; LT='virtual long GetLifeTime() const;'
two=['CIntelligentPointer<CThing> @0;                        // +0x08','CIntelligentPointer<CThing> @1;                       // +0x10']
N={
'CEventTalkedToAnyone':('0x01274270','CEventTalkedToAnyone(CThing& thing_talked_to);                 // 0x0084B100',[(GT,1,'0x0084B140')],['CIntelligentPointer<CThing> PThingTalkedTo;                 // +0x08'],16,'constructor and GetType in Ego_r.pdb and FableWin.pdb; Ego_r.pdb layout (0x10 bytes): PThingTalkedTo +0x08'),
'CEventHeroHasBeenSpottedPickpocketing':('0x012781B0','CEventHeroHasBeenSpottedPickpocketing(CThing* target, CThing* spotter);   // 0x008AB7B0',[(GT,1,'0x008AB800'),(LT,3,'0x00810EB0')],two,24,'constructor, GetType and GetLifeTime in Ego_r.pdb and FableWin.pdb; Ego_r.pdb layout (0x18 bytes): @0 +0x08, @1 +0x10'),
'CEventHeroHasBeenSpottedPickingLock':('0x012781C8','CEventHeroHasBeenSpottedPickingLock(CThing* target, CThing* spotter);   // 0x008AB840',[(GT,1,'0x008AB890'),(LT,3,'0x00810EC0')],two,24,'constructor and GetLifeTime in Ego_r.pdb and FableWin.pdb, GetType in one of them; Ego_r.pdb layout (0x18 bytes): @0 +0x08, @1 +0x10'),
'CEventChildHurtGoToMother':('0x0128FA80','CEventChildHurtGoToMother(const CThing* child);              // 0x009156C0',[(GT,1,'0x00915700'),('virtual bool IsReadyToDie() const;',4,'0x00915710')],['CIntelligentPointer<const CThing> PChild;                   // +0x08'],16,'constructor, GetType and IsReadyToDie in one PDB; Ego_r.pdb layout (0x10 bytes): PChild +0x08'),
'CEventCutSceneAnimEvent':('0x0125C1CC','CEventCutSceneAnimEvent(const CCharString& event_name) : EventName(event_name) { }   // inline: 0x00694020 has it expanded',[(GT,1,'0x00692370')],['CCharString EventName;                                      // +0x08'],12,'constructor and GetType in one PDB; Ego_r.pdb layout (0x0C bytes): EventName +0x08'),
}
def mem(cls):
    t=open(SRC[{'CEventHeroHasBeenSpottedPickpocketing':'008ab7b0','CEventHeroHasBeenSpottedPickingLock':'008ab840'}[cls]]).read()
    return re.findall(r'^\s+CIntelligentPointer<CThing> (\w+);',t,re.M)
for c,(vt,ct,vs,ms,sz,note) in N.items():
    if any('@0' in m for m in ms):
        a=mem(c); assert len(a)==2,(c,a); f=lambda x:x.replace('@0',a[0]).replace('@1',a[1]); ms=[f(x) for x in ms]; note=f(note)
    G='FABLE_ENGINE_NENTITYEVENTS_'+c.upper()+'_H'; cs=c=='CEventCutSceneAnimEvent'
    o=f'''#ifndef {G}
#define {G}
// NEntityEvents::{c} : NEntityEvents::CEventBase, class table {vt} (five slots; those not declared here are the base's).
// Names: {note}.
// The destructor is implicit in the original: the deleting destructor destroys the member{'s' if len(ms)>1 else ''} and then stores only the class table of CEventBase, 0x0124F2C4.
// CEventBase is the five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty destructor.{' Needs FABLE_RETAIL_CCHARSTRING.' if cs else ' Needs FABLE_RETAIL_CINTELLIGENTPOINTER.'}
#include "rebuild_abi.h"
{BASE}#include "{'fable_string.h' if cs else 'engine/CIntelligentPointer.h'}"
{'' if cs else 'class CThing;'+chr(10)}namespace NEntityEvents {{
class {c} : public CEventBase {{
public:
    {ct}
'''
    for v,s,a in vs: o+=f'    {v:<58}// slot {s}, {a}\n'
    o+='private:\n'+''.join('    '+m+'\n' for m in ms)+'};\n}\n'+f'FABLE_STATIC_ASSERT(sizeof(NEntityEvents::{c}) == {sz:#x});\n#endif // {G}\n'
    open(f'{I}/hdr/NEntityEvents_{c}.h','w').write(o)
def sub(t,a,b):
    assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
def sw(c,vt): return f'''#ifdef FABLE_RETAIL_{c.upper()}_CANONICAL_BASE
// Retail opt-in: CEventBase with its five slots and the inline empty destructor (class table 0x0124F2C4) from NEntityEvents_CEventCreatureCharging.h; the
// overrides of the class table {vt} are declared and the destructor is implicit, as in the original.
'''+BASE+'#else\n#include "engine/NEntityEvents_CEventHitBase.h"\n#endif\n'
def rd(c): return open(f'{W}/include/engine/NEntityEvents_{c}.h').read()
t=rd('CEventDied'); t=sub(t,'#include "engine/NEntityEvents_CEventHitBase.h"\n',sw('CEventDied','0x0125AAF4'))
t=sub(t,'#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31\n','#if defined(FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31) || defined(FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE)\n')
t=sub(t,'    CEventDied(CThing* killed_by, CThing* dead_body);\n','''    CEventDied(CThing* killed_by, CThing* dead_body);
#ifdef FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE
    virtual EEventType GetType() const;                      // slot 1, 0x00669350
    virtual void OnAdd(const CTCEntityEvents& events);       // slot 2, 0x008115A0
#endif
'''); n=[i for i,l in enumerate(rd('CEventDied').split('\n'),1) if l.startswith('FABLE_STATIC_ASSERT(')][0]
t=sub(t,'FABLE_STATIC_ASSERT(sizeof',f'FABLE_STATIC_ASSERT_AT({n}, sizeof'); t=t.replace('#include "engine/CIntelligentPointer.h"\nnamespace','#include "engine/CIntelligentPointer.h"\nclass CThing;\nnamespace')
open(I+'/hdr/NEntityEvents_CEventDied.h','w').write(t)
t=rd('CEventFiredShot'); t=sub(t,'#include "engine/NEntityEvents_CEventHitBase.h"\n',sw('CEventFiredShot','0x0127F2C0'))
t=sub(t,'private:\n','''#ifdef FABLE_RETAIL_CEVENTFIREDSHOT_CANONICAL_BASE
    virtual EEventType GetType() const;                                  // slot 1, 0x008BFE60
    virtual long GetLifeTime() const;                                    // slot 3, 0x008BFE70
#endif
private:
'''); open(I+'/hdr/NEntityEvents_CEventFiredShot.h','w').write(t)
c='CEventHeroHasBeenSpottedStealing'; h=rd(c); t=sub(h,'#include "engine/NEntityEvents_CEventHitBase.h"\n',sw(c,'0x012781E0'))
t=sub(t,'#ifdef FABLE_RETAIL_DEED_FRAME_PASS29\n',f'#if defined(FABLE_RETAIL_DEED_FRAME_PASS29) || defined(FABLE_RETAIL_{c.upper()}_CANONICAL_BASE)\n')
t=sub(t,f'    virtual ~{c}();\n',f'#ifndef FABLE_RETAIL_{c.upper()}_CANONICAL_BASE\n    virtual ~{c}();\n#endif\n')
for i,l in enumerate(h.split('\n'),1):
    if l.startswith('FABLE_STATIC_ASSERT('): t=sub(t,l,l.replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({i}, '))
t=sub(t,'#include "engine/NEntityEvents_EEventType.h"\n',''); t=sub(t,f'#ifdef FABLE_RETAIL_{c.upper()}_CANONICAL_BASE\n// Retail','#include "engine/NEntityEvents_EEventType.h"\n'+f'#ifdef FABLE_RETAIL_{c.upper()}_CANONICAL_BASE\n// Retail')
open(f'{I}/hdr/NEntityEvents_{c}.h','w').write(t)
def top(a):
    o=[]; skip=False
    for l in open(SRC[a]).read().split('\n'):
        if not l.startswith('//'): break
        if re.match(r'// (Model|Plan phase|Label)',l): skip=True; continue
        if skip and re.match(r'//   ',l): continue
        skip=False; o.append(l)
    return o
P='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'
C='#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE   // the copy constructor of the intelligent pointer is out of line in retail\n'
T='''#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
'''
def ctor(a,c,sw_,hdr=None):
    m=re.search(r'^'+c+'::'+c+r'\(.*?^\}',open(SRC[a]).read(),re.S|re.M); assert m,(a,c)
    o='\n'.join(top(a))+'\n'+T+P+(f'#define {sw_}\n' if sw_ else '')+f'#include "engine/NEntityEvents_{hdr or c}.h"\nnamespace NEntityEvents {{\n{m[0]}\n}}\n'
    open(f'{I}/src/{a}.cpp','w').write(o)
def gdel(a,c,sw_,s=False):
    o='\n'.join(top(a))+'\n'+(P+C if not s else '#define FABLE_RETAIL_CCHARSTRING\n')+(f'#define {sw_}\n' if sw_ else '')+f'''#include "engine/NEntityEvents_{c}.h"
namespace {{
// Scaffolding, not retail: the compiler writes the class table and the deleting destructor in it where an object is made.
void* MakeOne(const NEntityEvents::{c}& event)
{{
    return new NEntityEvents::{c}(event);
}}
}}
'''
    open(f'{I}/src/{a}.cpp','w').write(o)
D='FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE'; F='FABLE_RETAIL_CEVENTFIREDSHOT_CANONICAL_BASE'; H='FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE'; R='FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE'
ctor('00669300','CEventDied',D); gdel('00669360','CEventDied',D)
ctor('006a0750','CEventItemUsed',R,'CEventTriggered'); ctor('0083cf20','CEventTriggered',R)
ctor('0084af90','CEventTalkedTo',''); ctor('0084b080','CEventOpenedChest',''); ctor('0084b100','CEventTalkedToAnyone',''); gdel('0084b150','CEventTalkedToAnyone','')
ctor('0087fed0','CEventKillLocked','FABLE_RETAIL_CEVENTKILLLOCKED_CANONICAL_BASE')
for a,b,c,s in(('008ab7b0','008ab810','CEventHeroHasBeenSpottedPickpocketing',''),('008ab840','008ab8a0','CEventHeroHasBeenSpottedPickingLock',''),('008ab8d0','008ab930','CEventHeroHasBeenSpottedStealing',H),('008bfe20','008bfe80','CEventFiredShot',F),('009156c0','00915720','CEventChildHurtGoToMother','')): ctor(a,c,s); gdel(b,c,s)
gdel('006957e0','CEventCutSceneAnimEvent','',True)
