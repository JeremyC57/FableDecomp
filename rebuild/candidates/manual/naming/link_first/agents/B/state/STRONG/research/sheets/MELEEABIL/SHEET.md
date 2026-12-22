# MELEEABIL

## Names
- Element: CDefPointer<const CMeleeCombatAbilityDef>. STLport templates: 00737190 std::__uninitialized_copy, 00738c20 std::__destroy_aux, 00739bc0 vector::_M_insert_overflow (landed 00736640 binds this spelling).
- 008e7040 CMeleeCombatAbilityDef::IsAbilityValid(const CThing&) const, ?IsAbilityValid@CMeleeCombatAbilityDef@@QBE_NABVCThing@@@Z: Ego_r 0090EB90 and FableWin 02ADDD00 both have exactly this; HEAD's QAE / CThingCreatureBase* form is in neither.
- 008e6fb0 std::__find<EWeaponClass*, EWeaponClass>: element is the class's ValidWeaponClasses vector.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00737190 (recipe that graded: /opt/fable_lane/p9_b5/handoff_MELEEABIL/src/00737190.cpp): use the recipe.
- 00738c20 (recipe that graded: /opt/fable_lane/p9_b5/handoff_MELEEABIL/src/00738c20.cpp): use the recipe. Shared with sheet CTCCOMBAT_2: whichever kit lands first edits it, the other drops it (agreed with SR14). [also in sheet CTCCOMBAT_2]
- 00739bc0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_MELEEABIL/src/00739bc0.cpp): use the recipe. [also in sheet CTCCOMBAT_2]
- 00736590 (recipe that graded: /opt/fable_lane/p9_b5/handoff_MELEEABIL/src/00736590.cpp): use the recipe: it calls IsAbilityValid(const CThing&) by its PDB name. [also in sheet CTCCOMBAT_2]
- 008e6fb0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_WEAPONFIND/src/008e6fb0.cpp): use the recipe.
- 008e7040 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MELEEABIL/src/008e7040.cpp): use the draft: the hand-off recipe with the PDB signature (const CThing& thing, const) and one line that turns the reference into the creature pointer the body uses. [HELD: inflight B7]

## Headers
- No header edit: FABLE_RETAIL_CMELEECOMBATABILITYDEF_ISABILITYVALID is landed.

## Settled: do not decide again
- Hand-off groups MELEEABIL and WEAPONFIND are one kit: 00736590 calls 008e7040 by its PDB name, so the callee must take the name in the same kit.
- The blocking copy is 00736640's. Adding PASS27, UNINIT_COPY_FALSE_FASTCALL_PASS26, DESTROY_AUX_NOINLINE_FASTCALL and VECTOR_OVERFLOW_OUTOFLINE (as in 00736590, which matches with 0 differing copies) should make it equal: it is the same instantiation from the same headers. This also settles CTCCOMBAT_2's check of 00738c20.
- Main: 008e7040 is on B7's list (B7.txt) and on mine; one of us must own it. 00736640 needs a claim.

## Read or inferred
- Read: all sources, trial results, both PDB name lists, engine/CMeleeCombatAbilityDef.h.
- Graded: 00737190 00738c20 008e6fb0 MATCH; 00739bc0 00736590 008e7040 (old signature) RELOCATION_MATCH. Inferred: that the signature change keeps the code of 008e7040 (same argument in the same place) and that 00736640's own function still matches.

STATUS: READY TO TRY (compile 00736640 and 008e7040 from src/)
