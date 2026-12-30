// C3DMeshStripifier::C3DMeshStripifier() -- default constructor.
// Leaf: ??0C3DMeshStripifier@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8DF70, length 46 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored, 0x0129DF20, is
// C3DMeshStripifier (rtti-vtables.tsv). Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0.
//
// Shape: base ctor, own vtable, then the embedded buffer block's inline constructor: four null pointers at
// +4..+0x10, a 3.0f cache-cost weight at +0x14 and a 500 iteration/strip-length limit at +0x18 (the
// scheduler shares one zero register and hoists the `xor` above the vtable store). Member names are
// descriptive.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CCountedPointer.h"
class CTriangleStripifierBase;
extern template CCountedPointer<CTriangleStripifierBase>::~CCountedPointer();   // 0x00A8E000
class C3DMeshStripifier : public CBaseClassNonCopyable {
public:
    C3DMeshStripifier();
private:                                                                          // members: Ego_r.pdb
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierFast;              // +0x04
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierHigh;              // +0x0C
    float         MaxIndicesPerTriangle;                                          // +0x14
    unsigned long HighQualityMaxTriangles;                                        // +0x18
};
// The compiler writes the deleting destructor (row 0x00A8E040) with the class table, here.
C3DMeshStripifier::C3DMeshStripifier() : MaxIndicesPerTriangle(3.0f), HighQualityMaxTriangles(500) { }
