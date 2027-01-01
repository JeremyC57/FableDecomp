// std::for_each(std::list<CAnimSet>::iterator first, std::list<CAnimSet>::iterator last, CMultiplyAnimSetAlphaBy f) -- scales the alpha of every anim set by a factor, clamped to [0, 1], keeping the previous alpha
// Leaf: ??$for_each@U?$_List_iterator@VCAnimSet@@U?$_Nonconst_traits@VCAnimSet@@@std@@@std@@VCMultiplyAnimSetAlphaBy@?A0x163fc14f@@@std@@YI?AVCMultiplyAnimSetAlphaBy@?A0x163fc14f@@U?$_List_iterator@VCAnimSet@@U?$_Nonconst_traits@VCAnimSet@@@std@@@0@0V12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007100A0, 106 bytes, `ret 0Ch`. Caller: CAnimateThing::SetMainAnim 0x0070D716.
// Constants: 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8.
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Shape: `alpha * factor` loads the factor first (`fld [f] ; fmul [alpha]`); the clamp is `if (<0) =0; else if (>1) =1;`; the
// inline SetAlpha reads the old alpha as a dword before the fstp of the new one.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CAnimSet {
public:
    unsigned char _pad[0x2c];
    float m_alpha;                                // +0x2C
    float m_previousAlpha;                        // +0x30
    void SetAlpha(float alpha)
    {
        m_previousAlpha = m_alpha;
        m_alpha = alpha;
    }
};
namespace {   // the PDBs have it in an anonymous namespace
class CMultiplyAnimSetAlphaBy {
public:
    float m_factor;                               // +0x00
    CMultiplyAnimSetAlphaBy(float factor) : m_factor(factor) {}
    void operator()(CAnimSet& set) const
    {
        float alpha = set.m_alpha * m_factor;
        if (alpha < 0.0f)
            alpha = 0.0f;
        else if (alpha > 1.0f)
            alpha = 1.0f;
        set.SetAlpha(alpha);
    }
};
}
typedef std::list<CAnimSet >::iterator CIterator;
template CMultiplyAnimSetAlphaBy __fastcall std::for_each(CIterator, CIterator, CMultiplyAnimSetAlphaBy);
