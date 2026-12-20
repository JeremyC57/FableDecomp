# B_LOOKAT_1: 0x0093E760 becomes CBrainOutput::SetAsLookAtThing(const CThing&, long) on the shared header, and its same-TU caller 0x0093DDE0 respells its local copy to match

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_LOOKAT_1.tsv`, `logs/edits.patch`). Built at 9e84bc4e2c. Gated at 9e84bc4e2c: `KIT_B_LOOKAT_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Six rows (0x00955620, 0x00963A50, 0x0097D6F0, 0x0097E380, 0x0097E890, 0x0097EC00) call
`?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z`, the PDB spelling (FableWin.pdb ai_state_group_actions.obj 0x0288F190, Ego_r.pdb
0x0084D2B0, retail symbol map), but row 0x0093E760's self was a local-model stand-in taking a pointer
(`?SetAsLookAtThing@CBrainOutput@@QAEXPBVCThing@@J@Z`), so the calls resolved to 0x00972CC0's pick-any copy of the header inline (group 2,
wrong binding).

**Rows (4).**
- 0x0093E760 (self respell): `?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z`. The body is engine/campfire_types.h's inline
  (FABLE_RETAIL_CBRAINOUTPUT_INLINE with the 0x00972CC0 setup), emitted through an explicit-instantiation address-of helper (scaffolding
  comment): rule-3 form (b), since 0x00972CC0 and 0x0093DDE0 emit pick-any copies. RELOCATION_MATCH; its COMDAT is comdat_cmp IDENTICAL to
  0x00972CC0's.
- 0x0093DDE0 (CAIStateGroup_MeleeCombatNearby2::AttackEnemy, same retail TU; owner, in band, not on B_LIST): its local CBrainOutput model
  defined the old pointer spelling inline and called it out of line, so it would have been an orphan of the removed spelling (gate step
  3d). The local member now takes `const CThing&` (call site passes `*thing`); same bytes, RELOCATION_MATCH. Its local
  intelligent pointer becomes the template `CIntelligentPointer<const CThing>` (vtable `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@`, the
  spelling the table binds at 0x01237F1C, instead of the non-template stand-in `??_7CIntelligentPointer@@6B@`), so its pick-any
  SetAsLookAtThing copy is comdat_cmp IDENTICAL to the home's (the second gate stopped at step 6b on the differing copy). The placeholder `virtual void v00()` slots of its local
  intelligent-pointer model go, so the virtual destructor is slot 0 as in the retail vftable (vtgate2 reads the vftable once it carries
  the bound spelling; slot 0's ??_G is the booked no-home copy at 0x0048A4F0).
- 0x0097DCB0 and 0x0097DF60 (CAIStateGroupBase AIAction PerformActionTargetFace(AndWait); owners, in band, not on B_LIST): their local
  CBrainOutput models define a FABLE_FORCEINLINE SetAsLookAtThing that still emits a pick-any copy under the old spelling (the first gate
  stopped at step 3d on them as orphans). Same respell: `const CThing&`, `*thing` at the call site; RELOCATION_MATCH, map-only renames.

**Headers.** None changed.

**Table.** No change (the PDB spelling was already bound at 0x0093E760; the old self leaves with the respell; 0x0093DDE0 0x0097DCB0 and 0x0097DF60 are map-only renames, HAND.tsv).

**Link items cleared (1 address, group 2 wrong binding).** 0x0093E760.

**Home changes.** 0x0093E760 `CBrainOutput::SetAsLookAtThing`: rule-3 form (b) (the header's inline body + address-of helper); no copy
retired.

**Rows touched that are in band, not on B_LIST.** 0x0093DDE0, 0x0097DCB0, 0x0097DF60 (no pause file lists them; local declaration respells only).

**Moves.** See EXPECTED_MOVES.tsv.

**Left.** 0 lines.

## Landing
- Queue subject: `land: 0x0093E760 becomes CBrainOutput::SetAsLookAtThing(const CThing&, long) on the shared header, so six AI-state callers bind its home instead of a pick-any copy, 4 rows (B kit B_LOOKAT_1)`
- Body: `Link-first group 2 (account B, B2): 0x0093E760's self was a local pointer stand-in, so the six rows that call the FableWin/Ego_r spelling resolved to 0x00972CC0's pick-any copy. The row now emits the PDB spelling from engine/campfire_types.h's inline through an address-of helper; its same-TU caller 0x0093DDE0 and the two PerformActionTargetFace rows respell their local copies to the reference form, so no object emits the old spelling. Built at 9e84bc4e2c.`
