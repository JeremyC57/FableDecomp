// std::vector<int>::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- STLport 4.6 _vector.h, the POD overload: allocate size + max(size, fill_len) elements, copy the head, fill, copy the tail, release the old block
// Leaf: ?_M_insert_overflow@?$vector@HV?$allocator@H@std@@@std@@IAEXPAHABHABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00568150, 216 bytes, thiscall, `ret 14h` (five arguments).
// Identity (proven): the callers are vector<int>::_M_fill_insert 0x005686C0 and the push_back of the local activity vector in CTCHeroOnlineScoreboard::OnSerialise 0x00560720,
//   which goes to CPersistContext::TransferVector<int> 0x00569F20 (Ego_r.pdb, FableWin.pdb).
// Callees: malloc 0x00BFEA0E, memmove 0x00BFEAE6 (head and tail), free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h, as row 0x0084B6E0; it had a vector of its own.
#include "stlport/fable_containers.h"
template void std::vector<int>::_M_insert_overflow(int*, const int&, const std::__true_type&, unsigned int, bool);
