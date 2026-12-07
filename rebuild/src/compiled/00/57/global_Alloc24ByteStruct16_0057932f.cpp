// std::_Rb_tree_base<pair<const CCharString, unsigned long>, allocator<...> >::_Rb_tree_base(const allocator&) -- STLport tree base constructor: clear the
//   header pointer, then allocate the 24-byte header node (16-byte link + key + value)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCCharString@@K@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCCharString@@K@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057932F, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::TutorialSoundHandles (+0x134): map<CCharString, unsigned long>; the call chain map 0x00579B0A -> _Rb_tree 0x00579599 -> _Rb_tree_base 0x0057932F is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). The PDBs are Dinkumware builds:
//   the STLport spelling follows by template structure (R35-3; precedent the EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C, DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?Alloc_24ByteStruct_16@@YIPAPAXPAPAXPAX1@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
template std::_Rb_tree_base<std::pair<const CCharString, unsigned long>, std::allocator<std::pair<const CCharString, unsigned long> > >::_Rb_tree_base(const std::allocator<std::pair<const CCharString, unsigned long> >&);
