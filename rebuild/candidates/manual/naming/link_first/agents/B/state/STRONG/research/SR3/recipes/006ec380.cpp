// Leaf: ??0CCombatRing@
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
