// std::_Rb_tree<CCharString, pair<const CCharString, unsigned long>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree constructor: the base
//   constructor allocates the header (0x0057932F), then count 0 and the empty header (_M_empty_initialize)
// Leaf: ??0?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAE@ABU?$less@VCCharString@@@1@ABV?$allocator@U?$pair@$$CBVCCharString@@K@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579599, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::TutorialSoundHandles (+0x134): map<CCharString, unsigned long>; the call chain map 0x00579B0A -> _Rb_tree 0x00579599 -> _Rb_tree_base 0x0057932F is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). The PDBs are Dinkumware builds:
//   the STLport spelling follows by template structure (R35-3; precedent the EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C, DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?Container_InitSmall1@ListNodeOwner_00579599@@QAEPAU1@KK@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
template std::_Rb_tree<CCharString, std::pair<const CCharString, unsigned long>, std::_Select1st<std::pair<const CCharString, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long> > >::_Rb_tree(const std::less<CCharString>&, const std::allocator<std::pair<const CCharString, unsigned long> >&);
