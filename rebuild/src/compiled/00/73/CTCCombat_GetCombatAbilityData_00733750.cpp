// CTCCombat::GetCombatAbilityData(const_iterator& it, ECombatAbilityInterfaceType) const -- the const overload: run the non-const lookup on a null-started
// iterator and, on success, hand the found node back through the caller's const_iterator
// Leaf: ?GetCombatAbilityData@CTCCombat@@ABE_NAAU?$_Rb_tree_iterator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Const_traits@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@2@@std@@W4ECombatAbilityInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00733750, length 49 bytes (+ int3 padding), `ret 8`.
// Identity (FINDINGS chunk 391: 0x00733620 is the non-const CTCCombat::GetCombatAbilityData(iterator&, ECombatAbilityInterfaceType); landed here as
//   CTCCombat::GetBlockAbilityIterator(CBlockAbilityIterator*, long) over a "block-ability finder"): Ego_r.pdb has exactly two overloads, `?GetCombatAbilityData@CTCCombat@@AAE_NAAV?$_Tree_iterator...` (private) and
//   `?GetCombatAbilityData@CTCCombat@@ABE_NAAV?$_Tree_const_iterator...` (private const); this body is the const one -- it
//   forwards its second argument unchanged to 0x00733620 (so the argument is the same ECombatAbilityInterfaceType), passes a local
//   iterator by reference and copies the node into the caller's iterator, the usual const -> non-const forwarder
//   (an STLport iterator converts to a const_iterator, never back). Callers: CTCCombat::SetStruck 0x00734C60 (0x00734CE6).
// Shape: the one-word iterator local lives in the `push ecx` frame slot and is constructed from a null node (the
//   store scheduled after the pushes); `if (lookup(found, type)) { it = found; return true; } return false;` with
//   the found node re-read from the frame.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00734C60, whose file defines this function and calls it; it has no code of its own.
#include "../src/compiled/00/73/CTCCombat_SetStruck_00734c60.cpp"
