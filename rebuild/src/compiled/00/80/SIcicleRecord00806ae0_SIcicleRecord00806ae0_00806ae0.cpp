// NPlayerTargeting::CTargetPoint::CTargetPoint(const CTargetPoint&) -- the copy constructor that the compiler makes: the pointer to the thing, then five words
// Leaf: ??0CTargetPoint@NPlayerTargeting@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00806AE0, length 71 bytes.
// Callers: vector<CTargetPoint>::push_back 0x00809970 and _M_insert_overflow 0x008092D0.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "engine/NPlayerTargeting.h"
namespace {
// Fidelity: scaffolding, not retail: a function that is never called; it makes the compiler write the constructor down.
void CopyTargetPoint(const NPlayerTargeting::CTargetPoint& point)
{
    typedef NPlayerTargeting::CTargetPoint TTargetPoint;
    TTargetPoint copies[2] = { point, point };
}
}
