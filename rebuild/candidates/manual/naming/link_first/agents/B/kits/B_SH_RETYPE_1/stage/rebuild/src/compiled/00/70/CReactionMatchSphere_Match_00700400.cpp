// CReactionMatch_Sphere::Match(const COpinionSet& opinions) -- 1 - |opinions - Centre|^2 / SqRadius, clamped to [0, 1]
// Leaf: ?Match@CReactionMatch_Sphere@@UAEMABVCOpinionSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00700400, length 161 bytes (virtual, __fastcall, ret 4, float in st0).
// PDB: ?Match@CReactionMatch_Sphere@@UAEMABVCOpinionSet@@@Z. Callees: none (float pool 0x0122DED8 = 1.0f,
// 0x0122DEDC = 0.0f).
// Layout: retail offsets as in the landed TransferBinaryIn 0x00701990 / TransferBinaryOut 0x007003A0 (retail CArray<T>
// is three pointers, so COpinionSet Centre is +0x08..+0x13 and SqRadius +0x14).
// Shape: the squared distance over the five opinion axes is an inline COpinionSet helper with a plain
// `for (i < 5)` loop from a 0.0f sum: VC7.1 unrolls it completely and folds the leading `0 + d*d` (hence the
// `fmulp` first axis), the per-axis difference staying live until `fstp st(0)`. Written out by hand the last
// add is finished in place instead. The result is clamped through an inline reference Clamp(value, lo, hi):
// the literal bounds become frame temporaries (1.0f and 0.0f stored up front), the value is the expression
// itself (`fst` into the dead argument slot; a named result local gives `fstp ; fld`), and the returned
// reference is loaded with `lea eax ; fld [eax]`.
// Model: the shared headers; the polymorphic class of engine/CReactionMatch_Sphere.h; define set of its landed user 0x00678760.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CREACTIONMATCH_SPHERE_CLASS
#include "fable_string.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CReactionMatch_Sphere.h"

static FABLE_FORCEINLINE float GetSqDistance(const COpinionSet& a, const COpinionSet& b)
{
    float sqDistance = 0.0f;
    for (long i = 0; i < 5; ++i) {
        float d = a.OpinionValues[i] - b.OpinionValues[i];
        sqDistance += d * d;
    }
    return sqDistance;
}

static FABLE_FORCEINLINE const float& Clamp(const float& value, const float& lo, const float& hi)
{
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

float CReactionMatch_Sphere::Match(const COpinionSet& opinions)
{
    return Clamp(1.0f - GetSqDistance(opinions, Centre) / SqRadius, 0.0f, 1.0f);
}
