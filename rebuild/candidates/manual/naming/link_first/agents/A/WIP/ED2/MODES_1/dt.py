"""dt.py : 00861e00 declared destructor; destructor rows 00743000 00742fd0 0073a5d0 under their PDB names (virtual)"""
import os
exec(open(os.environ['KEEP']+'/MODES_1/names.py').read().split("R='0073eac0")[0])
V='''    virtual ~CModeBase() { }                                                                   // slot 0  0x00739EE0
    virtual unsigned long GetType() const = 0;                                                 // slot 1
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x00739E40
    virtual void FrameUpdate();                                                                // slot 3  0x0073AC50
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00739E50
    virtual void OnActivate();                                                                 // slot 5  0x0073AAC0
    virtual void OnDeactivate();                                                               // slot 6  0x00739E60
    virtual float GetMovementSpeed(const C3DVector &, const C3DVector &, EMovementType) const; // slot 7  0x00739E70
    virtual bool IsIdleMode() const;                                                           // slot 8  0x00739E80
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;                                 // slot 9  0x00739E90
    virtual bool IsHoldWeaponWithBothHands() const;                                            // slot 10  0x0073A9F0
    virtual bool IsRemoveOnDeactivate() const;                                                 // slot 11  0x00739EA0
'''
INC='''class C3DVector;
class CAnimateThing;
class CAnimationEntry;
enum EMovementType;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#include "engine/CAnimFilterBase.h"
'''
FV='''    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
'''
def sub(a,rx,n,c=1):
    t=rd(a);t2,k=re.subn(rx,lambda m:n,t)
    if k!=c: print(a,'sub',k,rx[:60]);return
    wr(a,t2)
def leaf(a,name,was,src):
    t=rd(a);L='// Leaf: %s\n// Respell (editor ED2, 2026-12-23): was %s; the destructor is virtual: %s. Same bytes.\n'%(name,was,src)
    t2,k=re.subn(r'(?m)^// Leaf: .*\n',lambda m:L,t,1)
    if not k: i=t.index('\n')+1;t2=t[:i]+L+t[i:]
    wr(a,t2)
if __name__=='__main__':
    ed('00861e00',(re.search(r'    // slot 0: the implicit destructor, 0x00863110\n',rd('00861e00')).group(0),'    virtual ~CModeStandBase();                                                                 // slot 0  0x00863110, calls 0x0073D860\n'))
    for a in ('00743000','00742fd0','0073a5d0'):
        sub(a,r'(?ms)^class CAnimFilterBase \{.*?^\};[^\n]*\n',INC)
        sub(a,r'(?m)^(class CAnimFilterOfGroup : public CAnimFilterBase \{ public:[^\n]*\n)',re.search(r'(?m)^class CAnimFilterOfGroup : public CAnimFilterBase \{ public:[^\n]*\n',rd(a)).group(0)+FV)
    ed('00743000',('    ~CModeBase() { }\n',''),('    virtual void v00();\n    CThing*            ParentThing;',V+'    CThing*            ParentThing;'),
      ('struct CModeBase {                                   // CTCC','class CTCCreatureModeManager { public:\nstruct CModeBase {                                   // CTCC'),('// +0x18\n};\n','// +0x18\n};\n};\n'),
      ('CModeDragonFlyingBase : CModeBase {','CModeDragonFlyingBase : CTCCreatureModeManager::CModeBase {'),('    ~CModeDragonFlying();\n','    virtual ~CModeDragonFlying();                    // slot 0  0x00743880, calls this\n'))
    ed('00742fd0',('    ~CModeBase() { }\n',''),('    virtual void v00();\n    CThing* Parent',V+'    CThing* Parent'),('namespace CTCCreatureModeManager {\nclass','class CTCCreatureModeManager { public:\nclass'),
      ('// +0x18\n};\n}\n','// +0x18\n};\n};\n'),('    ~CModeDragonFlyingBase();\n','    virtual ~CModeDragonFlyingBase();           // slot 0  0x00743780, which expands it\n'))
    ed('0073a5d0',('    ~CModeBase() { }\n',''),('    virtual void v00();\n    long m_type; ',V+'    long m_type; '),('struct CModeBase {  ','class CTCCreatureModeManager { public:\nstruct CModeBase {  '),
      ('// +0x18\n};\n','// +0x18\n};\n};\n'))
    t=rd('0073a5d0');i=t.index('struct __declspec(novtable)');wr('0073a5d0',t[:i]+'''namespace NCreatureMode {
struct __declspec(novtable) CModeDragonBase : CTCCreatureModeManager::CModeBase {   // vtable 0x012684E0
    CAnimFilterOfGroup  Filter;             // +0x1c
    CIntelligentPointer PTarget;            // +0x28
    virtual ~CModeDragonBase();             // slot 0  0x00741D60, which expands it
};

CModeDragonBase::~CModeDragonBase()
{
}
}
''')
    leaf('00743000','??1CModeDragonFlying@NCreatureMode@@UAE@XZ','...@@QAE@XZ','Ego_r 0x007561F0, FableWin 0x024BFCA0')
    leaf('00742fd0','??1CModeDragonFlyingBase@NCreatureMode@@UAE@XZ','...@@QAE@XZ','FableWin 0x024BFBC0')
    leaf('0073a5d0','??1CModeDragonBase@NCreatureMode@@UAE@XZ','the made-up ??1CModeWithTwoFilters_0073a5d0@@QAE@XZ','FableWin 0x024C0C70')
