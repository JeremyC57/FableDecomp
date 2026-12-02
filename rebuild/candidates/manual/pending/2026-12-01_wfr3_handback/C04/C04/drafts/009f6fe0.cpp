// std::vector<CInputEventPackage>::push_back(const CInputEventPackage&) -- placement-copy at _M_finish when there is room (48-byte
//   elements, copy ctor @ 0x009F69B0), else _M_insert_overflow @ 0x009F6ED0 for one element at the end
// Leaf: ?push_back@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@QAEXABVCInputEventPackage@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6FE0, 59 bytes, thiscall, `ret 4`.
// Retail shape: push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ;
//   call 0x009F69B0 ; S: add dword ptr [esi+4],0x30 ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ;
//   push edx ; push eax ; push ecx ; mov ecx,esi ; call 0x009F6ED0 ; pop esi ; ret 4
// wfr3 C04 (u10): was the stand-in member ?PushBack_CElement48_009f69b0_009f6fe0@CRetailVector_CElement48_009f69b0@@ over local 48-byte
//   element and vector models. Identity: the element copy ctor 0x009F69B0 is Ego_r.pdb ??0CInputEventPackage@@QAE@ABV0@@Z (the landed
//   0x009F69B0 self; sizeof CInputEventPackage 0x30, the CInputManager event-package queue). Shape: the header's STLport push_back,
//   explicitly instantiated over engine/CInputEventPackage.h's typed layout (FABLE_RETAIL_CINPUTEVENTPACKAGE, as the landed 0x009F5690);
//   _M_insert_overflow declared only (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY); the implicit copy ctor stays out of line, as retail.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CINPUTEVENT_COPY
#include "engine/CInputEvent.h"
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#include "engine/CInputEventPackage.h"
template void std::vector<CInputEventPackage>::push_back(const CInputEventPackage&);
