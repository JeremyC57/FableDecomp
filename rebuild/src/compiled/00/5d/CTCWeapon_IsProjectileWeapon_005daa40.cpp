// CTCWeapon::IsProjectileWeapon() const -- the weapon definition's Class is the projectile class (3)
// Leaf: ?IsProjectileWeapon@CTCWeapon@@QBE_NXZ
// Retail: Fable.exe @ 0x005DAA40, 38 bytes; Ego_r.pdb same symbol. Body: a CDefPointer copy of WeaponDef (+0x0c), read
// Class (+0x2c), release the copy, then `cmp esi,3 ; sete al`.
// The static IsProjectileWeaponClass of the PDBs has its own row (0x005DA530) and is not called by this function.
// Layout: Ego_r.pdb CTCWeapon WeaponDef +0x0c; CWeaponDef Class +0x2c (retail = PDB here, as landed IsMeleeWeapon
// 0x005DAA00).
// Shape: /O2; the class comes from the inline GetWeaponClass() (copy, read, release) so the compare follows the release
// (`xor eax,eax ; cmp esi,3 ; sete al`); comparing inside the def-pointer scope computes it before the release into bl.
// TU: tc_weapon.cpp, one file with GetWeaponClass 0x005DA7F0, which holds this function too and is included below with no code of its own
//   (thin row).
#include "../src/compiled/00/5d/CTCWeapon_GetWeaponClass_005da7f0.cpp"
