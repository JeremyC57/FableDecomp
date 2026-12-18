# Kit P1_FB310: 0x004FB310 CWorldMap::PeekDefinitionManager as an Option S thin row of 0x00502E90, 1 row, 2 tracker moves

Producer P1 (PLAN6), the row dropped from P4A_CWM1; coordinator rulings of 2026-12-18 (thin row, option 1; inherited debt booked, option a).
Built and gated at e7ff7e1251: `KIT_P1_FB310_GATES_PASS`, 179 s (`logs/gate_P1_FB310.log`). Plan3 kit layout (stub land_check.sh).

- **The row.** 0x004FB310 takes `?PeekDefinitionManager@CWorldMap@@IBEABVCGameDefinitionManager@@XZ` (Ego_r.pdb / FableWin.pdb; was the stand-in
  `?Run@T@@QAEXXZ`). Its source becomes `// Leaf:` plus one `#include` of the landed row 0x00502E90 (PopulateRegionWithVillagers), whose TU
  emits the accessor's out-of-line pick-any copy (engine/CWorldMap.h, FABLE_RETAIL_CWORLDMAP_PEEKDEFINITIONMANAGER_INLINE). 0x00502E90 is untouched.
- **Proof.** Gate 7d: the emitter's copy equals the row's HEAD leaf (LEAFEQ PASS, 8 bytes, 1 relocation) under the callee pair
  `?Run_00415fbc@Sub@@QAEXXZ` -> `?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ`. Step 4: RELOCATION_MATCH + PASS.
  Step 6b: no strong / pick-any clash (the reason the row left P4A_CWM1).
- **Inherited pick-any debt (PK_DEBT.tsv, 2 lines; T3_ADD.tsv, 2 lines).** As a thin row, 0x004FB310 carries every copy of the parent TU. Two of the
  parent's copies already differ from retail at HEAD: `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (retail 0x00485033) and
  `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (retail 0x0048550C). Both are 0x00502E90's existing debt; the thin row's copies are
  object-identical to the parent's (gate step 5: "PK_DEBT copies object-identical to the landed emitter's: 2", NEQ 0). The T3 lines name the
  parent's copies as the thing to fix, so one fix in 0x00502E90 clears both rows. **The ruling named the Release copy only; the destructor copy
  is the same kind of line and was found by the first gate run (`logs/gate_g1_stopped.log`, "pk NEQ 1").**
- **Tables.** self_symbols: 0x004FB310 respelt. reloc_bindings: delete `?Run_00415fbc@Sub@@QAEXXZ` at 00415fbc (the PDB spelling is already bound there).
- **Headers.** No shared header changes.

**Addresses taken.** 004fb310 (lane A / P1). 00415fbc moves as a side effect: it is lane C's (P2's) record, carried by P1 with the coordinator's
leave (P2 is not running); it has no decision line because its name does not change.

**Moves (2).** 004fb310 split_fixable -> agree_pdb; 00415fbc split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: 0x004FB310 CWorldMap::PeekDefinitionManager takes its PDB spelling as an Option S thin row of 0x00502E90, 1 row, 2 tracker moves (PLAN6 kit P1_FB310)`
- Body: `The accessor's out-of-line copy is the pick-any COMDAT the landed row 0x00502E90 emits (leafeq equal to the HEAD leaf under the 0x00415FBC callee pair); the row becomes a Leaf line plus one include, 0x00502E90 is untouched. Two pick-any copies the parent TU already has wrong (CDefPointer<CDefClassBase>::Release 0x00485033 and its destructor 0x0048550C) are booked as PK_DEBT, object-identical to the parent's, with T3 lines that name the parent's copies as the fix. The stand-in binding Run_00415fbc at 0x00415FBC is deleted. Gated at e7ff7e1251: 2 moves to agree_pdb (0x004FB310, 0x00415FBC).`
