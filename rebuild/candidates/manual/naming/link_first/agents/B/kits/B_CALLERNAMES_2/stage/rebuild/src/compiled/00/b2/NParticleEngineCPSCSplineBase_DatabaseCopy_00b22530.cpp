// NParticleEngine::CPSCSplineBase::DatabaseCopy(const CPSCBase* other) -- copy another spline component's settings: the cardinal spline, then the random-offset and position-parameter data (allocated on demand, bound to this spline, settings copied) or released when the source has none
// Leaf: ?DatabaseCopy@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@@Z
// Name fix (PLAN3 S2_STX, Ego_r.pdb / FableWin.pdb ?DatabaseCopy@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@@Z, as 0x00B05EA0 binds it):
//   virtual, taking const CPSCBase&.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B22530, 308 bytes (+ int3 padding), `ret 4` / tail `jmp`.
// Callees: CArray<C3DVector>::operator= 0x0075B8D0 (spline points, offset limits / speeds), operator new 0x00BFEA1A,
//   CSplineRandomOffsetData(CCardinalSpline*) 0x00B21DD0, CSplinePosParamData(CCardinalSpline*) 0x00B21A00,
//   CCountedPointer<..>::Reset(T*) 0x00B23240 / 0x00B23170, operator delete 0x00BFE9BC, CArray<unsigned long>::operator=
//   0x0045BC09 (tail call).
// Layout (retail, Ego_r.pdb less 4 bytes per CArray): CPSCBase (vptr, ParticleSystem, flags), SplineAnimSpeed +0x0c,
//   Spline +0x10 (ControlPoints, Tension +0x1c, EndPointsConnected +0x20), SplineRandomOffsetData +0x24,
//   SplinePosParamData +0x2c; CSplineRandomOffsetData (0x48): OffsetOnlyAtStartup +0x2c, ResetEachFrame +0x2d,
//   SplinePosOffsetLimits +0x30, SplinePosOffsetSpeed +0x3c (its out-of-line copy is 0x00B20B60); CSplinePosParamData
//   (0x18): MaintainSplineShape +8, SplinePosParam +0xc.
// Shape: the implicit spline assignment; the data copies are inline member assignments (ResetEachFrame first); the
//   release-to-null clears Info before Data.
// Naming (NF126, 2026-11-20, q4802): the local CArray<T> (hand-declared operator=) and CCardinalSpline models replaced by the shared
//   engine/CCardinalSpline.h (the 0x00B211B0 recipe defines): the copies now bind the self rows' STLport spellings vector<C3DVector>::operator=
//   0x0075B8D0 and vector<unsigned long>::operator= 0x0045BC09 (the CArray<T> elements are std::vector<T> through engine/CArray.h).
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
struct SCountBlock {
    long  m_references;                              // +0
    void (__fastcall* m_pfnDestroy)(void*);          // +4
    void* m_pObject;                                 // +8
};
template <class T> class CCountedPointer { public:
    T*           Data;
    SCountBlock* Info;
    void Reset(T* object);                           // 0x00B23240 / 0x00B23170
    void Clear()
    {
        if (Info) {
            --Info->m_references;
            if (Info->m_references == 0) {
                Info->m_pfnDestroy(Info->m_pObject);
                operator delete(Info);
            }
        }
        Info = 0;
        Data = 0;
    }
};

namespace NParticleEngine {
class CParticleSystem;
class CPSCBase { public:
    virtual void v00();
    CParticleSystem* ParticleSystem;                 // +0x04
    bool UpdateStarted : 1;                          // +0x08
    bool Initialised : 1;
};
class CPSCSplineBase : public CPSCBase { public:
    class CSplineRandomOffsetData { public:
        CCardinalSpline*  InitialSpline;             // +0x00
        CCardinalSpline   ThisSpline;                // +0x04
        CCardinalSpline   PreviousSpline;            // +0x18
        bool              OffsetOnlyAtStartup;       // +0x2C
        bool              ResetEachFrame;            // +0x2D
        CArray<C3DVector> SplinePosOffsetLimits;     // +0x30
        CArray<C3DVector> SplinePosOffsetSpeed;      // +0x3C
        CSplineRandomOffsetData(CCardinalSpline* initialSpline);   // 0x00B21DD0
        CSplineRandomOffsetData& operator=(const CSplineRandomOffsetData& other)
        {
            ResetEachFrame = other.ResetEachFrame;
            OffsetOnlyAtStartup = other.OffsetOnlyAtStartup;
            SplinePosOffsetLimits = other.SplinePosOffsetLimits;
            SplinePosOffsetSpeed = other.SplinePosOffsetSpeed;
            return *this;
        }
    };
    class CSplinePosParamData { public:
        CParticleSystem*      PParentParticleSystem; // +0x00
        CCardinalSpline*      Spline;                // +0x04
        bool                  MaintainSplineShape;   // +0x08
        CArray<unsigned long> SplinePosParam;        // +0x0C
        CSplinePosParamData(CCardinalSpline* spline);   // 0x00B21A00
        CSplinePosParamData& operator=(const CSplinePosParamData& other)
        {
            MaintainSplineShape = other.MaintainSplineShape;
            SplinePosParam = other.SplinePosParam;
            return *this;
        }
    };
    float                                    SplineAnimSpeed;          // +0x0c
    CCardinalSpline                          Spline;                   // +0x10
    CCountedPointer<CSplineRandomOffsetData> SplineRandomOffsetData;   // +0x24
    CCountedPointer<CSplinePosParamData>     SplinePosParamData;       // +0x2c
    virtual void DatabaseCopy(const CPSCBase& other);
};

void CPSCSplineBase::DatabaseCopy(const CPSCBase& other)
{
    const CPSCSplineBase* source = (const CPSCSplineBase*)&other;
    Spline = source->Spline;
    if (source->SplineRandomOffsetData.Data) {
        if (!SplineRandomOffsetData.Data)
            SplineRandomOffsetData.Reset(new CSplineRandomOffsetData(&Spline));
        *SplineRandomOffsetData.Data = *source->SplineRandomOffsetData.Data;
    } else
        SplineRandomOffsetData.Clear();
    if (source->SplinePosParamData.Data) {
        if (!SplinePosParamData.Data)
            SplinePosParamData.Reset(new CSplinePosParamData(&Spline));
        *SplinePosParamData.Data = *source->SplinePosParamData.Data;
    } else
        SplinePosParamData.Clear();
}
}