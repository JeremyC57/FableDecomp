// NParticleEngine::CPSCSplineBase::WriteBinary(CDataOutputStream&) -- write the spline's control-point count and points (from a copy of the array), then a presence flag and the body of the random-offset and pos-param data when they exist
// Leaf: ?WriteBinary@CPSCSplineBase@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z
// Identity (PLAN5 agent A, 2026-12-17): Ego_r.pdb / FableWin.pdb ?WriteBinary@CPSCSplineBase@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z (const virtual), slot 16;
// the derived WriteBinary rows 0x00B1AFF0 / 0x00B06060 call it through the same spelling.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21630, length 192 bytes. Virtual: slot 16 of
// NParticleEngine::CPSCSplineBase's vtable 0x012A0B14.
// Callees: CDataOutputStream::WriteULONG @ 0x00993EA0, Write3DVector @ 0x00993FD0, WriteBool @ 0x00993E30 (x2);
//          CArray<C3DVector> copy constructor @ 0x006F0810; CSplineRandomOffsetData::WriteBinary @ 0x00B20630
//          (manifest label correct); CSplinePosParamData::WriteBinary @ 0x00B20B10 (manifest label
//          "C3DMeshFileUniqueVerticesChunk::WriteToFile" is propagated); free @ 0x00BFEA14 (the copy's storage).
// Layout: as the landed CPSCSplineBase rows (0x00B215A0 Initialise, 0x00B21940 GetPointAtPos): CCardinalSpline
// at +0x10 (12-byte CArray<C3DVector> + tension + flag), two counted pointers at +0x24 / +0x2c.
// Shape: the count comes from the member array (signed 12-byte difference), the points are written from a
// local copy whose destructor (free when non-null) closes the function; each presence flag is a bool local
// homed in the dead stream-argument slot and pushed as a dword.
extern "C" void __cdecl free(void* p);                     // 0x00BFEA14

#include "engine/C3DVector.h"

template<class T> class CArray { public:                          // retail CArray<T>: three pointers
    T* m_pData;
    T* m_pLast;
    T* m_pEnd;
    CArray(const CArray& other);                           // 0x006F0810 (T = C3DVector)
    ~CArray() { if (m_pData) free(m_pData); }
    unsigned long Size() const { return (unsigned long)(m_pLast - m_pData); }
    T& operator[](unsigned long i) { return m_pData[i]; }
};

class CDataOutputStream { public:
    void Write3DVector(const C3DVector& value);            // 0x00993FD0
public:
    void WriteEBOOL(bool);   // 0x00993E30
    void WriteULONG(unsigned long);   // 0x00993EA0
};

namespace NParticleEngine {
class CParticleSystem;

struct CCardinalSpline {                    // 0x14 bytes in retail
    CArray<C3DVector> ControlPoints;        // +0x00
    float             Tension;              // +0x0c
    bool              EndPointsConnected;   // +0x10
};

#include "engine/CCountedPointer.h"

struct CSplineRandomOffsetData {
    void WriteBinary(CDataOutputStream& stream);           // 0x00B20630
};

struct CSplinePosParamData {
    void WriteBinary(CDataOutputStream& stream);           // 0x00B20B10
};

class CPSCBase { public:                           // vtable 0x0129F3F4
    virtual void v000();
    CParticleSystem* ParticleSystem;        // +0x04
    bool             UpdateStarted : 1;     // +0x08 bit 0
    bool             Initialised : 1;       // +0x08 bit 1
};

class CPSCSplineBase : public CPSCBase { public:          // vtable 0x012A0B14
    float                                     SplineAnimSpeed;        // +0x0c
    CCardinalSpline                           Spline;                 // +0x10
    CCountedPointer<CSplineRandomOffsetData>  SplineRandomOffsetData; // +0x24
    CCountedPointer<CSplinePosParamData>      SplinePosParamData;     // +0x2c
    virtual void WriteBinary(CDataOutputStream& stream) const;
};

void CPSCSplineBase::WriteBinary(CDataOutputStream& stream) const
{
    unsigned long count = Spline.ControlPoints.Size();
    stream.WriteULONG(count);
    CArray<C3DVector> points(Spline.ControlPoints);
    if (count > 0) {
        C3DVector* point = points.m_pData;
        for (unsigned long i = 0; i < count; ++i, ++point)
            stream.Write3DVector(*point);
    }

    bool hasRandomOffset = SplineRandomOffsetData.Data != 0;
    stream.WriteEBOOL(hasRandomOffset);
    if (hasRandomOffset)
        SplineRandomOffsetData->WriteBinary(stream);

    bool hasPosParam = SplinePosParamData.Data != 0;
    stream.WriteEBOOL(hasPosParam);
    if (hasPosParam)
        SplinePosParamData->WriteBinary(stream);
}
}