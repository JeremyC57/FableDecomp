// CSplinePosParamData::WriteToFile(CDataOutputStream&) const -- the maintain-shape flag, the parameter count, then every spline parameter
// Leaf: ?WriteBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B20B10, length 80 bytes.
// Callees: 0x00993E30 WriteBool, 0x00993EA0 WriteULong
// The manifest label (C3DMeshFileUniqueVerticesChunk::WriteToFile) is propagated from a similar body; this one
// takes a single argument (ret 4) and its layout -- bool at +0x08, CArray<unsigned long> at +0x0c -- is
// NParticleEngine::CPSCSplineBase::CSplinePosParamData from the PDB (neighbour 0x00B20BA0 is its Update).
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// C3DMeshFileChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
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

void NParticleEngine::CPSCSplineBase::CSplinePosParamData::WriteBinary(CDataOutputStream& out) const
{
    out.WriteEBOOL(MaintainSplineShape);
    unsigned long count = SplinePosParam.size();
    out.WriteULONG(count);
    for (unsigned long i = 0; i < count; ++i)
        out.WriteULONG(SplinePosParam[i]);
}
