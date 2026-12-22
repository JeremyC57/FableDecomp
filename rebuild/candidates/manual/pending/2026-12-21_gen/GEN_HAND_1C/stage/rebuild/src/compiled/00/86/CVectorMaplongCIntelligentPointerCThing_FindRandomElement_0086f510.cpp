// CExpressionSet::GetRandomExpression(EExpressionType type, unsigned long& seed) const -- the AnimIndex of a random entry of the type, 0 when there is none
// Leaf: ?GetRandomExpression@CExpressionSet@@QBEJW4EExpressionType@@AAK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086F510, 122 bytes, thiscall `ret 8`.
// Identity: Ego_r.pdb ?GetRandomExpression@CExpressionSet@@QBEJW4EExpressionType@@AAK@Z. Retail order as in Ego_r (see 0x0086F600); the callers
//   CTCCreatureExpression::SetExpression 0x00729410 and FrameUpdate 0x007294A0 pass the expression type and the world seed, and use the result as an animation index.
// Callees: the map's const LowerBound 0x0086F180 and UpperBound 0x0086F1E0, GFROR13 0x00497890.
// Shape: the entry count is a named local computed before the generator step (seed = GFROR13(seed * 0x24A1 + 0x24DF)); `n ? r % n : 0`.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?FindRandomElement@CThingVectorMap@@QBEPAVCThing@@JAAUCRandomGenerator@@@Z.
#define FABLE_RETAIL_CEXPRESSIONSET_ADD_GETRANDOMEXPRESSION
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
long __fastcall GFROR13(unsigned long value);      // 0x00497890

static FABLE_FORCEINLINE unsigned long RandomNext(unsigned long& seed) { seed = seed * 0x24a1 + 0x24df; seed = GFROR13(seed); return seed; }
static FABLE_FORCEINLINE unsigned long Random(unsigned long& seed, unsigned long n) { unsigned long r = RandomNext(seed); return n ? r % n : 0; }

long CExpressionSet::GetRandomExpression(EExpressionType type, unsigned long& seed) const
{
    CVectorMap<EExpressionType, CEntry>::const_iterator first = Expressions.LowerBound(type);
    CVectorMap<EExpressionType, CEntry>::const_iterator last = Expressions.UpperBound(type);
    if (first != last) {
        long count = last - first;
        return first[Random(seed, count)].second.AnimIndex;
    }
    return 0;
}
