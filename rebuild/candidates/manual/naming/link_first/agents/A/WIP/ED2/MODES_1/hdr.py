"""hdr.py : after edits.patch: the 20 rows take CModeBase, CCharString and CAnimFilterOfGroup from the shared headers (form of the landed 0x008EAC40) instead of local copies"""
import os,sys
exec(open(os.environ['KEEP']+'/MODES_1/dt.py').read().split("if __name__")[0])
def pro(dtor=0,filt=1,nocont=0,extra=(),inc=()):
    d=['CCHARSTRING']+(['CCHARSTRING_GETCRC_INLINE'] if filt else [])+'CDEFSTRINGTABLE CCLASS BASE_OBJECT CTHING CTCBASE CINTELLIGENTPOINTER C3DVECTOR'.split()
    if filt: d+=['CANIMFILTEROFGROUP_INLINE_CTOR','CANIMFILTERBASE_SIZE_PASS27']
    d+=['CMODEBASE_CTOR','CMODEBASE_VIRTUALS']
    if dtor: d+=['CMODEBASE_INLINE_DTOR']
    if filt: d+=['DRAGONBASE_LIFETIME_PASS29']
    if nocont: d+=['CTCCREATUREMODEMANAGER_NO_CONTAINERS']
    i=['fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CIntelligentPointer.h','engine/CTCCreatureModeManager.h']+(['engine/CAnimFilterOfGroup.h'] if filt else [])+list(inc)
    return '// Shared headers (editor ED2, 2026-12-23): CModeBase%s from engine/, with the slots of the vtables; were local classes.\n'%(', CCharString and CAnimFilterOfGroup' if filt else ' and CCharString')+''.join('#define FABLE_RETAIL_%s\n'%x for x in d+list(extra))+''.join('#include "%s"\n'%x for x in i)
TD='typedef CTCCreatureModeManager::CModeBase CModeBase;\n'
def code(t): # offset of the first line that is neither comment nor empty
    i=0
    for l in t.split('\n'):
        if l.strip() and not l.startswith('//'): return i
        i+=len(l)+1
def head(a,p,start=None,end=TD,keep=''):
    t=rd(a);i=code(t) if start is None else t.index(start);j=t.index(end)+len(end)
    c=t[:i].rstrip('\n')+'\n';wr(a,c+p+keep+'\n'+t[j:].lstrip('\n'))
def sp(a): # the shared CCardinalSpline
    t=rd(a);i=t.index('template <class T> struct CArrayAllocProxy');j=t.index('};\n',t.index('class CCardinalSpline'))+3;wr(a,t[:i]+'#include "engine/CCardinalSpline.h"\n'+t[j:])
USE='typedef CTCCreatureModeManager::CModeBase CModeBase;\n'
LOC='''// Shared header (editor ED2, 2026-12-23): CModeBase from engine/CTCCreatureModeManager.h, with the slots of the vtables; was a local class. The local
// CCharString stays: retail reads the literal "" (0x0122D70E) and NullChar (0x0129AAF4) here, and the row's own proof names both by the literal.
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
'''
def loc(a): # only CModeBase from the header
    t=rd(a);i=t.index('class CTCCreatureModeManager { public:');j=t.index(TD);wr(a,t[:i]+LOC+t[j:])
def own(a):
    if a in('008d7de0','00741fe0'): loc(a);return
    if a=='00741db0':
        loc(a);t=rd(a);i=t.index('struct SCountBlock {');j=t.index('namespace NCreatureMode {');t=t[:i]+'''// ~CModeBase as retail expands it (its copy 0x00739E20); the header holds the filter as bytes.
inline CTCCreatureModeManager::CModeBase::~CModeBase() { ((CAnimFilterOfGroup*)WeaponBasedFilter)->CAnimFilterOfGroup::~CAnimFilterOfGroup(); }

'''+t[j:]
        wr(a,t.replace('#define FABLE_RETAIL_CMODEBASE_CTOR\n','#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY\n#define FABLE_RETAIL_CMODEBASE_CTOR\n'));return
    if a=='0073eac0':
        head(a,pro(dtor=1),end='CModeBase::CModeBase(CThing& thing)\n')
        t=rd(a);i=t.index('    : ParentThing(&thing)');wr(a,t[:i]+'CTCCreatureModeManager::CModeBase::CModeBase(CThing& parent_thing)\n'+t[i:])
        ed(a,('ParentThing(&thing)','ParentThing(parent_thing)'),('(CModeBase* mode)','(CTCCreatureModeManager::CModeBase* mode)'),('mode->CModeBase::~','mode->CTCCreatureModeManager::CModeBase::~'))
    if a in('00740820','008d7de0'): head(a,pro(),keep=USE)
    if a=='00861e00':
        t=rd(a);i=code(t);wr(a,t[:i]+pro(filt=0,nocont=1,extra=['CMODESTANDBASE','CMODESTANDBASE_ACTIVATE','CMODESTANDBASE_DEACTIVATE','CMODESTANDBASE_PASS22_VTABLE'],inc=['engine/CModeStandBase.h'])+'\n'+t[t.index('CModeStandBase::CModeStandBase(CThing& parent)\n'):])
    if a=='0073fdb0':
        t=rd(a);k=t[t.index('class CAnimFilterOf2Groups : public'):];head(a,pro(filt=0,nocont=1).replace('#define FABLE_RETAIL_CMODEBASE_CTOR','#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27\n#define FABLE_RETAIL_CMODEBASE_CTOR'),keep=USE+'#include "engine/CAnimFilterBase.h"\n');t=rd(a);i=t.index('#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   //');wr(a,t[:i]+k)
    if a in('008d9220','008d92c0'):
        t=rd(a);i=t.index('class C3DVector;\nclass CAnimFilterBase;');j=t.index(TD);wr(a,t[:i]+'''#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
'''+t[j:]);ed(a,('ParentThing->PeekTC','ParentThing.PeekTC'))
    if a in('008d7cd0','00741fe0'): head(a,pro(),keep=USE)
    if a=='007437c0': head(a,pro(dtor=1),keep=USE);sp(a)
    if a in('007438a0','008ddfb0'): head(a,pro(dtor=1),keep=USE);sp(a)
    if a=='008e1150':
        t=rd(a);k=t[t.index('extern "C" void __cdecl free'):t.index('class CTCCreatureModeManager { public:')];head(a,pro(dtor=1),keep='#include "engine/C3DVector.h"\nclass CCreatureActionBase;\n'+k+USE)
    if a=='00741db0':
        head(a,pro(dtor=1,extra=['CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY']),keep=USE);t=rd(a);i=t.index('struct SCountBlock {');j=t.index('namespace NCreatureMode {');wr(a,t[:i]+t[j:])
    if a=='00742a40':
        t=rd(a);i=code(t);wr(a,t[:i]+pro(filt=0,nocont=1)+'''
namespace NCreatureMode {
class CModeKnockedDown : public CTCCreatureModeManager::CModeBase { public:
    CModeKnockedDown(CThing& thing);                   // 0x00740820
    virtual unsigned long GetType() const;             // 0x007408A0
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
private:
    unsigned char _body[0x28 - 0x1c];                  // the CAnimFilterOfGroup; sizeof(CModeKnockedDown) = 0x28
};

CTCCreatureModeManager::CModeBase* __fastcall CModeKnockedDown::Alloc(CThing& owner)
{
    return new CModeKnockedDown(owner);
}
}
''')
    if a in('00743000','00742fd0','0073a5d0','00743780'):
        t=rd(a);i=code(t);j=t.index({'0073a5d0':'namespace NCreatureMode {'}.get(a,'namespace NCreatureMode {'));x=t[:i]+pro(dtor=1,inc=[] if a=='0073a5d0' else ['engine/CCardinalSpline.h'])+('class CCreatureActionBase;\n' if a=='00743000' else '')+'\n'+t[j:]
        x=x.replace('    CIntelligentPointer PTarget;            // +0x28','    CIntelligentPointer<CThing> PTarget;    // +0x28');wr(a,x)
        if a=='00743780': ed(a,('    CModeDragonFlyingBase() { }\n','    CModeDragonFlyingBase(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }\n'),('CConcreteMode : NCreatureMode::CModeDragonFlyingBase {\n','CConcreteMode : NCreatureMode::CModeDragonFlyingBase {\n    CConcreteMode(CThing& thing) : NCreatureMode::CModeDragonFlyingBase(thing) { }\n'),('ReferenceModeDragonFlyingBase() { return new CConcreteMode; }','ReferenceModeDragonFlyingBase(CThing& thing) { return new CConcreteMode(thing); }'))
    if a=='008d70a0':
        t=rd(a);i=t.index('class CTCCreatureModeManager { public:');j=t.index('namespace NCreatureMode {');wr(a,t[:i]+'''#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
'''+t[j:]);t=rd(a).replace('CThingCreatureBase* creature = ParentThing;','CThingCreatureBase* creature = (CThingCreatureBase*)&ParentThing;').replace('CThingCreatureBase* parent = ParentThing;','CThingCreatureBase* parent = (CThingCreatureBase*)&ParentThing;');wr(a,t)
for a in (sys.argv[1:] or '0073eac0 00740820 00861e00 0073fdb0 008d7de0 008d9220 008d92c0 008d7cd0 00741fe0 007437c0 007438a0 008e1150 00741db0 008ddfb0 00742a40 008d70a0 00743000 00742fd0 00743780 0073a5d0'.split()):
    try: own(a)
    except Exception as x: print(a,'ERROR',x)

if not sys.argv[1:]:
    for a,c in (('008d7cd0','CModeSleepBed'),('00741fe0','CModeStrafe')):
        t=rd(a);m=re.search(r'    // slot 0: the implicit destructor, (0x[0-9A-F]{8})\n',t[t.index('namespace NCreatureMode'):]);ed(a,(m.group(0),'    virtual ~%s();%s// slot 0  %s\n'%(c,' '*(78-len(c)),m.group(1))))
    _h='#include "engine/CCountedPointer.h"\n'
    for a in ('008e72d0','00867010'): ed(a,(_h,'#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // DeleteData is declared only: its row defines it\n'+_h))
