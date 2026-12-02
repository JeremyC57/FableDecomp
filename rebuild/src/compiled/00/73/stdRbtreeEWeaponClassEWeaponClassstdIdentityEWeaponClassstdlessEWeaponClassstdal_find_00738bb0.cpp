// Fully typed const search over the blocking ability's EWeaponClass set.
// Leaf: ??$find@W4EWeaponClass@@@?$_Rb_tree@W4EWeaponClass@@W41@U?$_Identity@W4EWeaponClass@@@std@@U?$less@W4EWeaponClass@@@3@V?$allocator@W4EWeaponClass@@@3@@std@@QBE?AU?$_Rb_tree_iterator@W4EWeaponClass@@U?$_Const_traits@W4EWeaponClass@@@std@@@1@ABW4EWeaponClass@@@Z
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "engine/EWeaponClass.h"
#include "stlport/fable_map.h"

typedef std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass> > WeaponClassTree;
template WeaponClassTree::const_iterator WeaponClassTree::find<EWeaponClass>(const EWeaponClass&) const;
