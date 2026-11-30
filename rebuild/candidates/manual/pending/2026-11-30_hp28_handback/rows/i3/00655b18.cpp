// std::_List_base<NPlayerGui::CDrawDamage::SDamageValue>::_List_base(const allocator<SDamageValue>&) -- STLport 4.6 _list.h: clear the
// allocator proxy's node word, allocate the 0x14-byte sentinel node and link it to itself
// Leaf: ??0?$_List_base@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE@ABV?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655B18, thiscall, `ret 4`, size-optimised (`pop ecx` after malloc, no null test); callers
//   0x0064D3F8 (the CDrawDamage ctor 0x0064D3DA) and 0x00655E99 inside 0x00655E92, an uncatalogued list(const allocator&) wrapper with 0
//   rel32 sites and 0 absolute references (dead COMDAT); every rel32 site in .text (tools/callsites.py).
// Identity (HP28, item 3): the CDrawDamage ctor 0x0064D3DA, ported onto engine/NPlayerGui_CDrawDamage.h, builds the header's
//   `std::list<SDamageValue> DamageValues` (Ego_r CDrawDamage::DamageValues) and calls this STLport spelling here; the 0x14-byte node is
//   _List_node<SDamageValue> (two links + the 12-byte Ego_r SDamageValue). Compiler-derived STLport spelling (both PDBs are Dinkumware
//   builds: done-equivalent, NF301), as the sibling 0x00655B4E (NF518); its destructor is the landed 0x0043FCF0. Was the stand-in
//   ?std_list_allocate_sentinel_0x14@@YIPAPAXPAPAXPAX1@Z (a made-up __fastcall over a local node model).
// Form: the explicit instantiation of stlport/fable_containers.h's _List_base constructor (default branch), with the old row's /Os pragma
//   (0x00655B4E's form).
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawDamage.h"
template std::_List_base<NPlayerGui::CDrawDamage::SDamageValue, std::allocator<NPlayerGui::CDrawDamage::SDamageValue> >::_List_base(const std::allocator<NPlayerGui::CDrawDamage::SDamageValue>&);
