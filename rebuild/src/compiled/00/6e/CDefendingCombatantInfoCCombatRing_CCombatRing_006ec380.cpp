// CDefendingCombatantInfo::CCombatRing::CCombatRing(long, const CCombatTypeDef&) -- ring `index` of a combat wheel: the def's prong count spread evenly round the Z axis, odd rings rotated by half a step
// Leaf: ??0CCombatRing@CDefendingCombatantInfo@@QAE@JABVCCombatTypeDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EC380, 295 bytes, `ret 8`; called by CCombatWheel::AddRing 0x006EC7D0 (landed).
// Callees: C3DVector::Rotate(const C3DVector& axis, float angle) 0x00A13C60, CBaseIntelligentPointer ctor 0x00A01B10 / dtor
//   0x00A01C10 (CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8), CProng copy ctor 0x006EFF60, STLport
//   vector<CProng>::_M_insert_overflow 0x006F3F00. Constants: 1.0f 0x0122DED8, 0.5f 0x0122F59C.
// Layout: Ego_r.pdb CCombatRing (RotationAngle +0, DeltaRotation +4, Index +8, RingThickness +0xc, Prongs +0x10, retail
//   12-byte STLport vector) and CProng (28 bytes: Blocked +0, the C3DVector Prong at +1 -- byte-packed in the PDB, hence
//   the unaligned `mov [esp+2Dh]` copies --, ProngBlockageTimer +0x10, POccupier +0x14); CCombatTypeDef +0x3c the
//   per-ring prong counts.
// Form: the shared headers instead of row-local models. The loop is the `if (false) {} else for` of other landed rows (the for-scope macro); a plain while or for does not match.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_CTOR
#define FABLE_RETAIL_CCOMBATRING_CTOR
#include "stlport/fable_containers.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CDefendingCombatantInfo.h"

CDefendingCombatantInfo::CCombatRing::CCombatRing(long index, const CCombatTypeDef& def)
    : RotationAngle(0), DeltaRotation(0), Index(index), RingThickness(0)
{
    long count = def.DefenderCombatRingOccupationNumbers[index];
    C3DVector dir(1.0f, 0.0f, 0.0f);
    C3DVector axis(0.0f, 0.0f, 1.0f);
    float step = 1.0f / count;
    if (false) {} else for (; count != 0; --count) {
        dir.Rotate(axis, step);
        Prongs.push_back(CProng(dir));
    }
    RotationAngle = index % 2 * step * 0.5f;
}
