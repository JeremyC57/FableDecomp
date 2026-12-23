"""more.py : third step: 00741db0 008ddfb0 (after rs3_apply + dtors), 00742a40, 0073ea00, 008d70a0, 008e72d0, 008d7ca0"""
import re,sys
sys.argv=['x'];exec(open(__import__('os').environ['KEEP']+'/MODES_1/names.py').read().split("R='0073eac0")[0])
def cut(a,start,end,new=''):
    t=rd(a);i=t.find(start);j=t.find(end,i)
    if i<0 or j<0: print(a,'cut not found',start[:60]);return
    wr(a,t[:i]+new+t[j:])
MEM='''    CThing*            ParentThing;        // +4
    CAnimFilterOfGroup WeaponBasedFilter;  // +8
    long               FramesBeforeRemovingSelf;   // +0x14
    bool               Active;             // +0x18
'''
D=('    virtual ~CModeBase();  ','    virtual ~CModeBase() { }')
for a in ('00741db0','008ddfb0'):
    cut(a,'struct CBaseIntelligentPointer {','#include "engine/C3DVector.h"' ,'' if a=='008ddfb0' else '#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n\n')
    ed(a,('CModeBase(CThing* thing);','CModeBase(CThing& thing);'))
t=rd('00741db0');i=t.index('#include "engine/C3DVector.h"');j=t.index('class CTCCreatureModeManager {')
wr('00741db0',t[:i]+t[j:])
ed('00741db0',D,(re.search(r'    unsigned char _body\[0x18\];.*\n',rd('00741db0')).group(0),MEM),('CIntelligentPointerThing PTarget;     ','CIntelligentPointer<CThing> PTarget;  '),
 ('CModeDragonBase(CThing* thing, const','CModeDragonBase(CThing& thing, const'),('CModeDragonBase(&thing, "")','CModeDragonBase(thing, "")'),
 ('    CCountedPointer() : m_pObject(0), m_pCount(0) { }\n','    CCountedPointer() : m_pObject(0), m_pCount(0) { }\n    ~CCountedPointer();                    // 0x0048C5C0\n'))
ed('008ddfb0',('CModeDragonFlyingBase(CThing* thing) :','CModeDragonFlyingBase(CThing& thing) :'))
wr('00742a40',rd('00742a40')[:rd('00742a40').index('class CThing;')]+'''class CThing;
class CTCCreatureModeManager { public: class CModeBase; };

namespace NCreatureMode {
class CModeKnockedDown { public:
    unsigned char _body[0x28];       // sizeof(CModeKnockedDown) = 0x28
    CModeKnockedDown(CThing& thing);                   // 0x00740820
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
};

CTCCreatureModeManager::CModeBase* __fastcall CModeKnockedDown::Alloc(CThing& owner)
{
    return (CTCCreatureModeManager::CModeBase*)new CModeKnockedDown(owner);
}
}
''')
t=rd('0073ea00');i=t.index('class CDefStringTable { public:');h=t[:i].split('\n')
wr('0073ea00','''// CAnimFilterOf2Groups::operator()(const CAnimationEntry&) const -- vftable slot 0: the entry is accepted when the CRC of its group name
//   (global def string table) equals either of the filter's two stored group CRCs.
// Leaf: ??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073EA00, length 63 bytes; vftable 0x01267578 slot 0 (RTTI .?AVCAnimFilterOf2Groups@@).
//   Ego_r 0x007535E0 + FableWin 0x024B94F0 ??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z.
// Callees: CDefStringTable::GetStringCRC 0x009D4A20 on GDefStringTable 0x013CA828 (CDefString::GetCRC, inline here: the entry's GroupName
//   at +8, read again before the second lookup).
// Respell (editor ED2, 2026-12-23): was the made-up ?Accepts@CAnimFilterOf2Groups@@UAEJABUCAnimInfo@@@Z on row-local models; now the PDB member on
//   the shared headers, as its sibling 0x0073E940. Same bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include <string.h>
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterOf2Groups.h"

bool CAnimFilterOf2Groups::operator()(const CAnimationEntry& entry) const
{
    return entry.GroupName.GetCRC() == Group1CRC || entry.GroupName.GetCRC() == Group2CRC;
}
''')
ed('008d70a0',('// Leaf: ?AnimUpdate@CModeDragonFlyingBase@@QAEXAAVCAnimateThing@@@Z\n','// Leaf: ?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z\n'),
 ('// Retail: Fable.exe (TLC, VC7.1) @ 0x008D70A0','// Respell (editor ED2, 2026-12-23): the member is virtual and its class stands in NCreatureMode: Ego_r 0x00818410 and FableWin 0x02866D20\n//   ?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z; slot 2 of the vtables 0x01268658, 0x0126868C, 0x012686C8.\n//   Was ?AnimUpdate@CModeDragonFlyingBase@@QAEXAAVCAnimateThing@@@Z. Same bytes.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x008D70A0'))
cut('008d70a0','struct CModeBase {','{\n    CThingCreatureBase* creature','''class CTCCreatureModeManager { public:
struct CModeBase {
    virtual ~CModeBase();                                                                      // slot 0  0x00739EE0
    virtual unsigned long GetType() const = 0;                                                 // slot 1
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x00739E40
    CThingCreatureBase* ParentThing;           // +0x04
};
};
namespace NCreatureMode {
struct CModeDragonFlyingBase : CTCCreatureModeManager::CModeBase {
    virtual void AnimUpdate(CAnimateThing& animate);                                           // slot 2  0x008D70A0
};
}

void NCreatureMode::CModeDragonFlyingBase::AnimUpdate(CAnimateThing& animate)
''')
ed('008ddfb0',('    CModeDragonStrafe(CThing* thing, float','    CModeDragonStrafe(CThing& thing, float'),('CModeDragonStrafe::CModeDragonStrafe(CThing* thing, float','CModeDragonStrafe::CModeDragonStrafe(CThing& thing, float'),
 ('// Leaf: ??0CModeDragonStrafe\n','// Leaf: ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@MMMM@Z\n// Respell (editor ED2, 2026-12-23): was ...@PAVCThing@@MMMM@Z (CThing*); Ego_r 0x00820A50 and FableWin 0x02868990 have CThing&. Same bytes.\n'))
ed('008e72d0',('#include "engine/CAnimFilterBase.h"\n','''#include "engine/CAnimFilterBase.h"
class CAnimFilterOfGroup:public CAnimFilterBase {
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    // slot 2: the implicit destructor, 0x0073E970
private:CCharString Group;unsigned long GroupCRC;
public:
    CAnimFilterOfGroup(const CCharString&group):Group() {
        Group=group;GroupCRC=CCRC::Calc(0,group.GetAsCharArray(),group.GetLength());
    }
};
'''),('    virtual ~CModeBase();\n','    virtual ~CModeBase() { }                                                                   // slot 0  0x00739EE0\n'),
 ('    // Layout: ParentThing, WeaponBasedFilter, removal countdown and active state are unread.\n    unsigned char unobservedModeState[24];CModeBase(CThing&);\n',
  '    CModeBase(CThing&);                                                                        // 0x0073EAC0\nprotected:\n    CThing*ParentThing;CAnimFilterOfGroup WeaponBasedFilter;long FramesBeforeRemovingSelf;bool Active;\n'))
ed('008d7ca0',('    virtual ~CModeBase() {}\n','    virtual ~CModeBase();                                                                      // slot 0  0x00739EE0\n'),
 ('    // slot 0: the implicit destructor, 0x008E3570\n','    virtual ~CModeSitBase();                                                                   // slot 0  0x008E3570, calls 0x008D71D0\n'))
import re as _r
for a,c in (('008d7cd0','CModeSleepBed'),('00741fe0','CModeStrafe')):
    t=rd(a);m=_r.search(r'    // slot 0: the implicit destructor, (0x[0-9A-F]{8})\n',t[t.index('namespace NCreatureMode'):]);print(a,m and m.group(1));ed(a,(m.group(0),'    virtual ~%s();%s// slot 0  %s\n'%(c,' '*(78-len(c)),m.group(1))))
_h='#include "engine/CCountedPointer.h"\n'
for a in ('008e72d0','00867010'):
    t=rd(a);print(a,t.count(_h));ed(a,(_h,'#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // DeleteData is declared only: its row defines it\n'+_h))
