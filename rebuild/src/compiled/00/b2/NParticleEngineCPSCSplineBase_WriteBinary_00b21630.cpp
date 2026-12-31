// NParticleEngine::CPSCSplineBase::WriteBinary(CDataOutputStream&) -- write the spline's control-point count and points (from a copy of the array), then a presence flag and the body of the random-offset and pos-param data when they exist
// Leaf: ?WriteBinary@CPSCSplineBase@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z
// Identity (PLAN5 agent A, 2026-12-17): Ego_r.pdb / FableWin.pdb ?WriteBinary@CPSCSplineBase@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z (const virtual), slot 16;
// the derived WriteBinary rows 0x00B1AFF0 / 0x00B06060 call it through the same spelling.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21630, 185 bytes. Virtual: slot 16 of
// NParticleEngine::CPSCSplineBase's vtable 0x012A0B14.
// Callees: CDataOutputStream::WriteULONG @ 0x00993EA0, Write3DVector @ 0x00993FD0, WriteBool @ 0x00993E30 (x2);
//          std::vector<C3DVector> copy constructor @ 0x006F0810 (CArray's own copy constructor is expanded here); CSplineRandomOffsetData::WriteBinary @ 0x00B20630
//          (manifest label correct); CSplinePosParamData::WriteBinary @ 0x00B20B10 (manifest label
//          "C3DMeshFileUniqueVerticesChunk::WriteToFile" is propagated); free @ 0x00BFEA14 (the copy's storage).
// Layout: as the landed CPSCSplineBase rows (0x00B215A0 Initialise, 0x00B21940 GetPointAtPos): CCardinalSpline
// at +0x10 (12-byte CArray<C3DVector> + tension + flag), two counted pointers at +0x24 / +0x2c.
// Shape: the count comes from the member array (signed 12-byte difference), the points are written from a
// local copy whose destructor (free when non-null) closes the function; each presence flag is a bool local
// homed in the dead stream-argument slot and pushed as a dword.
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_WRITEBINARY_ONE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPSCSplineBase.h"

namespace NParticleEngine {
void CPSCSplineBase::WriteBinary(CDataOutputStream& stream) const
{
    unsigned long count = Spline.GetControlPointCount();
    stream.WriteULONG(count);
    CArray<C3DVector> points = Spline.GetControlPoints();
    if (count > 0) {
        C3DVector* point = points.begin();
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