// std::vector<NUISystem::CMenuEntry*>::push_back(CMenuEntry* const& x) -- STLport append of a pointer: copy into the spare slot, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@QAEXABQAVCMenuEntry@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056DCE0, 50 bytes, `ret 4`.
// Name (LF6 link-first, 2026-12-20): FableWin.pdb spelling above (one PDB set); the retail caller 0x0056AD40 binds this address under it (census;
//   link probe wrong binding: it bound the pick-any copy in 0x0056AD40). Was a CRetailVector_dword stand-in with a made-up member name.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY keeps _M_insert_overflow (its own row 0x0056D850) a call, as retail.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // the overflow path 0x0056D850 is its own row (retail calls it)
#include "stlport/fable_containers.h"
namespace NUISystem { class CMenuEntry; }

template void std::vector<NUISystem::CMenuEntry*>::push_back(NUISystem::CMenuEntry* const&);
