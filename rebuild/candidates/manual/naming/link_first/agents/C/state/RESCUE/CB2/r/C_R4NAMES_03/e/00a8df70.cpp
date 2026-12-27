// C3DMeshStripifier::C3DMeshStripifier() -- default constructor.
// Leaf: ??0C3DMeshStripifier@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8DF70, length 46 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored, 0x0129DF20, is
// C3DMeshStripifier (rtti-vtables.tsv). Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0.
//
// Members: Ego_r.pdb (TriangleStripifierFast +0x04 and TriangleStripifierHigh +0x0C, both CCountedPointer<CTriangleStripifierBase>,
// MaxIndicesPerTriangle +0x14, HighQualityMaxTriangles +0x18). The destructor is the implicit one.
#include "engine/CCountedPointer.h"
class CTriangleStripifierBase;
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // 0x0099A300
    CBaseClassNonCopyable();                                    // 0x0099A2F0
};

class C3DMeshStripifier : public CBaseClassNonCopyable { public:
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierFast;   // +0x04
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierHigh;   // +0x0c
    float MaxIndicesPerTriangle;                                       // +0x14
    unsigned long HighQualityMaxTriangles;                             // +0x18
    C3DMeshStripifier();
};

C3DMeshStripifier::C3DMeshStripifier()
    : MaxIndicesPerTriangle(3.0f)
    , HighQualityMaxTriangles(500)
{
}
