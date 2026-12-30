// std::_Rb_tree<EWeaponClass, EWeaponClass, _Identity, ..>::_M_erase(node) -- frees a node and everything below it
// Leaf: ?_M_erase@?$_Rb_tree@W4EWeaponClass@@W41@U?$_Identity@W4EWeaponClass@@@std@@U?$less@W4EWeaponClass@@@3@V?$allocator@W4EWeaponClass@@@3@@std@@AAEXPAU?$_Rb_tree_node@W4EWeaponClass@@@2@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450930, 45 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types. The tree is a set<EWeaponClass>.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
enum EWeaponClass;
template void std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass> >::_M_erase(std::_Rb_tree_node<EWeaponClass> *);
