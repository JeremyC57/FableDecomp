// NParticleEngine::CPSCAttractor::ReadBinary(CDataInputStream& in) -- read the attractor settings and its user points back (the mirror of WriteBinary 0x00B17F70; the position-param name word is skipped)
// Leaf: ?ReadBinary@CPSCAttractor@NParticleEngine@@UAEXAAVCDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B18390, 785 bytes, slot 15 of the CPSCAttractor vtable 0x012A04AC.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (slow path of every inlined read), CDataInputStream::Read3DVector 0x009950F0,
//   vector<C3DVector>::resize(size_type, const C3DVector&) 0x0075C040, called (_RESIZE_VALUE_DECL_ONLY).
// Model: engine/CPSCAttractor.h and engine/CDataInputStream.h; no class of its own.
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/C3DVector.h"
#include "engine/CDataInputStream.h"
#include "engine/CPSCAttractor.h"

namespace NParticleEngine {
void CPSCAttractor::ReadBinary(CDataInputStream& in)
{
    AttractorEnabled = in.ReadEBOOL();
    AttractorUseParamPosition = in.ReadEBOOL();
    AttractorInfluenceFallOff = in.ReadSLONG();
    AttractorPositionParam = in.ReadULONG();
    in.ReadULONG();
    AttractorInfluenceRadius = in.ReadFloat();
    AttractorInfluenceForce = in.ReadFloat();
    unsigned long count = in.ReadULONG();
    AttractorUserPointsArray.resize(count);
    for (unsigned long i = 0; i < count; ++i)
        AttractorUserPointsArray[i] = in.Read3DVector();
}
}
