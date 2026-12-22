// std::vector<unsigned __int64>::resize(size_type n) -- resize(n, _Tp()): the zero 64-bit value is a temporary in the frame
// Leaf: ?resize@?$vector@_KV?$allocator@_K@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618F80, 32 bytes, thiscall `ret 4`.
// Identity: in the PDB name sets (Ego_r.pdb, FableWin.pdb). The callee is the two-argument resize 0x00618EF0, whose insert is
//   _M_fill_insert 0x00617FD0 of the same vector. The earlier vector<EWeaponClass>::_Umove label was propagated.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?f@@YIPAHPAXHH@Z.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
namespace std {
template<> void vector<unsigned __int64>::resize(unsigned int, const unsigned __int64&);
template void vector<unsigned __int64>::resize(unsigned int);
}
