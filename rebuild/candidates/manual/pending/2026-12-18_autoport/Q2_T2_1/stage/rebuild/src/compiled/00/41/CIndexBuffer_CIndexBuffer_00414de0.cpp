// std::vector<CCharString>::vector(const allocator<CCharString>& a) -- the empty vector: start, finish and end of storage all null
// Leaf: ??0?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@ABV?$allocator@VCCharString@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414DE0, thiscall `ret 4`: three null stores, return this.
// Identity: STLport 4.6 _vector.h `explicit vector(const allocator_type& __a = allocator_type()) : _Vector_base<_Tp, _Alloc>(__a) {}`
//   (stlport/fable_containers.h). reloc_bindings binds this spelling -> 0x00414DE0 from the landed caller 0x00CBFB7D. The landed
//   `CIndexBuffer::CIndexBuffer(int)` over a three-int stand-in (a propagated catalog label) was a placeholder.
// Shape: explicit instantiation emits the header's inline constructor as its own COMDAT.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

template std::vector<CCharString>::vector(const std::allocator<CCharString>& a);
