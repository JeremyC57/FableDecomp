// std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> >::_List_base(const allocator<...>&) -- STLport 4.6 _list.h:
// clear the allocator proxy's node word, allocate the 0x10-byte sentinel node and link it to itself
// Leaf: ??0?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655B33, thiscall, `ret 4`, size-optimised (`pop ecx` after malloc, no null test); callers
//   0x0064F6B8 (the CDrawQuestInfo ctor 0x0064F659) and 0x006567E1 (an unrowed list(const allocator&) wrapper after 0x006567CB); every rel32
//   site in .text (tools/callsites.py).
// Identity (HP28, R520-1 / F520-1): the CDrawQuestInfo ctor 0x0064F659, ported onto engine/NPlayerGui_CDrawQuestInfo.h, builds the header's
//   `std::list<CCountedPointer<CQuestInfoElement> > Elements` (Ego_r CDrawQuestInfo::Elements) and calls this STLport spelling here; the
//   0x10-byte node is _List_node<CCountedPointer<CQuestInfoElement> > (two links + the 8-byte counted pointer). Compiler-derived STLport
//   spelling (both PDBs are Dinkumware builds: done-equivalent, NF301), as the sibling 0x00655B4E (NF518). Was the stand-in
//   ?std_list_allocate_sentinel_0x10@@YIPAPAXPAPAXPAX1@Z (a made-up __fastcall over a local node model).
// Form: the explicit instantiation of stlport/fable_containers.h's _List_base constructor (default branch), with the old row's /Os pragma
//   (0x00655B4E's form).
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
template std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::_List_base(const std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> >&);
