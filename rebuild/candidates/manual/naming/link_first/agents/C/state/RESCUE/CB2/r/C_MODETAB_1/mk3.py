exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_1/mk2.py').read())
import subprocess
def show(h): return subprocess.check_output(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode()
def puth(h,t,crlf): open(M+'inc/engine/'+h,'w',newline='').write(t.replace('\n','\r\n') if crlf else t)
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
def rh(r): return open(M+'head/'+r+'.cpp',newline='').read().replace('\r\n','\n')
def com(t): return ''.join(l+'\n' for l in t.split('\n')[:next(i for i,l in enumerate(t.split('\n')) if not l.startswith('//'))])
SB=''.join('#define FABLE_RETAIL_C%s\n'%k for k in ('MODEBASE_VIRTUALS','MODESTANDBASE','MODESTANDBASE_ACTIVATE','MODESTANDBASE_DEACTIVATE','MODESTANDBASE_PASS22_VTABLE'))
STR='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE\n#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR\n'
# --- CModeSitFloor
h='NCreatureMode_CModeSitFloor.h'; t=show(h); cr='\r\n' in t; t=t.replace('\r\n','\n')
W='FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_CTORS'
t=one(t,'#ifdef FABLE_RETAIL_NCREATUREMODE_CMODESITBENCH_PASS27\n#include "engine/CAnimFilterOfGroup.h"\n#endif\n','#if defined(FABLE_RETAIL_NCREATUREMODE_CMODESITBENCH_PASS27) || defined(%s)\n#include "engine/CAnimFilterOfGroup.h"\n#endif\n'%W)
t=one(t,'''    CModeSitFloor(CThing& thing, const CCharString& group);              // 0x008AC3C0
    virtual ~CModeSitFloor();
''','''    CModeSitFloor(CThing& thing, const CCharString& group);              // 0x008AC3C0
#ifdef %s
    // Opt-in (account C, 2026-12-24, rows 0x0073FF70 / 0x008AC3C0, which emit the class table 0x01267BBC): FableWin.pdb ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@@Z,
    // the typed Filter, and no user-declared destructor (retail's deleting destructor 0x00740010 expands it, as for CModeSitBench below). Same layout.
    CModeSitFloor(CThing& thing);                                        // 0x0073FF70
#else
    virtual ~CModeSitFloor();
#endif
'''%W)
i=t.index('class CModeSitFloor : public'); j=t.index('    unsigned char Filter[0xc];',i); k=t.index('\n',j)+1
t=t[:j]+'#ifdef %s\n    CAnimFilterOfGroup Filter;                                           // +0x2c\n#else\n'%W+t[j:k]+'#endif\n'+t[k:]
puth(h,t,cr)
FL='''#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_GETANIMFILTER
#define %s
'''%W
c=com(rh('0073ff70')); w('0073ff70',c+FL+STR+'''#include "engine/NCreatureMode_CModeSitFloor.h"
namespace NCreatureMode {
CModeSitFloor::CModeSitFloor(CThing& thing)
    : CModeSitBase(thing), Filter("SIT_FLOOR")
{
}
}
''')
c=com(rh('008ac3c0')); w('008ac3c0',c+FL+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR
#include "engine/NCreatureMode_CModeSitFloor.h"
namespace NCreatureMode {
CModeSitFloor::CModeSitFloor(CThing& thing, const CCharString& group)
    : CModeSitBase(thing)
    , Filter(group)
{
}
}
''')
# --- CModeDrained
h='NCreatureMode_CModeDrained.h'; t=show(h); cr='\r\n' in t; t=t.replace('\r\n','\n'); W='FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTORS'
t=one(t,' virtual ~CModeDrained();\n','''#ifdef %s
    // Opt-in (account C, 2026-12-24, rows 0x007413C0 / 0x00868220, which emit the class table 0x01268234): FableWin.pdb ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@@Z
    // and no user-declared destructor (retail's deleting destructor 0x00741490 expands it). Same layout.
    CModeDrained(CThing& thing);                                         // 0x007413C0
#else
 virtual ~CModeDrained();
#endif
'''%W); puth(h,t,cr)
r='007413c0'; t=open(M+'e/'+r+'.cpp').read(); t=one(t,'#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n#include "engine/CAnimFilterOfGroup.h"\n#include "engine/CIntelligentPointer.h"\n','#define %s\n'%W)
t=re.sub(r'(?m)^#include "engine/CThing.h".*\n',lambda m:m[0]+'#include "engine/NCreatureMode_CModeDrained.h"\n',t); t,n=re.subn(r'(?s)class CModeDrained : public CModeStandBase \{.*?\n\};\n+','',t); assert n==1; w(r,t)
t=rh('00868220'); i=t.index('#include "fable_compiler.h"')
w('00868220',t[:i]+'''#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTOR
#define %s
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
'''%W+SB+STR+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDrained.h"

namespace NCreatureMode {
CModeDrained::CModeDrained(CThing& thing, CThing& drainer)
    : CModeStandBase(thing)
    , Filter("DRAINED")
    , PDrainer(&drainer)
{
    CTCCreatureModeManager* modes;
    drainer.GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    DrainerMode = modes->GetCurrentMode().GetType();
}
}
''')
# --- CModeChargeForcePush, CModeScripted
hdr('CModeChargeForcePush',0x78,ct('CModeChargeForcePush','00741730')+'    CModeChargeForcePush(CThing& thing, bool only_hit_enemies);          // 0x008BD7F0\n'+v('007417B0',GT,1)+v('008DFF50','void FrameUpdate()',3)+v('007417C0',GA,4)+v('008D6960','void OnActivate()',5)+v('008D6980','void OnDeactivate()',6)+FI+'    bool OnlyHitEnemies;                                                 // +0x74\n','// Table 0x01268328; names Ego_r.pdb + FableWin.pdb.\n')
hdr('CModeScripted',0x74,ct('CModeScripted','0073EE30')+'''#ifdef FABLE_RETAIL_CMODESCRIPTED_CTOR_NAME
    CModeScripted(CThing& thing, const CCharString& name) : CModeStandBase(thing), Filter(name) { }   // expanded in retail 0x008A1A10
#endif
'''+v('0073EEB0',GT,1)+v('0073EEC0',GA,4)+FI,'// Table 0x01267670; names Ego_r.pdb + FableWin.pdb.\n')
for r,c in (('00741730','CModeChargeForcePush'),('0073ee30','CModeScripted')):
    f=M+'e/'+r+'.cpp'; t=open(f,newline='').read().replace('\r\n','\n')
    for k in SB.split('\n'):
        if k: t=t.replace(k+'\n','')
    t=one(t,'#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n#include "engine/CAnimFilterOfGroup.h"\n','#include "engine/NCreatureMode_%s.h"\n'%c)
    t,n=re.subn(r'(?s)class %s : public CModeStandBase \{.*?\n\};\n+'%c,'',t); assert n==1; open(f,'w').write(t)
c=com(rh('008bd7f0')); w('008bd7f0',c+'#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n'+STR+'''#include "engine/NCreatureMode_CModeChargeForcePush.h"
namespace NCreatureMode {
CModeChargeForcePush::CModeChargeForcePush(CThing& thing, bool only_hit_enemies)
    : CModeStandBase(thing)
    , Filter("FORCE_PUSH")                     // literal @ 0x01268358
    , OnlyHitEnemies(only_hit_enemies)
{
}
}
''')
t=rh('008a1a10'); t=one(t,'#define FABLE_RETAIL_CMODESTANDBASE\n','#define FABLE_RETAIL_CMODESCRIPTED_CTOR_NAME\n')
t=one(t,'#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n#include "engine/CAnimFilterOfGroup.h"\n','#include "engine/NCreatureMode_CModeScripted.h"\n')
t,n=re.subn(r'(?s)namespace NCreatureMode \{\nstruct CModeScripted : CModeStandBase \{.*?\n\};\n\}\n','',t); assert n==1; w('008a1a10',t)
# --- 0093b1d0 keeps its frame-critical local classes; the mode classes in it get their whole virtual list
t=rh('0093b1d0')
t=one(t,'''    class CModeBase {
    public:
        virtual ~CModeBase();
    };
''','''    class CModeBase {                                   // table 0x012673CC, 12 slots, as engine/CTCCreatureModeManager.h
    public:
        virtual ~CModeBase();
        virtual unsigned long GetType() const = 0;
        virtual void AnimUpdate(CAnimateThing& animation);
        virtual void FrameUpdate();
        virtual const CAnimFilterBase& GetAnimFilter() const;
        virtual void OnActivate();
        virtual void OnDeactivate();
        virtual float GetMovementSpeed(const C3DVector& direction, const C3DVector& facing, EMovementType type) const;
        virtual bool IsIdleMode() const;
        virtual bool IsAllowingPlayerSpecialMovementMoves() const;
        virtual bool IsHoldWeaponWithBothHands() const;
        virtual bool IsRemoveOnDeactivate() const;
    };
''')
t=one(t,'class CTCCreatureModeManager {\npublic:\n','class CAnimateThing;\nenum EMovementType { };\nclass CTCCreatureModeManager {\npublic:\n')
i=t.index('enum EAIActionRepeat { };\nenum EMovementType { };\n'); t=t.replace('enum EAIActionRepeat { };\nenum EMovementType { };\n','enum EAIActionRepeat { };\n')
t=one(t,'''    CModeSitBase(CThing& thing);                        // 0x008D7CA0
''','''    CModeSitBase(CThing& thing);                        // 0x008D7CA0
    virtual void AnimUpdate(CAnimateThing& animation);  // slot 2, 0x008D6AC0
    virtual void FrameUpdate();                         // slot 3, 0x008D6C80
    virtual void OnActivate();                          // slot 5, 0x008D6580
''')
t=one(t,'''    virtual ~CModeSitFloor();
};''','''    virtual ~CModeSitFloor();
    virtual unsigned long GetType() const;              // slot 1, 0x0073FFF0
    virtual const CAnimFilterBase& GetAnimFilter() const;   // slot 4, 0x00740000
};''')
w('0093b1d0',t)
t=open(M+'e/0093b1d0.cpp').read()
t=one(t,'''    CAnimFilterBase() { }
    virtual ~CAnimFilterBase() { }
    virtual bool operator()(const CAnimationEntry& entry) const = 0;
''','''    CAnimFilterBase() { }                               // table 0x0122FFCC: operator(), Clone, destructor (engine/CAnimFilterBase.h)
    virtual bool operator()(const CAnimationEntry& entry) const = 0;
    virtual CAnimFilterBase* Clone() const = 0;
    virtual ~CAnimFilterBase() { }
''')
t=one(t,'''class CAnimFilterAnyGroup : public CAnimFilterBase {
public:
    virtual bool operator()(const CAnimationEntry& entry) const;
''','''class CAnimFilterAnyGroup : public CAnimFilterBase {
public:
    virtual bool operator()(const CAnimationEntry& entry) const;   // 0x008350D0
    virtual CAnimFilterBase* Clone() const;
''')
t=one(t,'''        GroupCRC = CCRC::Calc(0, group.GetPString(), group.GetLength());
    }
    virtual bool operator()(const CAnimationEntry& entry) const;
''','''        GroupCRC = CCRC::Calc(0, group.GetPString(), group.GetLength());
    }
    virtual bool operator()(const CAnimationEntry& entry) const;   // 0x0073E9A0
    virtual CAnimFilterBase* Clone() const;
''')
w('0093b1d0',t)
