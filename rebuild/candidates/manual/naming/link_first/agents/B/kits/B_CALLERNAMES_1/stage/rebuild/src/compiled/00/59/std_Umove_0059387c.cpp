#pragma optimize("s", on)
// std::uninitialized_fill_n(CFadeInFadeOutBase* first, unsigned int n, const CFadeInFadeOutBase& x)
// Leaf: ??$uninitialized_fill_n@PAVCFadeInFadeOutBase@@IV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@IABV1@@Z
#pragma optimize("y", off)
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL    // __uninitialized_fill_n 0x00592FD5, out of line
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
class CFadeInFadeOutBase;
template CFadeInFadeOutBase* __fastcall std::uninitialized_fill_n(CFadeInFadeOutBase*, unsigned int, const CFadeInFadeOutBase&);
