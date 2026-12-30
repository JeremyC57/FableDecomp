// NParticleEngine::CPSCSplineBase::DatabaseCopy(const CPSCBase* other) -- copy another spline component's settings: the cardinal spline, then the random-offset and position-parameter data (allocated on demand, bound to this spline, settings copied) or released when the source has none
// Leaf: ?DatabaseCopy@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@@Z
// Name fix (PLAN3 S2_STX, Ego_r.pdb / FableWin.pdb ?DatabaseCopy@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@@Z, as 0x00B05EA0 binds it):
//   virtual, taking const CPSCBase&.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B22530, 308 bytes (+ int3 padding), `ret 4` / tail `jmp`.
// Callees: CArray<C3DVector>::operator= 0x0075B8D0 (spline points, offset limits / speeds), operator new 0x00BFEA1A,
//   CSplineRandomOffsetData(const CCardinalSpline&) 0x00B21DD0, CSplinePosParamData(const CCardinalSpline&) 0x00B21A00,
//   CCountedPointer<..>::Reset(T*) 0x00B23240 / 0x00B23170, operator delete 0x00BFE9BC, CArray<unsigned long>::operator=
//   0x0045BC09 (tail call).
// Layout (engine/CPSCSplineBase.h, no class of its own; Ego_r.pdb less 4 bytes per CArray): CPSCBase (vptr, ParticleSystem, flags), SplineAnimSpeed +0x0c,
//   Spline +0x10 (ControlPoints, Tension +0x1c, EndPointsConnected +0x20), SplineRandomOffsetData +0x24,
//   SplinePosParamData +0x2c; CSplineRandomOffsetData (0x48): OffsetOnlyAtStartup +0x2c, ResetEachFrame +0x2d,
//   SplinePosOffsetLimits +0x30, SplinePosOffsetSpeed +0x3c (its out-of-line copy is 0x00B20B60); CSplinePosParamData
//   (0x18): MaintainSplineShape +8, SplinePosParam +0xc.
// Shape: the implicit spline assignment; the data copies are inline member assignments (ResetEachFrame first); the
//   release-to-null clears Info before Data.
// Naming (NF126, 2026-11-20, q4802): the local CArray<T> (hand-declared operator=) and CCardinalSpline models replaced by the shared
//   engine/CCardinalSpline.h (the 0x00B211B0 recipe defines): the copies now bind the self rows' STLport spellings vector<C3DVector>::operator=
//   0x0075B8D0 and vector<unsigned long>::operator= 0x0045BC09 (the CArray<T> elements are std::vector<T> through engine/CArray.h).
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
void* __cdecl operator new(unsigned int size);       // 0x00BFEA1A
void __cdecl operator delete(void* p);               // 0x00BFE9BC
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#include "stlport/fable_containers.h"
extern template std::vector<unsigned long>& std::vector<unsigned long>::operator=(const std::vector<unsigned long>&);   // 0x0045BC09 is size-optimised in its own unit: called, not instantiated here
#include "engine/CCardinalSpline.h"
#include "engine/CCountedPointer.h"

#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_POSPARAM_CTOR_DECL
#define FABLE_RETAIL_CPSCSPLINEBASE_NESTED_COPY
#include "engine/CPSCSplineBase.h"
namespace NParticleEngine {
// 0x00B20B60, an ordinary member of this unit (psc_spline_base.obj) that stands before its user; VC7.1 expands it below. The row 0x00B20B60 is a thin row
// of this file.
void CPSCSplineBase::CSplineRandomOffsetData::Copy(const CSplineRandomOffsetData& other)
{
    ResetEachFrame = other.ResetEachFrame;
    OffsetOnlyAtStartup = other.OffsetOnlyAtStartup;
    SplinePosOffsetLimits = other.SplinePosOffsetLimits;
    SplinePosOffsetSpeed = other.SplinePosOffsetSpeed;
}

void CPSCSplineBase::DatabaseCopy(const CPSCBase& other)
{
    const CPSCSplineBase* source = (const CPSCSplineBase*)&other;
    Spline = source->Spline;
    if (source->SplineRandomOffsetData.Get()) {
        if (!SplineRandomOffsetData.Get())
            SplineRandomOffsetData.Reset(new CSplineRandomOffsetData(Spline));
        SplineRandomOffsetData->Copy(*source->SplineRandomOffsetData.Get());
    } else
        SplineRandomOffsetData.ReleaseData();
    if (source->SplinePosParamData.Get()) {
        if (!SplinePosParamData.Get())
            SplinePosParamData.Reset(new CSplinePosParamData(Spline));
        SplinePosParamData->Copy(*source->SplinePosParamData.Get());
    } else
        SplinePosParamData.ReleaseData();
}
}
