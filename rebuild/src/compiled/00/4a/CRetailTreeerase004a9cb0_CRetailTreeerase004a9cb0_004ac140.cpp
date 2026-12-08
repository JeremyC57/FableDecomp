// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::~_Rb_tree() -- STLport 4.6 destructor of the set<long> tree: clear() (inline) erases every node through _M_erase and re-links the header, then the base _Rb_tree_base frees the header node
// Leaf: ??1?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AC140, 66 bytes, thiscall plain `ret`, /O2 (clear expanded; the /Os copy is 23 bytes).
// Identity: the set<long> tree destructor. The table binds this spelling here (witness 0x005AD305, CTCInventoryTrade::ApplyTattooCard's
//   local set<long>); ~CTCVillage 0x0065B598 destroys Ego_r CTCVillage::PlayersCrimes (set<long,std::less<long>,std::allocator<long> >,
//   retail +0x64) through it (0x0065B654); the CTCInventoryMap / CTCInventoryQuests set<long> rows (0x005FE840, 0x0060C900, 0x0060EEB0,
//   0x0061B610, 0x0061E6D0) emit it EQ here. Its callee 0x004A9CB0 is the same tree's _M_erase.
//   0x004AC8A0 / 0x00519F50 / 0x00517850 (~CMapDesc) are byte-identical bodies at their own addresses (no ICF in retail).
// Name: STLport 4.6.2 `_Rb_tree::~_Rb_tree` (`_tree.h`; clear and the base ~_Rb_tree_base inlined); std:: names are in no PDB name set,
//   so it takes the repo's STLport spelling (EXTRA_RULES 2026-11-20). Was the made-up ??1CRetailTree_erase004a9cb0@@QAE@XZ calling the
//   made-up ?Erase@CRetailTree_erase004a9cb0@@QAEXPAUnode@1@@Z; 0x0065B598 bound it as the made-up ??1CCrimeSet@@QAE@XZ.
// Callees: std::_Rb_tree<long,...>::_M_erase 0x004A9CB0, free 0x00BFEA14 (allocator<_Node>::deallocate).
// Model: the shared stlport/fable_map.h tree and its STLport destructor (explicit instantiation); the TU is /O2 as retail.
#include "stlport/fable_map.h"
template std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::~_Rb_tree();
