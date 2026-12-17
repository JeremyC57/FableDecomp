// std::__uninitialized_copy(CCountedPointer<CJoystick>* first, CCountedPointer<CJoystick>* last, CCountedPointer<CJoystick>* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct
// [first, last) into raw storage at result (placement new per element: the copy bumps the shared count block), return the end
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCJoystick@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCJoystick@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5FCA0, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00a5fef0 calls this copy through the binder spelled as above (T = CCountedPointer<CJoystick>).
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CCountedPointer<CJoystick>
//   (FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI, as landed row 0x004477C0).
// Was the generated stand-in ?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z; its notes (pre-port, local models):
//   _Uninit_copy<pair<u64-ish 8B stride, refcounted 2nd dword>>. __fastcall first=ecx,last=edx,
//   dest+tag on stack (ret 8). base /O2 /Oy (no pragma). family len50 x31 (template 004477c0).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

class CJoystick;
typedef CCountedPointer<CJoystick> Counted;
template Counted* __fastcall std::__uninitialized_copy<Counted*, Counted*>(Counted*, Counted*, Counted*, const std::__false_type&);
