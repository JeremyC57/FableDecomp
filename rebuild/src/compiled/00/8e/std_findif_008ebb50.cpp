// std::__find_if(const CHoverState* first, const CHoverState* last, CIsValidHoverStateForMovementType pred, const random_access_iterator_tag&) -- STLport 4x-unrolled find_if over the hover states: the first state of the wanted movement type whose radial area contains the velocity (radius not checked), else last
// Leaf: ??$__find_if@PBVCHoverState@CModeHoverBase@NCreatureMode@@VCIsValidHoverStateForMovementType@23@@std@@YIPBVCHoverState@CModeHoverBase@NCreatureMode@@PBV123@0VCIsValidHoverStateForMovementType@23@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EBB50, 320 bytes incl. int3 padding (316 of code), /Gr `__fastcall`
//   (first in ecx, last in edx, the 12-byte predicate by value and the tag reference on the stack), `ret 10h`.
// Identity: the catalog's "Search_GeometryQuadByPlaneID" is descriptive. Callers: 0x008EA908 (the GetBestHoverState
//   search, which returns 1.0f when the result is the end, else the state's MovementSpeed at +0x14) and 0x008EBE3F. The
//   predicate is the FableWin/Ego PDB functor NCreatureMode::CModeHoverBase::CIsValidHoverStateForMovementType
//   (ctor (const C2DVector&, EMovementType), `bool operator()(const CHoverState&) const`): the caller builds it in the
//   argument slot as {C2DVector, EMovementType}; the element is the 0x18-byte CHoverState {CCharString AnimName +0,
//   CRadialArea Area +4, EMovementType MovementType +0x10, float MovementSpeed +0x14} (landed 0x008EBA90 / 0x008EC070).
// Callees: NCreatureMode::CModeHoverBase::CRadialArea::IsPosInArea(const C2DVector&, bool) const 0x008EA3F0 (landed; its
//   body is repeated above as a same-TU noinline stand-in so VC7.1 knows it preserves ecx).
// Shape: STLport 4.6 `__find_if(first, last, pred, const random_access_iterator_tag&)` verbatim: trip count
//   (last - first) >> 2 over the 4-way unrolled body, then the `switch (last - first)` fall-through cases 3/2/1; the
//   inlined operator() tests the movement type before the area call (`&&`), &state.Area strength-reduced into ecx.
// Re-port (agent DEF65, run hover4; PRIORITY beh71): the row-local CModeHoverBase / C2DVector / CCharString models and the row-local copy of STLport's
//   __find_if replaced by the shared engine/NCreatureMode_CModeHoverBase.h (opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES: the predicate,
//   CRadialArea::IsPosInArea), engine/C2DVector.h and stlport/fable_algorithm.h (FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS + _BODY: the STLport 4.6
//   random-access __find_if, instantiated explicitly). The predicate's operator() has its inline body here (the header declares it). Same bytes.
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
#include <math.h>
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_algorithm.h"
#include "engine/C2DVector.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
#pragma intrinsic(sin, cos, sqrt)

static const float TWO_PI = 6.2831855f;

inline bool NCreatureMode::CModeHoverBase::CIsValidHoverStateForMovementType::operator()(const CHoverState& state) const
{
    return state.MovementType == Type && state.Area.IsPosInArea(MvDir, false);
}

// Same-TU stand-in: the landed body of 0x008EA3F0 (never inlined). VC7.1 sees that it reads `this` only through ecx and
// keeps &state.Area in ecx across every call, as retail does.
#pragma auto_inline(off)
__declspec(noinline) bool NCreatureMode::CModeHoverBase::CRadialArea::IsPosInArea(const C2DVector& pos, bool checkRadius) const
{
    float length = pos.GetMagnitude();
    if (length < 0.0001f)
        return true;
    double thetaLow = ThetaLow * (double)TWO_PI;
    C2DVector low;
    low.X = (float)sin(thetaLow);
    low.Y = (float)cos(thetaLow);
    double thetaHigh = ThetaHigh * (double)TWO_PI;
    C2DVector high;
    high.X = (float)sin(thetaHigh);
    high.Y = (float)cos(thetaHigh);
    float scale = 1.0f / length;
    C2DVector direction;
    direction.X = pos.X * scale;
    direction.Y = pos.Y * scale;
    if (!checkRadius || length < RadHigh) {
        float arcCos = high.Dot(low);
        if (direction.Dot(low) >= arcCos && direction.Dot(high) >= arcCos)
            return true;
    }
    return false;
}
#pragma auto_inline(on)

namespace std {
template const NCreatureMode::CModeHoverBase::CHoverState* FABLE_FASTCALL
__find_if<const NCreatureMode::CModeHoverBase::CHoverState*, NCreatureMode::CModeHoverBase::CIsValidHoverStateForMovementType>(
    const NCreatureMode::CModeHoverBase::CHoverState*, const NCreatureMode::CModeHoverBase::CHoverState*,
    NCreatureMode::CModeHoverBase::CIsValidHoverStateForMovementType, const random_access_iterator_tag&);
} // namespace std
