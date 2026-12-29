// std::vector<CAttackHistoryCombo>::_M_insert_overflow(CAttackHistoryCombo* pos, const CAttackHistoryCombo& x, const __false_type&, size_type fill_len, bool atend) -- STLport vector growth for a 16-byte record: move into a size+max(size, n) block with x inserted fill_len times at pos
// Leaf: ?_M_insert_overflow@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXPAVCAttackHistoryCombo@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DCA50, 197 bytes (208 with int3 padding), thiscall `ret 14h`. Only caller: the vector's
//   `_M_fill_insert(pos, n, x)` 0x006DCCC0 (call site 0x006DCDBE, `_M_insert_overflow(pos, x, __false_type(), n, false)`).
//   The catalog label "CFeatDef_Vector_Resize" is descriptive (CFeatDef is a propagated _Uninit_copy label: the PDB
//   CFeatDef is 100 bytes, this element is 16). The element is CHeroExperienceDef::AttackHistoryCombos' record: the
//   def's transfer (0x006D91AB/0x006D91B9) serialises its last vector (+0xA8) through this TU's 16-byte vector code.
// Callees: malloc @ 0x00BFEA0E (allocator::allocate), __uninitialized_copy @ 0x006DBCE0 (x2, /Gr `__fastcall`),
//   __uninitialized_fill_n @ 0x006DBD90 (/Gr `__fastcall`), the 8-byte-element vector copy constructor @ 0x004F9408
//   (the record's first member), vector<CAttackHistoryCombo>::_M_clear() @ 0x004F963D (destroy the old range, free the block;
//   an identical-code-folded copy shared with another 16-byte vector).
// Layout: STLport vector {_M_start, _M_finish, _M_end_of_storage}; PDB CAttackHistoryCombo = { vector<pair<
//   EAttackHistoryType, EDamageAttribute> > AttackCombo; float Multiplier; } (the implicit copy constructor calls the
//   8-byte-pair vector copy at +0 and moves the float at +0xC as a dword).
// Shape: STLport 4.x `_M_insert_overflow(.., const __false_type&, ..)` verbatim (landed 0x00569E30 model): `old_size =
//   size(); len = old_size + (max)(old_size, fill_len)` (max through references: the `lea ecx` pick between the
//   spilled size and the fill_len slot), allocate, copy the prefix, `_Copy_Construct` (null-tested placement new of the
//   implicit copy constructor) when fill_len == 1 else fill_n, copy the suffix unless atend, `_M_clear()`, `_M_set`.
//   The tag-taking callees carry same-TU noinline bodies that never touch the tag, so VC7.1 homes every
//   `__false_type()` temporary on the live `atend` slot (`lea ecx,[esp+28h]`).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#include "stlport/fable_containers.h"
#include "engine/CAttackHistoryCombo.h"
namespace std {
template <> void vector<CAttackHistoryCombo>::_M_clear();   // 0x004F963D
template <> vector<pair<EAttackHistoryType, EDamageAttribute> >::vector(const vector<pair<EAttackHistoryType, EDamageAttribute> >&);   // 0x004F9408
}
template void std::vector<CAttackHistoryCombo, std::allocator<CAttackHistoryCombo> >::_M_insert_overflow(CAttackHistoryCombo *, CAttackHistoryCombo const &, std::__false_type const &, unsigned int, bool);
