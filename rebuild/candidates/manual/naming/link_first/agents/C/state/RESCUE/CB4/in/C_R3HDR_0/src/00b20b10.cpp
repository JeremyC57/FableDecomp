// CSplinePosParamData::WriteBinary(CDataOutputStream&) const -- the maintain-shape flag, the parameter count, then every spline parameter
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B20B10, length 80 bytes.
// Leaf: ?WriteBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z
// Callees: 0x00993E30 WriteBool, 0x00993EA0 WriteULong
// It takes a single argument (ret 4) and its layout -- bool at +0x08, CArray<unsigned long> at +0x0c -- is
// NParticleEngine::CPSCSplineBase::CSplinePosParamData from the PDB (neighbour 0x00B20BA0 is its Update).
#include "engine/C3DVector.h"
#include "engine/CArray.h"
class CDataOutputStream { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void WriteData(const void* data, unsigned long size);   // slot 4 (+0x10)
    void WriteLong(long value);                         // 0x00993EB0
    void WriteFloat(float value);                       // 0x00993EE0
public:
    void WriteEBOOL(bool);   // 0x00993E30
    void WriteULONG(unsigned long);   // 0x00993EA0
};
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS
#define FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS_NESTED
#include "engine/CPSCSplineBase.h"
void NParticleEngine::CPSCSplineBase::CSplinePosParamData::WriteBinary(CDataOutputStream& out) const
{
    out.WriteEBOOL(MaintainSplineShape);
    unsigned long count = SplinePosParam.size();
    out.WriteULONG(count);
    for (unsigned long i = 0; i < count; ++i)
        out.WriteULONG(SplinePosParam[i]);
}
