// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- (vector<CCombatAction>) STLport growth insert for an 8-byte counted-pointer element: allocate size + max(size, fill_len) elements, copy-construct the head, x (once, or fill_len times) and the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCCombatAction@@V?$allocator@VCCombatAction@@@std@@@std@@IAEXPAVCCombatAction@@ABV3@ABU__false_type@2@I_N@Z
// Leaf (agent BEH42 uBA): the full mangled self (self_symbols.tsv), was its prefix (strict leaf graded LEAF_MISMATCH on the prefix).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B3350, 218 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CCombatAction`; evidence: the landed CCombatSequenceBase::PushAction 0x008B0B10 calls it for CombatActions (vector<CCombatAction>; CCombatAction is Ego_r's 8-byte { CCountedPointer<CCombatActionBase> CreatureAction; }).
//   Family F011 (17 byte-identical bodies, one COMDAT per element type): the manifest label "std_vector_Reallocate" is
//   propagated and behavioural. STLport 4.6 vector.c `_M_insert_overflow(pos, x, const __false_type&, fill_len, atend)`
//   (no EH: _STLP_TRY/_STLP_UNWIND are empty) with the three range helpers out of line.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy 0x008B24F0 (head and tail), __uninitialized_fill_n
//   0x008B2530 (fill_len != 1), __destroy_aux 0x008B3010 (_M_clear's _Destroy), free 0x00BFEA14 (deallocate behind its null
//   test). The helpers are this element type's own COMDATs next to this body and are `__fastcall` in retail (first two
//   arguments in ecx/edx, the value and the tag on the stack, `ret 8` / `ret 4`).
// Shape: `(max)` through its references (`lea ecx,[esp+24h]` / `jb` / `lea ecx,[esp+10h]`), len in ebp, new_start in ebx,
//   the fill_len == 1 placement copy inline (both words, Info->RefCount bumped when set). Every __false_type temporary
//   lands on the atend argument slot (even while atend is still live: the tag is empty and never written); that needs
//   the same-TU noinline helper bodies -- with bare declarations the first tag gets its own frame byte.
// Port (agent DEF38, 2026-12-07, BEH45 HEADER_REQUESTS): onto stlport/fable_containers.h's vector (the STLport 4.6 stl/_vector.c body)
//   with three existing opt-ins that keep the three range helpers as same-TU noinline __fastcall bodies, the tag by reference:
//   FABLE_STLP_OUTOFLINE_UNINIT_COPY (__uninitialized_copy, 0x008B24F0), FABLE_STLP_OUTOFLINE_UNINIT_FILL_N (__uninitialized_fill_n,
//   0x008B2530) and FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL (__destroy_aux, 0x008B3010, reached through _M_clear's _Destroy);
//   was a row-local `namespace std` model of the same text. No header change: the leaf and its relocations are identical to the
//   row-local object's (BEH45 tried the overflow opt-ins without the __destroy_aux one).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"                       // Ego_r: 8 bytes (agent BEH42 uBA: the shared header)

template void std::vector<CCombatAction>::_M_insert_overflow(CCombatAction*, const CCombatAction&, const std::__false_type&, unsigned int, bool);
