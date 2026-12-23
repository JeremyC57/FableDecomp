"""dt2.py : 0073d860 (as 00743000) and 00743780 (the deleting destructor from an implicit destructor)"""
import os
exec(open(os.environ['KEEP']+'/MODES_1/dt.py').read().split("if __name__")[0])
a='0073d860'
sub(a,r'(?ms)^class CAnimFilterBase \{.*?^\};[^\n]*\n',INC)
sub(a,r'(?m)^(class CAnimFilterOfGroup : public CAnimFilterBase \{ public:[^\n]*\n)',re.search(r'(?m)^class CAnimFilterOfGroup : public CAnimFilterBase \{ public:[^\n]*\n',rd(a)).group(0)+FV)
ed(a,('    ~CModeBase() { }\n',''),('    virtual void v00();\n    CThing*            ParentThing;',V+'    CThing*            ParentThing;'),
  ('struct CModeBase {                                   // CTCC','class CTCCreatureModeManager { public:\nstruct CModeBase {                                   // CTCC'),('// +0x18\n};\n','// +0x18\n};\n};\n'),
  ('CModeStandBase : CModeBase {','CModeStandBase : CTCCreatureModeManager::CModeBase {'),('    ~CModeStandBase();\n','    virtual ~CModeStandBase();                       // slot 0  0x00863110, calls this\n'))
leaf(a,'??1CModeStandBase@@UAE@XZ','...@@QAE@XZ','Ego_r 0x00525F00, FableWin 0x01DD6520')
a='00743780';x=rd('00742fd0');x=x[x.index('#include <stdlib.h>'):x.index('struct __declspec(novtable)')].rstrip()
x=x.replace('namespace NCreatureMode {','').rstrip()
t=rd(a);i=t.index('// Shape:')
wr(a,t[:i]+'''// Shape: the destructor is the implicit one (no store of the derived vtable): the spline's control points are freed, then ~CModeBase is
//   expanded. The class is abstract (GetType), so a derived class in an anonymous namespace is constructed to make VC7.1 emit the vtable and with
//   it this deleting destructor (pick-any).
'''+x+'''

namespace NCreatureMode {
class CModeDragonFlyingBase : public CTCCreatureModeManager::CModeBase { public:   // vtable 0x01268658
    CModeDragonFlyingBase() { }
    // slot 0: the implicit destructor, 0x00743780
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D70A0
    CCardinalSpline FlightSpline;               // +0x1c
    float SplinePercentageComplete;
    float LegAnimAlpha;
};
}

namespace {
// Fidelity: scaffolding, not retail. Internal to this object, never called.
struct __declspec(novtable) CConcreteMode : NCreatureMode::CModeDragonFlyingBase {
    virtual unsigned long GetType() const { return 0; }
};
void* ReferenceModeDragonFlyingBase() { return new CConcreteMode; }
}
''')
leaf(a,'??_GCModeDragonFlyingBase@NCreatureMode@@UAEPAXI@Z','...@@QAEPAXI@Z','FableWin and Ego_r list the slot under ??_E / ??_G of this class')
