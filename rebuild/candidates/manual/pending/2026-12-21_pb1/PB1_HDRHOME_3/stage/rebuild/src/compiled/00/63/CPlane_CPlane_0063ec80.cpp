// Leaf: ??0CPlane@@QAE@XZ
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ?M@C0063ec80@@QAEPAU1@XZ to the FableWin.pdb spelling ??0CPlane@@QAE@XZ that the
//   landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body from the copy owner
//   0x0063BBC0's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline + address-of home); comdat_cmp
//   IDENTICAL to 0x0063BBC0's copy, grade MATCH.
// Cleanup: carries the copy owner's row-local model of C2DBoxI, CPlane, CWorldMap (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
extern unsigned long GFastOneOverSqrtTable[128];
#include "engine/C3DVector.h"
class C2DBoxI
{ public:
    long TLX;
    long TLY;
    long BRX;
    long BRY;
};
class CPlane
{ public:
    C3DVector Normal;
    float     Distance;
    bool Initialise(const C3DVector& a, const C3DVector& b, const C3DVector& c);                        
    bool GetIntersectionWithLine(const C3DVector& point, const C3DVector& direction, C3DVector* out) const;  
};
class CWorldMap
{
public:
    virtual ~CWorldMap();
    void ClipLinePointsToMapBox(const C2DBoxI& box, C3DVector& point, C3DVector& towards) const;
};

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x0063EC80 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CPlane* ConstructOne()
{
    return new CPlane();
}
#pragma inline_depth()
}