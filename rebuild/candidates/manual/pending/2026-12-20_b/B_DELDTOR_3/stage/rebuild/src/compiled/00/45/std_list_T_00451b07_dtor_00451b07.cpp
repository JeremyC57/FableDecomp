// std::_Rb_tree<EWeaponClass, EWeaponClass, _Identity<EWeaponClass>, less<EWeaponClass> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@W4EWeaponClass@@W41@U?$_Identity@W4EWeaponClass@@@std@@U?$less@W4EWeaponClass@@@3@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00451B07, 23 bytes, compiled for size.
// Identity (best evidence, caller binding): three references in the exe. ~CCombatAbilityBlockingData 0x00453E1A calls it on the member set<EWeaponClass>
//   (Ego_r.pdb type record), 0x0045358B is the 5-byte ~set<EWeaponClass> that jumps here, and 0x00465C54 calls it on a set of the same type.
//   It calls this tree's clear() 0x004512DA. No PDB name set lists STLport instances.
//   Was the stand-in ??1list_T_00451b07@std@@QAE@XZ (kit B_DELDTOR_3).
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EWeaponClass.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass> >::~_Rb_tree();
