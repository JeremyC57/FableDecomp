// _global::Copy_CActionInputControl(const CActionInputControl* first, const CActionInputControl* last, CActionInputControl* result, const random_access_iterator_tag&, int*) -- STLport __copy<CActionInputControl*>: counted forward assignment of 28-byte elements, returns the advanced result
// Leaf: ??$__copy@PAVCDateAndTime@@PAV1@H@std@@YIPAVCDateAndTime@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040E350, 72 bytes (+8 int3 pad). No callees.
//
// Retail bytes:  push ebx ; mov ebx,ecx ; sub edx,ebx ; mov ecx,edx ; mov eax,0x92492493 ; imul ecx ;
//   add edx,ecx ; sar edx,4 ; mov eax,edx ; shr eax,0x1f ; add eax,edx ; test eax,eax ; jle R ;
//   push esi ; mov edx,eax ; mov eax,[result] ; push edi ; L: mov esi,ebx ; mov edi,eax ;
//   mov ecx,7 ; add ebx,0x1c ; add eax,0x1c ; dec edx ; rep movsd ; jne L ; pop edi ; pop esi ;
//   pop ebx ; ret 0xc ; R: mov eax,[result] ; pop ebx ; ret 0xc
// STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the
// signed count `last - first` (0x92492493 multiply + `sar 4` = divide by 28) computed once, the
// element's implicit operator= a 7-dword `rep movsd`, both pointers stepped by 0x1C, the advanced
// result returned. /Gr algorithm TU: __fastcall (first ecx, last edx; result, the tag reference and
// the null distance pointer on the stack -> `ret 0xc`). The manifest label
// `_Copy_impl<CActionInputControl*,CActionInputControl*>` names the element correctly (FableWin.pdb
// is a later Dinkumware build where this helper is `std::_Copy_impl`). Ego_r.pdb CActionInputControl
// (0x1C): GameAction +0, ControllerType +4, KeyboardKey +8, XboxButton +0xC, MouseButton +0x10,
// ControlDirection C2DVector +0x14.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CDateAndTime.h"
template CDateAndTime* __fastcall std::__copy<CDateAndTime*, CDateAndTime*, int>(CDateAndTime*, CDateAndTime*, CDateAndTime*, const std::random_access_iterator_tag&, int*);
