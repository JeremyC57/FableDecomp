# B_ANONNS_1: two binders declare their anonymous-namespace callees as retail did, so the global spellings no row defined resolve to 0x00925920, 0x00961AB0 and 0x00961B90

Account B link-first kit (B2, group 3: unresolved without alias). Built with `respell_batch.py prep / build --headers --hand` (hand row edits;
`logs/B_ANONNS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 277a8442a4. Gated at baa2e032a8 (the two staged files unchanged in between): `KIT_B_ANONNS_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2, both landed binders; no self changes).**
- 0x00961E80 `CAIStateGroup_IceTrollPoundGroundAttack::IsRunnable` declared its two callees as global functions taking `CThing*`
  (`?GetPredictedTargetPosForThing@@YI?AVC3DVector@@PAVCThing@@0@Z`, `?IsThingInRangeOfPound@@YI_NPAVCThing@@0@Z`). No row defines those
  spellings: the landed rows 0x00961AB0 / 0x00961B90 define the Ego_r.pdb names, file-local and by const reference
  (`?GetPredictedTargetPosForThing@?A0x9e6dcc01@@YI?AVC3DVector@@ABVCThing@@0@Z`, `?IsThingInRangeOfPound@?A0x9e6dcc01@@YI_NABVCThing@@0@Z`),
  which their TU-mates 0x00961B90 / 0x00961C50 already bind. The row now declares both in an anonymous namespace with `const CThing&`
  parameters (the declaration form of the landed 0x00961B90 / 0x00961C50) and passes `*PBrain->PCreature, *enemy`. A reference and a
  pointer pass the same register, so the object is OBJEQ_RENAME equal to HEAD under the two callee pairs.
- 0x00924B40 `CCreatureAction_KrakenRoarInto::FinishAction` declared the roar-loop class it constructs at global scope, so it called
  `??0CCreatureAction_KrakenRoarLoop@@QAE@AAVCThingCreatureBase@@J@Z`, which no row defines. FableWin.pdb names the constructor
  `??0CCreatureAction_KrakenRoarLoop@?A0xe2035276@@QAE@AAVCThingCreatureBase@@J@Z` (anonymous namespace), the landed self of 0x00925920
  that 0x00924B90 already binds. The local model of that one class moves into an anonymous namespace (its bases stay global, so no
  other callee changes). The leaf `?FinishAction@CCreatureAction_KrakenRoarInto@@UAEXXZ` is LEAFEQ under the one constructor pair. The
  row's own self stays as landed (cosmetic, out of scope: the PDB puts KrakenRoarInto in the same anonymous namespace, but the class's
  vftable references the global spelling and is not in this kit).
Anonymous-namespace hashes follow the build path; they are compared normalised (EXTRA_RULES 2026-11-20), and the table lines carry the PDB hash.

**Headers.** None changed.

**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 1, NOADDR 8); step 6b 2 row objects, 0 clashes, 0 HEAD debt; step 7d LEAFEQ PASS on 0x00924B40 (72 bytes, 6 relocations); 7c OBJEQ_RENAME on 0x00961E80; step 7b owner link 0 LNK2005 gained; step 8 moves 3 expected 3.

**Table.** Deletes of the three global spellings (no binder left anywhere in the census). One more delete: the stale line
`?IsThingInRangeOfPound@@YI_NPAUCThing@@0@Z` -> 0x00961B90 (witness 0x00961C50), which no landed row spells (0x00961C50 binds the
anonymous-namespace PDB spelling at HEAD, census); it kept 0x00961B90 split. The anonymous-namespace PDB spellings are already in the
table (respell_batch's add for 0x00925920 was dropped: the table holds it with another path hash).

**Link items cleared (3, group 3 unresolved without alias).** 0x00925920, 0x00961AB0, 0x00961B90: every binder now names the spelling the
landed self defines (hash normalised).

**Home changes.** None. **Out-of-band rows touched.** None (all rows and targets are in 0x00900000-0x00BFFFFF; none in a pause file).

**Moves (3).** 00925920, 00961ab0, 00961b90 split_fixable -> agree_pdb.

**Left.** 0 lines (the three kit lines were proven through HAND.tsv, which carries the PDB hash; LEFT.tsv emptied).

## Landing
- Queue subject: `land: two binders declare their anonymous-namespace callees as retail did, so the global spellings no row defined resolve to 0x00925920, 0x00961AB0 and 0x00961B90, 2 rows, 3 tracker moves (B kit B_ANONNS_1)`
- Body: `Link-first group 3 (account B, B2): 0x00961E80 IceTrollPoundGroundAttack::IsRunnable declares GetPredictedTargetPosForThing / IsThingInRangeOfPound in an anonymous namespace by const reference (Ego_r.pdb), and 0x00924B40 KrakenRoarInto::FinishAction models the roar-loop class in an anonymous namespace (FableWin.pdb), so both bind the landed selves 0x00961AB0 / 0x00961B90 / 0x00925920. Objects equal under the renames. Built at 277a8442a4, gated at baa2e032a8: 3 moves expected (split_fixable -> agree_pdb).`
