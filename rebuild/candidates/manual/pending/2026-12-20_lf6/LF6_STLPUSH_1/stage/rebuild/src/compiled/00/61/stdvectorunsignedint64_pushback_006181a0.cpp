// std::vector<unsigned __int64>::push_back(const unsigned __int64& x) -- STLport append of a 64-bit value: copy into the spare slot, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@_KV?$allocator@_K@std@@@std@@QAEXAB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006181A0, 58 bytes (+6 int3), `ret 4`.
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x00606300 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x00606300). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY keeps _M_insert_overflow (its own row) a call, as retail.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // the overflow path 0x00617370 is its own row (retail calls it)
#include "stlport/fable_containers.h"

template void std::vector<unsigned __int64>::push_back(const unsigned __int64&);
