// std::vector<CReverbEnvironmentEntry>::_M_fill_insert(CReverbEnvironmentEntry* position, unsigned int n, const CReverbEnvironmentEntry& x) -- STLport insert of n copies of a reverb environment: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@QAEXPAVCReverbEnvironmentEntry@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C022, 326 bytes, thiscall `ret 0Ch`; size TU with a frame pointer.
// Identity: the only caller is vector<CReverbEnvironmentEntry>::resize(n, x) 0x0046BF98 (insert(end(), n - size(), x)),
//   itself called only by resize(n) 0x0046BF72 (landed: GFSerialiseVectorBinaryIn<CReverbEnvironmentEntry>). The forge
//   label "Vector_Insert" (described as CAppearanceModifierGraphics::CEntry) is wrong about the element.
// Callees: uninitialized_fill_n(first, n, x) 0x0046C16A (__fastcall), _M_insert_overflow(position, x, const __false_type&,
//   n, atend) 0x0046C18C.
// Shape: STLport 4.x `_M_fill_insert` verbatim, as 0x0046AD59: `x_copy` is an 84-byte frame copy (`rep movsd` x0x15), the
//   element count is a signed `idiv` by 0x54, the inlined `_Construct` is the null-checked placement copy, __copy_backward
//   and both `fill` loops copy with `rep movsd`; only the _M_insert_overflow call materialises its tag (`xor eax,eax ; stosb`).
// Model: CReverbEnvironmentEntry is the PDB's 21-float POD (as the landed resize(n) 0x0046BF72); three STLport vector words.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<CReverbEnvironmentEntry>::_M_fill_insert(CReverbEnvironmentEntry*, unsigned int, const CReverbEnvironmentEntry&);
