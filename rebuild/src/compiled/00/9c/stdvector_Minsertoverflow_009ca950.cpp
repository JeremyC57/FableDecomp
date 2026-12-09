// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- (vector<CUnprovenElement_009ca950*>) STLport POD growth insert: allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@PAVCDataBankEntry@NGameText@@V?$allocator@PAVCDataBankEntry@NGameText@@@std@@@std@@IAEXPAPAVCDataBankEntry@NGameText@@ABQAV34@ABU__true_type@2@I_N@Z
// Respell + header port (agent DEF71, 2026-12-09, run stlsel; queue line acctB_b13b2 0x009CA950): the element was the placeholder CUnprovenElement_009ca950 in a
//   row-local namespace std model (self ?_M_insert_overflow@?$vector@PAVCUnprovenElement_009ca950@@...). Element NGameText::CDataBankEntry*: the call at 0x009C8C69 is the growth path of CDataBank::Entries.push_back (Ego_r.pdb: CArray<NGameText::CDataBankEntry*>); the table binds this spelling here (witness 009caa30).
//   Now the explicit instantiation of the shared stlport/fable_containers.h body (form of the landed 0x00433530). Bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CA950, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CUnprovenElement_009ca950*` -- DESCRIPTIVE element type: `CUnprovenElement_009ca950*` is a placeholder for an unidentified 4-byte pointer element; evidence: callers are NGameText::CDataBank code (vfunc 0x009C8C00, a range insert) -- probably vector<NGameText::CDataBankEntry*> (Ego_r holds one) but no caller names it.
//   Family F005 (40 byte-identical bodies, each its own COMDAT next to the TU that first instantiated it): the manifest
//   label "Vector_InsertN" is propagated and behavioural. STLport 4.6 `vector<_Tp>::_M_insert_overflow(pos, x,
//   const __true_type&, fill_len, atend)` (the protected POD overload, defined in the class body) verbatim.
// Callees: malloc 0x00BFEA0E (allocator::allocate), memmove 0x00BFEAE6 (__copy_trivial, head and tail), free 0x00BFEA14
//   (_M_clear's deallocate behind its null test).
// Shape: speed TU (the fill loop head aligned with `lea esp,[esp]`): `(max)` through its references (`lea ecx,[esp+20h]` /
//   `jb` / `lea ecx,[esp+0Ch]`), new_start homed in the dead fill_len slot and len in the pushed-ecx local, the fill
//   re-reading x through its reference each pass, then `_M_clear()` and `_M_set()`.
namespace NGameText { class CDataBankEntry; }
#include "stlport/fable_containers.h"
template void std::vector<NGameText::CDataBankEntry*>::_M_insert_overflow(NGameText::CDataBankEntry**, NGameText::CDataBankEntry* const&, const std::__true_type&, unsigned int, bool);
