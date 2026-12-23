# burn.py: 0x00743990 and 0x008E1580, the two constructors of CModeDragonStrafeBurninate: base and members from the shared headers, the slots of table 0x01268718, PDB names
import glob,re
PRO='''// Shared headers (editor ED2, 2026-12-23): CModeDragonFlying, CModeBase, CIntelligentPointer, CCharString and CAnimFilterOfGroup from engine/; were local classes.
//   The class itself stays local: engine/NCreatureMode_CModeDragonStrafeBurninate.h declares its destructor, but both PDBs flag it as compiler-generated,
//   and slot 0 of table 0x01268718 (0x00743A40) holds it expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_INLINE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_DRAGON_FLYING_PROTECTED_PASS30
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NCreatureMode_CModeDragonFlying.h"

namespace NCreatureMode {

class CModeDragonStrafeBurninate : public CModeDragonFlying {   // vtable 0x01268718; slot 0: the implicit destructor, 0x00743A40
public:
    CModeDragonStrafeBurninate(CThing& thing);                                                 // 0x00743990
    CModeDragonStrafeBurninate(CThing& thing, std::vector<C3DVector>& points, const C3DVector& previous_point,
                               float burn_start_percentage, float burn_stop_percentage,
                               C3DVector& flame_start_pos, C3DVector& flame_end_pos);          // 0x008E1580
    virtual unsigned long GetType() const;                                                     // slot 1  0x00743A20
    virtual void FrameUpdate();                                                                // slot 3  0x008DE080
    virtual const CAnimFilterBase& GetAnimFilter() const;                                      // slot 4  0x00743A30
    virtual void OnActivate();                                                                 // slot 5  0x008DC6C0
    virtual void OnDeactivate();                                                               // slot 6  0x008DCB00
private:
    long                        Timer;                 // +0x94
    CIntelligentPointer<CThing> PBeamWeaponEffect;     // +0x98
    long                        LastExplodeFrame;      // +0xa0
    C3DVector                   FlameStartPos;         // +0xa4
    C3DVector                   FlameEndPos;           // +0xb0
    bool                        FlameActive;           // +0xbc
    float                       FlameStartPercentage;  // +0xc0
    float                       FlameStopPercentage;   // +0xc4
};

'''
HLP='''// Fidelity: scaffolding, not retail. The component copy as one inline call: with plain statements VC7.1 stores FlameEndPos.Z four instructions later than
// 0x008E1580 does, and the class's own assignment stores through an address register.
static inline C3DVector& CopyComponents(C3DVector& to, const C3DVector& from)
{
    to.X = from.X;
    to.Y = from.Y;
    to.Z = from.Z;
    return to;
}

'''
B={'00743990':'''CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing& thing)
    : CModeDragonFlying(thing)
    , Timer(0)
{
    Filter.SetCurrentGroupName("STRAFE_BURNINATE");
}

}
''','008e1580':'''CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing& thing, std::vector<C3DVector>& points, const C3DVector& previous_point,
                                                       float burn_start_percentage, float burn_stop_percentage,
                                                       C3DVector& flame_start_pos, C3DVector& flame_end_pos)
    : CModeDragonFlying(thing, points, previous_point, 30.0f, CCountedPointer<CCreatureActionBase>())
{
    CopyComponents(FlameStartPos, flame_start_pos);
    CopyComponents(FlameEndPos, flame_end_pos);
    FlameActive = false;
    FlameStartPercentage = burn_start_percentage;
    FlameStopPercentage = burn_stop_percentage;
    Filter.SetCurrentGroupName("STRAFE_BURNINATE");
}

}
'''}
for a,b in B.items():
    pro=PRO if a!='008e1580' else PRO.replace('namespace NCreatureMode {\n',HLP+'namespace NCreatureMode {\n',1)
    p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; s=open(p,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'; s=s.replace('\r\n','\n')
    i=next(m.start() for m in re.finditer(r'^(?!//).*\S',s,re.M)); print(a,repr(s[i:i+60])); s=s[:i]+pro+b
    open(p,'w',encoding='utf-8',newline='').write(s.replace('\n',nl))
