# Landing BEH38 (2026-12-07): uWT (CCombatActionBase::GetWeaponTrailUsedInStrikeAction)

| record | rows | kind |
|---|---|---|
| this (uWT) | 0x00857D10 ported onto the full-PDB CCombatActionBase.h branch and respelt from `...@@QAEPAVCTCWeaponTrail@@PAJ@Z` to `?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z` (Ego_r 0x00838280 + FableWin 0x0282BBE0); every row-local model and the made-up functor `CGetActiveStrikeEventThatContainsFrame` gone; its for_each call emits FableWin 0x0282EE40's spelling (the anonymous-namespace `?A0x` hash is ours, as in 680 table lines); 1 delete (the made-up ForEach line), 1 add (the for_each spelling -> 0x0085A960, a const_iterator instance: all 7 landed callers are const methods) | port |

## Rulings
1. **uWT's row-local `std::_List_val` / `std::_List_const_iterator` accepted.** Both PDBs spell this instance with Dinkumware list types
   (FableWin the full for_each spelling, Ego_r the `_For_each` form and the functor layout); no shared header models them, and they exist
   only so the call carries retail's name. A second row needing them makes a shared header (HEADER_REQUESTS).
2. **Pool Allocs with an `add` binding the PDB `CThing&` ctor spelling onto a `CThing*` stand-in self: held.** That gives one address two
   spellings; the ctor port comes first.
3. **0x0097DA40's self may land ahead of its six made-up binders** (the address stays split until they are ported, as 0x006644F0 did).
4. **HEADER_REQUESTS granted to BEH39:** engine/CAnimFilterOf2Groups.h and the CAnimFilterOfGroup header (inline-ctor opt-ins, add-only; in
   neither lane's set).

## Coordinator checks
No header changed. land_check pre PASS; land 1, 0 held. pk EQ 4 / NEQ 0. Witness OK, no derived lines. Tracker exactly the 1 expected move
(0x00857D10 rtti_identified -> agree_pdb); agree_pdb 33,710.

## Open (`PRIORITY beh39`)
The for_each family leads (0x0085A960 self, 0x0085A9C0 twin, binders 0x00856F80 / 0x00856F00, unlanded const GetPActiveStrikeEvent
0x00856E10); 0x0097DA40 self (template 0x00981410); the SetKiller + OnDie unit (BEH37's held_uSK is current); 0x00859A20 binders (0x008CF610's
self is a non-virtual stand-in: a port); 0x009212C0 / 0x0093D180 full ports; 0x008FD010; the pool (ctor ports first, on the granted
CAnimFilter headers).
