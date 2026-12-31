// std::vector<CSoundBankEntry>::_M_insert_overflow(CSoundBankEntry* position, const CSoundBankEntry& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path of the sound-bank entry vector: allocate old+max(old,n), copy the head, construct n copies of x, copy the tail unless inserting at the end, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@IAEXPAVCSoundBankEntry@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AECC, 250 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity: the only caller is vector<CSoundBankEntry>::_M_fill_insert 0x0046AD59 (this chunk). Catalog label
//   "Vector_Reallocate" is behavioural.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Shape: STLport 4.x `_M_insert_overflow(..., const __false_type&, ...)` verbatim (the landed 0x0046916B CRGBColour
//   template): `len = old + max(old, n)` with the const-reference `max` (`lea eax,[ebp+14h] ; jb ; lea eax,[ebp-8]`),
//   the signed `idiv` element count of the size TU, `allocate(len)` = `len ? malloc(len * 20) : 0`, the inlined
//   null-checked placement copies (`rep movsd` x5), the `n == 1` special case then the inlined __uninitialized_fill_n,
//   the tail copy unless atEnd (its end pointer homed in the dead atEnd slot), `_M_clear()` (trivial destructor: only
//   `if (_M_start) free(_M_start)`) and `_M_set`.
// Model: Ego_r.pdb CSoundBankEntry (20 bytes, implicit bitwise copy); the three STLport vector words.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<CSoundBankEntry>::_M_insert_overflow(CSoundBankEntry*, const CSoundBankEntry&, const std::__false_type&, unsigned int, bool);
#pragma optimize("y", on)   // the state at the end of the unit is the one VC7.1 compiles the template instances with
