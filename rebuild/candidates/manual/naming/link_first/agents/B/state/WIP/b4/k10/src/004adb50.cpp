// std::vector<CTestQuest>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@IAEXPAVCTestQuest@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ADB50, 226 bytes (240 with padding), `ret 14h` (__fastcall).
// Callees: 0x00BFEA0E malloc / 0x00BFEA14 free (STLport's malloc allocator: `n != 0 ? malloc(n * 28) : 0`,
//   `if (p) free(p)`), 0x004AA060 __uninitialized_copy<CTestQuest*> (__fastcall first/last, result + tag on the stack),
//   0x004A89D0 CTestQuest copy constructor (the n == 1 placement construct, null-tested), 0x004AA0D0
//   __uninitialized_fill_n<CTestQuest*> (this chunk), 0x004ABD90 __destroy_aux<CTestQuest*> (the _M_clear destroy).
// Caller: vector<CTestQuest>::push_back / insert (the ActiveTestQuests vector of CWorld, cleared by 0x004A08D0).
// Layout: Ego_r.pdb CTestQuest (28 bytes, seven words); STLport vector {_M_start, _M_finish, _M_end_of_storage}.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"
template void std::vector<CTestQuest>::_M_insert_overflow(CTestQuest*, const CTestQuest&, const std::__false_type&, unsigned int, bool);
