// std::vector<C3DGeneratorObject>::erase(iterator first, iterator last) -- STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy each vacated element, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VC3DGeneratorObject@@V?$allocator@VC3DGeneratorObject@@@std@@@std@@QAEPAVC3DGeneratorObject@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A33510, 77 bytes, thiscall, `ret 8`, returns first.
// Identity (proven): bound ?erase@?$vector@VC3DGeneratorObject@@@std@@...@Z; the landed vector<C3DGeneratorObject>::resize 0x00A34DF0 names this callee; __copy 0x00A32170 is the landed C3DGeneratorObject copy; Ego_r.pdb C3DGeneratorObject is 64 bytes with CCharString ObjectName at +52.
// Callees: std::__copy<C3DGeneratorObject*> 0x00A32170 (landed), CCharString::~CCharString 0x0099EAE0 at +0x34 (ObjectName).
// Shape (family K021, representative 0x0074FB20): STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first,
//   _TrivialAss()); _Destroy(__i, _M_finish); _M_finish = __i; return __first;` -- __copy is the /Gr `__fastcall` out-of-line
//   template (last in ecx, finish in edx; first, the tag reference in a dead argument slot and `(ptrdiff_t*)0` on the stack),
//   then the __destroy_aux loop of direct destructor calls (0x40-byte stride). The landed H009 erase 0x00AD7C20 model.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DGeneratorObject.h"
template C3DGeneratorObject* std::vector<C3DGeneratorObject>::erase(C3DGeneratorObject*, C3DGeneratorObject*);
