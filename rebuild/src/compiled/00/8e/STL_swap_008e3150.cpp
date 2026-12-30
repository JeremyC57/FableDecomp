// std::iter_swap(C3DVector* a, C3DVector* b) -- exchange two 12-byte vectors through a frame temporary
// Leaf: ??$iter_swap@PAVC3DVector@@PAV1@@std@@YIXPAVC3DVector@@0@Z
// Name: FableWin.pdb (one PDB name set): the iter_swap of __partition<C3DVector*> (0x008E3430) in the same object.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E3150, length 66 bytes (`ret`, no stack arguments).
// Identity: no direct callers; the body sits in the /Gr STLport algorithm block of the ice-troll icicle TU next to
//   CIsUsableIciclePoint::operator() 0x008E2E40 and the C3DVector __partition 0x008E3430 (whose inlined iter_swap is
//   this same swap). The catalog label "GFToScreen" is propagated from a byte twin; 0x008E2DB0 is the other copy (a second 12-byte instantiation of the same template).
// Shape: STLport 4.x `swap(T& a, T& b) { T tmp = a; a = b; b = tmp; }` from a /Gr TU (`__fastcall`: a in ecx, b in
//   edx). The temporary is copied word by word through eax into the 12-byte frame, `a = b` through esi from the
//   copied `b` pointer (`mov eax,edx`), and the temporary is written back through ecx/eax/ecx. C3DVector needs its
//   memberwise user copy constructor: with the implicit one VC7.1 keeps the temporary in ebx/esi/edi (no frame).
#include "engine/C3DVector.h"

namespace std {
template <class _ForwardIter1, class _ForwardIter2>
inline void __fastcall iter_swap(_ForwardIter1 __a, _ForwardIter2 __b)
{
    C3DVector __tmp = *__a;
    *__a = *__b;
    *__b = __tmp;
}
template void __fastcall iter_swap<C3DVector*, C3DVector*>(C3DVector*, C3DVector*);
}