// CTCCreatureFlyOnSpline::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- debug-draw the flight spline: one persistent yellow line primitive per engine handle, each joining consecutive spline points sampled at equal progress steps from 0 to 1
// Leaf: DrawPreparePrimitivesForRendering
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DCE40, 336 bytes (`ret 4`).
// Callees: CCardinalSpline::GetSplinePosition(C3DVector&, float) const @ 0x00A567A0, CEnginePrimitiveLine::CEnginePrimitiveLine(...)
// @ 0x004C3090 (returns `this`), CIEngine::SetPersistentPrimitive(CEnginePrimitiveHandle&, const CEnginePrimitive&, unsigned
// long) (slot 23, +0x5c). Globals: 2^32 @ 0x0122DCB4 (unsigned size to float), 1.0f @ 0x0122DED8, 0.0f @ 0x0122DEDC.
// Layout: as the landed SetSpline 0x007DCFD0 (PSpline +0x0c, EngineHandles: retail STLport vector of 8-byte handles +0x14);
// CThing::UniqueID (unsigned __int64) +0x18; CEnginePrimitivePrepareInfo::Engine +0x34 (Ego_r.pdb).
// Shape: `if (size() != 0) { colour; do {...} while (++i != size()); }` with the index declared before the test (a `for` loop
// keeps the colour stores inside the loop); the colour (R, G, B, A = 255, 255, 0, 255) is built through CRGBColour's inline
// Set (stores R, G, B, A); the step is `1.0f / size()` (unsigned) added to the running progress, clamped to [0, 1] every step;
// the thing's id is a named local read first; the handle is `*(begin() + i)` (operator[] forms the address before the
// line constructor call, retail keeps only the base across it).
#include "engine/C3DVector.h"
class CRGBColour { public:
    unsigned char B, G, R, A;
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { Set(r, g, b, a); }
};
class CEnginePrimitiveHandle { public: unsigned long m_data[2]; };
class CEnginePrimitive { public: };
enum EEnginePrimitiveBlendMode;                     // MS forward enums: the ctor's three enum parameters (Ego_r/FableWin
enum EEngineInterpolationSet;                       //   ??0CEnginePrimitiveLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MW4EEnginePrimitiveBlendMode@@K_N
enum EEnginePrimitiveBlendOp;                       //   W4EEngineInterpolationSet@@W4EEnginePrimitiveBlendOp@@@Z)
class CEnginePrimitiveLine : public CEnginePrimitive { public:
    unsigned char _body[0x3c];
    CEnginePrimitiveLine(unsigned __int64 id, const C3DVector& start, const C3DVector& end, const CRGBColour& colour,
                         float width, EEnginePrimitiveBlendMode blendMode, unsigned long flags, bool depthTest,
                         EEngineInterpolationSet interpolation, EEnginePrimitiveBlendOp blendOp);                                     // 0x004C3090
};
class CIEngine { public:
#define VF(n) virtual void v##n();
    VF(00) VF(01) VF(02) VF(03) VF(04) VF(05) VF(06) VF(07) VF(08) VF(09) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16)
    VF(17) VF(18) VF(19) VF(20) VF(21) VF(22)
#undef VF
    virtual void SetPersistentPrimitive(CEnginePrimitiveHandle& handle, const CEnginePrimitive& primitive,
                                        unsigned long flags);              // slot 23 (+0x5c)
};
class CEnginePrimitivePrepareInfo { public:
    unsigned char _pad00[0x34];
    CIEngine* Engine;                                   // +0x34
};
#include "engine/CThing.h"
// NF34 name fix: Ego_r.pdb + FableWin.pdb ?GetSplinePosition@CCardinalSpline@@QBEXAAVC3DVector@@M@Z (const, reference).
#define FABLE_RETAIL_CCARDINALSPLINE_GETSPLINEPOSITION
#include "engine/CCardinalSpline.h"
struct SCountBlock;
#include "engine/CCountedPointer.h"
struct CEnginePrimitiveHandleVector {                   // STLport vector<CEnginePrimitiveHandle>
    CEnginePrimitiveHandle* _M_start;
    CEnginePrimitiveHandle* _M_finish;
    CEnginePrimitiveHandle* _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    CEnginePrimitiveHandle& operator[](unsigned long n) { return _M_start[n]; }
    CEnginePrimitiveHandle* begin() { return _M_start; }
};
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCCreatureFlyOnSpline stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCCreatureFlyOnSpline : public CTCBase  { public:
    CCountedPointer<CCardinalSpline> PSpline;           // +0x0c
    CEnginePrimitiveHandleVector EngineHandles;         // +0x14
    float Progress;                                     // +0x20
    float DeltaProgress;                                // +0x24
    bool  Looping;                                      // +0x28
    void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
};

void CTCCreatureFlyOnSpline::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (!PSpline.Data)
        return;
    float progress = 0.0f;
    C3DVector lastPos;
    PSpline->GetSplinePosition(lastPos, 0.0f);
    unsigned long i = 0;
    if (EngineHandles.size() != 0) {
        CRGBColour colour(255, 255, 0, 255);
        do {
            progress += 1.0f / EngineHandles.size();
            if (progress < 0.0f)
                progress = 0.0f;
            else if (progress > 1.0f)
                progress = 1.0f;
            C3DVector pos;
            PSpline->GetSplinePosition(pos, progress);
            unsigned __int64 id = ParentThing->GetUniqueID();
            info.Engine->SetPersistentPrimitive(*(EngineHandles.begin() + i),
                CEnginePrimitiveLine(id, lastPos, pos, colour, 0.05f, (EEnginePrimitiveBlendMode)0, 0, true, (EEngineInterpolationSet)0, (EEnginePrimitiveBlendOp)0), 0);
            lastPos = pos;
        } while (++i != EngineHandles.size());
    }
}