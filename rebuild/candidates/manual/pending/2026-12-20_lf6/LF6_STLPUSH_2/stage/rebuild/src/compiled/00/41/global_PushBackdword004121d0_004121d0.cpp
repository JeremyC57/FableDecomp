// std::vector<ETutorialCategory>::push_back(const ETutorialCategory& x) -- STLport append of an enum: copy into the spare slot, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAEXABW4ETutorialCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004121D0, 50 bytes, `ret 4`.
// Name (LF6 link-first, 2026-12-20): the spelling above; the retail caller 0x0040B790 binds this address under it (census; link probe
//   wrong binding: it bound the pick-any copy in 0x0040B790). Was a CRetailVector_dword stand-in with a made-up member name.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY keeps _M_insert_overflow (its own row 0x00411A10, the __false_type
//   overload STLport picks for an enum) a call, as retail.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // the overflow path 0x00411A10 is its own row (retail calls it)
#include "stlport/fable_containers.h"
enum ETutorialCategory { ETutorialCategory_Force32 = 0x7fffffff };   // enumerators not needed (as the landed overflow row 0x00411A10)

template void std::vector<ETutorialCategory>::push_back(const ETutorialCategory&);
