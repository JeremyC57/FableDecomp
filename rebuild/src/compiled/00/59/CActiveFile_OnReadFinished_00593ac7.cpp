// std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::~_Rb_tree() -- STLport 4.6 destructor of the map<long, NUISystem::CComponent*> tree: clear() releases every node, then the base _Rb_tree_base frees the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593AC7, 23 bytes, thiscall plain `ret`, /Os (`pop ecx` after free).
// Identity: the landed CTCInventory::~CTCInventory 0x00589C55 destroys CTCInventory::AssignedIcons (+0x208) and ItemsMenuEntries (+0x1FC)
//   (Ego_r.pdb map<long,NUISystem::CComponent *,...>) through it (0x00589C7C / 0x00589C87); compiled on the shared stlport/fable_map.h
//   std::map, that row's object calls this spelling there and emits it as a COMDAT with these bytes, and emits the implicit ~map as
//   `jmp ~_Rb_tree`: retail's unreferenced 0x00593EE9 `jmp 0x00593AC7` (the same pair as the set<EWeaponClass> tree destructor
//   0x00451B07 and its `jmp` 0x0045358B). Its callee 0x00593235 is the same tree's clear (STLport _tree.h ~_Rb_tree() { clear(); }).
// Name: STLport 4.6.2 `_Rb_tree::~_Rb_tree` (`_tree.h`; the base ~_Rb_tree_base inlined), in no PDB name set (std:: names are not
//   carved): descriptive_names line. Was the made-up free ?OnReadFinished_13@@YIXPAUCActiveFile@@@Z (catalog "StdList_Dtor_00593ac7"),
//   calling clear by the made-up ?helper13@@YIXPAUCActiveFile@@@Z; 0x00589C55 bound it as the made-up ??1CComponentByLongMap@@QAE@XZ.
// Callees: std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::clear 0x00593235 (declared only:
//   FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE, so the TU calls the owner row's COMDAT), free 0x00BFEA14 (allocator<_Node>::deallocate).
// Model: the shared stlport/fable_map.h tree and its STLport destructor; the TU is /Os as retail.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree<long, std::pair<const long, NUISystem::CComponent*>,
                       std::_Select1st<std::pair<const long, NUISystem::CComponent*> >, std::less<long>,
                       std::allocator<std::pair<const long, NUISystem::CComponent*> > >::~_Rb_tree();
