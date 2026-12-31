// std::vector<CSoundBankEntry>::_M_fill_insert(CSoundBankEntry* position, unsigned int n, const CSoundBankEntry& x) -- STLport insert of n copies of a sound-bank entry: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@QAEXPAVCSoundBankEntry@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AD59, 337 bytes, thiscall `ret 0Ch`; size TU with a frame pointer.
// Identity: the only caller is vector<CSoundBankEntry>::resize(n, x) 0x0046ACCE (landed; its single caller resize(n)
//   0x0046ACA8 serves GFSerialiseVectorBinaryIn<CSoundBankEntry>). Catalog label "Vector_Insert" is behavioural.
// Callees: uninitialized_fill_n(first, n, x) 0x0046AEAA (__fastcall, the null-checked `rep movsd` loop),
//   _M_insert_overflow(position, x, const __false_type&, n, atend) 0x0046AECC (this chunk).
// Shape: STLport 4.x `_M_fill_insert` verbatim for a non-POD element (STLport's type traits say __false_type for every
//   class): `x_copy` is a 20-byte frame copy (`rep movsd` x5), the element count is a signed `idiv` by 20 (size TU), the
//   inlined `_Construct` is the null-checked placement copy (`test ; je ; rep movsd`), __copy_backward and both `fill`
//   loops copy with `rep movsd`; the front-end uninitialized_fill_n result is dropped, and only the _M_insert_overflow
//   call materialises its tag (`__false_type()` with no user constructor: `xor eax,eax ; stosb` into [ebp-1], eax shared
//   with the `atend = false` push).
// Model: Ego_r.pdb CSoundBankEntry (ID, Filename, SymbolFilename, LipSyncBankHandle -- CDefString = one index -- and DVD),
//   20 bytes, implicit (bitwise) copy; the three STLport vector words.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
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
template void std::vector<CSoundBankEntry>::_M_fill_insert(CSoundBankEntry*, unsigned int, const CSoundBankEntry&);
