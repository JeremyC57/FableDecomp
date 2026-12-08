// std::vector<CFadeInFadeOutBase, allocator<CFadeInFadeOutBase> >::resize(size_type n) -- STLport 4.6 one-argument resize: forward to
//   resize(n, CFadeInFadeOutBase()) with a default-constructed 28-byte temporary
// Leaf: ?resize@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594DF4, 33 bytes, thiscall `ret 4`, /Os (`push ebp ; mov ebp,esp ; sub esp,1Ch` for the temporary,
//   whose address the constructor returns in eax and which is pushed after `push [ebp+8]`; `leave`).
// Identity: the constructor 0x00590D32 sizes CTCInventory::ContextSensitiveFadeTimes (+0x160; Ego_r.pdb vector<CFadeInFadeOutBase,
//   std::allocator<CFadeInFadeOutBase> >) through it (0x00590EAF); ported onto engine/CTCInventory.h (agent DEF58 run ca), that row calls
//   this spelling. Its two callees are the element's default constructor 0x00436560 (??0CFadeInFadeOutBase@@QAE@XZ, bound by the landed
//   0x0078918D) and the landed two-argument resize 0x00594CEE (?resize@...@QAEXIABVCFadeInFadeOutBase@@@Z, its own self).
// Name: Ego_r.pdb + FableWin.pdb ?resize@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@QAEXI@Z. Was the
//   made-up ?ResetEntry@CTimedEntryArray_00594df4@@QAEXK@Z (catalog CTimedEntryArray_00594df4::ResetEntry) over the row-local stand-ins
//   SEntry_00594df4 / CArray_00594df4 (bound as ??0SEntry_00594df4@@QAE@XZ 0x00436560 and ?Set@CArray_00594df4@@... 0x00594CEE); 0x00590D32
//   bound it as the made-up ?reserve@?$CPODVector@VCFadeInFadeOutBase@@@@QAEXK@Z.
// Model: the shared stlport/fable_containers.h vector, the one-argument resize visible but kept out of line
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE) and the two-argument overload declared only (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY:
//   0x00594CEE is its own row); engine/CFadeInFadeOutBase.h's out-of-line default constructor (FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR).
#pragma optimize("s", on)
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CFadeInFadeOutBase.h"
template void std::vector<CFadeInFadeOutBase>::resize(size_t);
