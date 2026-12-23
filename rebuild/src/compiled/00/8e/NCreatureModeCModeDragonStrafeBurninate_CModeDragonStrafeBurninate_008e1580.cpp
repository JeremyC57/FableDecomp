// NCreatureMode::CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing&, std::vector<C3DVector>&, const C3DVector&, float, float, C3DVector&, C3DVector&) -- fly the given path, then burn from FlameStartPos to FlameEndPos between the two path percentages
// Leaf: ??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@ABVC3DVector@@MMAAV5@3@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E1580, 234 bytes (`ret 1Ch`). Vtable 0x01268718 = NCreatureMode::CModeDragonStrafeBurninate.
// Callees: CModeDragonFlying::CModeDragonFlying(CThing&, std::vector<C3DVector>&, const C3DVector&, float,
// CCountedPointer<CCreatureActionBase>) 0x008E1150 (speed 30.0f, an empty end action passed by value);
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; CCharString(const char*, long) 0x0099EBF0,
// operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0.
// Layout (retail): CModeDragonFlying 0x94 (Filter +0x38: Group +0x3c, GroupCRC +0x40), Timer +0x94, PBeamWeaponEffect +0x98,
// LastExplodeFrame +0xa0, FlameStartPos +0xa4, FlameEndPos +0xb0, FlameActive +0xbc, FlameStartPercentage +0xc0,
// FlameStopPercentage +0xc4.
// Shape: the overload of 0x00743990 for a scripted path: Timer and LastExplodeFrame are left alone; the C3DVector
// copies are component copies; the body hands the literal's implicit CCharString conversion to the inherited
// filter's inline SetCurrentGroupName (the CRC's null arm is laid out after the return).
// Shared headers (editor ED2, 2026-12-23): CModeDragonStrafeBurninate, CModeDragonFlying, CModeBase, CIntelligentPointer, CCharString and CAnimFilterOfGroup from engine/; were local classes.
//   The class declares no destructor (opt-in): both PDBs flag it as compiler-generated, and slot 0 of table 0x01268718 (0x00743A40) holds it expanded.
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
#define FABLE_RETAIL_CMODEDRAGONSTRAFEBURNINATE_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NCreatureMode_CModeDragonStrafeBurninate.h"

// Fidelity: scaffolding, not retail. The component copy as one inline call: with plain statements VC7.1 stores FlameEndPos.Z four instructions later than
// 0x008E1580 does, and the class's own assignment stores through an address register.
static inline C3DVector& CopyComponents(C3DVector& to, const C3DVector& from)
{
    to.X = from.X;
    to.Y = from.Y;
    to.Z = from.Z;
    return to;
}

namespace NCreatureMode {

CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing& thing, std::vector<C3DVector>& points, const C3DVector& previous_point,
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
