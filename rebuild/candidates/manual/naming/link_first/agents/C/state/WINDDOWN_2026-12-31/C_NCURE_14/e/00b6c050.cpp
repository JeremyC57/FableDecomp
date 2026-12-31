// std::vector::erase(iterator first, iterator last) -- (vector<CVertexShader >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, run each vacated element's virtual destructor, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCVertexShader@@V?$allocator@VCVertexShader@@@std@@@std@@QAEPAVCVertexShader@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6C050, 77 bytes, thiscall, `ret 8`, returns first.
// Identity: vector<CVertexShader > -- proven; evidence: its callers are the landed vector<CVertexShader>::resize 0x00B6CBD0 and the CEngineLandscapeRenderer deleting destructor 0x00B6CAB0; its __copy 0x00B6B610 assigns the counted CVertexShaderData pointer (count +0x10, virtual delete) of CVertexShader (Ego_r.pdb 8 bytes); RTTI vtable 0x0129B3D0 .?AVCVertexShader@@.
// Label: the manifest's "Vector_Erase_CVertexShader" is propagated across byte-identical bodies; this is STLport 4.6
//   `vector::erase(iterator, iterator)` (8-byte elements: `add esi,8`).
// Callees: std::__copy<CVertexShader*, CVertexShader*, int> @ 0x00B6B610 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference and `(int*)0` on the stack; retail homes the empty tag in the LIVE `first`
//   slot, which VC7.1 does only when it sees that the __copy body never touches the tag, so the body is in view), then CVertexShader's virtual destructor (vtable slot 0, `push 0 ; call [edx]`) per destroyed element.
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`.
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CVertexShader.h"
#include "stlport/fable_containers.h"

template std::vector<CVertexShader>::iterator std::vector<CVertexShader>::erase(iterator, iterator);
