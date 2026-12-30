// std::remove_copy_if(NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last, NPlayerTargeting::CTargetPoint* result, CFilter_Bind2 pred) -- copy to result every target point that is outside the field of view or targetable from behind; returns the new end
// Leaf: ??$remove_copy_if@PAVCTargetPoint@NPlayerTargeting@@PAV12@V?$CFilter_Bind2@VCThingFilter_IsInFOV@@V?$unary_negate@VCThingFilter_IsTargetableBehind@?A0x04691be6@@@std@@@@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@00V?$CFilter_Bind2@VCThingFilter_IsInFOV@@V?$unary_negate@VCThingFilter_IsTargetableBehind@?A0x04691be6@@@std@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080A850, 146 bytes, /Gr `__fastcall` (first in ecx, last in edx --
//   spilled to the `push ecx` frame word), result and the 8-byte CFilter_Bind2 by value on the stack, `ret 0Ch`.
// Name: STLport `remove_copy_if<CTargetPoint*, CTargetPoint*, CFilter_Bind2<CThingFilter_IsInFOV,
//   unary_negate<`anonymous namespace'::CThingFilter_IsTargetableBehind> > >` (the remove_if half after the inlined
//   find_if; Ego_r.pdb's Dinkumware counterpart is `_Remove_if<..>`, donor 0x00804080). The catalog's
//   "std_copy_if_WithOperator" is descriptive.
// Callees: CThingFilter_IsInFOV::operator()(const CTargetPoint&) const 0x006A7380, `anonymous namespace'::
//   CThingFilter_IsTargetableBehind::operator()(const CTargetPoint&) const 0x008091A0, CBaseIntelligentPointer::
//   GetPItem 0x00A01B50 / SetPItem 0x00A01B90.
// Layout: Ego_r.pdb CFilter_Bind2 {F1, F2 pointers}; NPlayerTargeting::CTargetPoint (0x1c).
// Shape: STLport `for (; first != last; ++first) if (!pred(*first)) { *result = *first; ++result; } return result;`;
//   the bind is `(*F1)(t) && (*F2)(t)` with F2 STLport's `!_M_pred(x)` (the unary_negate's only member is the filter,
//   so F2 itself is its `this`); the copy is CTargetPoint's implicit operator= (the landed 0x00807B70 form).
class CThing;

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                      // +0x04
    CBaseObject* GetPItem() const;                             // 0x00A01B50
    void SetPItem(CBaseObject*a0);                          // 0x00A01B90
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        SetPItem((CBaseObject*)(((CThing*)other.GetPItem())));
        return *this;
    }
};
#include "engine/C3DVector.h"
namespace NPlayerTargeting {
class CTargetPoint { public:                                     // 0x1c bytes
    CIntelligentPointer<CThing> PThing;                   // +0x00
    long Index;                                           // +0x08
    C3DVector TargetingPosition;                          // +0x0C
    long FrameRejected;                                   // +0x18
};
}
using NPlayerTargeting::CTargetPoint;

class CThingFilter_IsInFOV { public:
    unsigned char _pad00[0x24];
    bool operator()(const CTargetPoint& point) const;     // 0x006A7380
};

namespace {
class CThingFilter_IsTargetableBehind { public:
    typedef CTargetPoint argument_type;
    bool operator()(const CTargetPoint& point) const;     // 0x008091A0
};
}

namespace std {
template <class _Predicate> class unary_negate {
protected:
    _Predicate _M_pred;
public:
    bool operator()(const typename _Predicate::argument_type& __x) const { return !_M_pred(__x); }
};
}

template <class TF1, class TF2> class CFilter_Bind2 { public:
    TF1* F1;                                              // +0x0
    TF2* F2;                                              // +0x4
    template <class T> bool operator()(const T& t) const { return (*F1)(t) && (*F2)(t); }
};
typedef CFilter_Bind2<CThingFilter_IsInFOV, std::unary_negate<CThingFilter_IsTargetableBehind> > Pred;

namespace std {
template <class _InputIter, class _OutputIter, class _Predicate>
_OutputIter __fastcall remove_copy_if(_InputIter __first, _InputIter __last, _OutputIter __result, _Predicate __pred)
{
    for (; __first != __last; ++__first)
        if (!__pred(*__first)) {
            *__result = *__first;
            ++__result;
        }
    return __result;
}

template CTargetPoint* __fastcall remove_copy_if(CTargetPoint*, CTargetPoint*, CTargetPoint*, Pred);
}