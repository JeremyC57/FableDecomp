// C3DMeshStripifier::C3DMeshStripifier() -- default constructor.
// Leaf: ??0C3DMeshStripifier@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8DF70, length 46 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored, 0x0129DF20, is
// C3DMeshStripifier (rtti-vtables.tsv). Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0.
//
// Shape: base ctor, own vtable, then the inline constructors of the two counted pointers: four null words at
// +4..+0x10 (being members' constructors, they keep the vtable store ahead of the zero stores), a 3.0f cache-cost weight at +0x14 and a 500 iteration/strip-length limit at +0x18 (the
// scheduler shares one zero register and hoists the `xor` above the vtable store). Member names are
// descriptive.
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // 0x0099A300
    CBaseClassNonCopyable();                                    // 0x0099A2F0
};

#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_DTOR
#include "engine/CCountedPointer.h"
class CTriangleStripifierBase;

class C3DMeshStripifier : public CBaseClassNonCopyable { public:
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierFast;    // +0x04
    CCountedPointer<CTriangleStripifierBase> TriangleStripifierHigh;    // +0x0c
    float m_cacheWeight;                        // +0x14 = 3.0f
    long m_maxStripLength;                      // +0x18 = 500
    C3DMeshStripifier();
};

C3DMeshStripifier::C3DMeshStripifier()
    : CBaseClassNonCopyable()
    , m_cacheWeight(3.0f)
    , m_maxStripLength(500)
{
}