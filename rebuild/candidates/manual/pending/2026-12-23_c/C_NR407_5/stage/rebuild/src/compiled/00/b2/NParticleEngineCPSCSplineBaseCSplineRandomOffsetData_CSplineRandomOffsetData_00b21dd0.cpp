// NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::CSplineRandomOffsetData(const CCardinalSpline& initialSpline) -- copy the initial spline as the current one, start an empty previous spline, and size the offset limit/speed arrays to the control-point count
// Leaf: ??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B21DD0, 181 bytes, `ret 4`.
// Callees: vector<C3DVector>::operator= @ 0x0075B8D0,
//   vector<C3DVector>::resize(size_type, const C3DVector&) @ 0x0075C040 (catalog "vector<CBrainBehaviour>::resize",
//   a byte twin over the same 12-byte element; the landed CTCCreatureFlyInCircles ctor 0x007DDF90 calls it too).
// Layout (Ego_r.pdb, retail-sized: CArray is the 12-byte STLport vector so CCardinalSpline is 0x14): InitialSpline +0,
//   ThisSpline +4, PreviousSpline +0x18 (Tension 0.5f, ends not connected), OffsetOnlyAtStartup +0x2C, ResetEachFrame
//   +0x2D, SplinePosOffsetLimits +0x30, SplinePosOffsetSpeed +0x3C.
// Shape: everything is the initialiser list in declaration order; the copied spline is CCardinalSpline's own copy constructor, which assigns
//   (the assignment of FableWin.pdb returns a const reference, so it is written by hand, not generated): the three words are zeroed, then the
//   array's assignment is called; the two resizes share one uninitialised C3DVector() default argument slot in the 12-byte frame.
// Model: engine/CArray.h and engine/C3DVector.h. The spline and CPSCSplineBase stand here: engine/CCardinalSpline.h has the generated copy, with
//   which the function has 171 bytes instead of 181.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#include "engine/C3DVector.h"
#include "engine/CArray.h"

class CCardinalSpline { public:
    CArray<C3DVector> ControlPoints;    // +0x00
    float             Tension;          // +0x0C
    bool              EndPointsConnected; // +0x10
    CCardinalSpline() : Tension(0.5f), EndPointsConnected(false) {}
    CCardinalSpline(const CCardinalSpline& other) { *this = other; }             // FableWin.pdb ??0CCardinalSpline@@QAE@ABV0@@Z
    const CCardinalSpline& operator=(const CCardinalSpline& other)               // FableWin.pdb ??4CCardinalSpline@@QAEABV0@ABV0@@Z
    {
        ControlPoints = other.ControlPoints;
        Tension = other.Tension;
        EndPointsConnected = other.EndPointsConnected;
        return *this;
    }
};
namespace NParticleEngine {
class CPSCSplineBase { public:
    class CSplineRandomOffsetData { public:
        const CCardinalSpline& InitialSpline;     // +0x00
        CCardinalSpline   ThisSpline;             // +0x04
        CCardinalSpline   PreviousSpline;         // +0x18
        bool              OffsetOnlyAtStartup;    // +0x2C
        bool              ResetEachFrame;         // +0x2D
        CArray<C3DVector> SplinePosOffsetLimits;  // +0x30
        CArray<C3DVector> SplinePosOffsetSpeed;   // +0x3C
        CSplineRandomOffsetData(const CCardinalSpline& initialSpline);
    };
};
CPSCSplineBase::CSplineRandomOffsetData::CSplineRandomOffsetData(const CCardinalSpline& initialSpline)
    : InitialSpline(initialSpline), ThisSpline(initialSpline), OffsetOnlyAtStartup(false), ResetEachFrame(false)
{
    SplinePosOffsetLimits.resize(InitialSpline.ControlPoints.size());
    SplinePosOffsetSpeed.resize(SplinePosOffsetLimits.size());
}
}