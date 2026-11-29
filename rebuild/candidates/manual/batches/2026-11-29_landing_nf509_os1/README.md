# NF509 landing (2026-11-29): 0x00B751F0's resize copy, its 0x00B7F3B0 thin row, and the CLoadingMemoryFailureHandler destructor unit

The hand-back is in `pending/2026-11-29_nf509_handback/`, and rulings R509-1..3 are in BRIEF_NF_BATCH.md. The batch dir
`2026-11-29_landing_nf509_d8s/` points here.

## Landed (land_scripted, 4 rows in 2 Option S units, 0 held)
- **OS1 (NF509's O1 + F2B merged into one run, unit 0x00B751F0):**
  - **Owner 0x00B751F0** defines the existing opt-in `FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE`, as its sibling 0x00B761D0 does.
    Its `vector<CPreTransposedBoneMatrix>::resize` copy goes 94 B NEQ -> 102 B EQ at 0x00B7EDF0. The self is unchanged.
  - **Thin row 0x00B7F3B0** (`kind` S): `?SetupIceForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ`.
- **D8S (unit 0x009D5EE0, R507-2 / R508-3 / R508-4 / R509-3):**
  - The owner `??1CLoadingMemoryFailureHandler@@UAE@XZ` goes QAE -> UAE, with the slot-1 completion.
  - The `??_G` row 0x009D8140 is its thin row (`kind` S).
  - NF509's RESULTS said HOLD, pending R509-3. That was flipped to ACCEPT in the coordinator's scratch copy, after the R509-3 conditions
    were checked.
- **descriptive_names (R509-2):** 0x00B7F3B0 and its landed twin 0x00B7EEC0 each get a `one-source:fablewin-pdb` line. Both names are
  in FableWin only (grep of the three name files).

## The coordinator's checks
- **Merging O1 and F2B:** NF509's UNITS.tsv had no `kind` column, so the thin rows would have graded as binders and skipped the symbol
  check. NF506's F2 thin row 0x00B7EEC0 landed that way earlier. Both runs here mark the thin row `S`, and the lander graded it under
  strict leaf (`s_members` 1 in each run).
- **Staleness:** orig/ and head/payload.json equal HEAD. NF509's locks are released and its claim is closed.
- **T3:** no line names any of the four rows.
- **Census:** no row that changed after NF509's census stamp is in D8S's 177-row list. NF509 re-keyed the 12 rows that HP15's headers
  reach.
- **R509-3 conditions (NF509's link evidence, link_D8S_def.txt):**
  - The ctor row 0x009D5EB0's object is in the link set.
  - The unresolved list is no longer than HEAD's: 5 -> 3 `?v00` stand-ins.
  - Slot 1's target `?HandleFailedAllocation@CLoadingMemoryFailureHandler@@UAE_NK@Z` is the landed row 0x009D5F10, in the set.
  - HEAD's 3 named duplicates are unchanged.
- **s_unit_check `--objdir`** on the lander's objects: expected 243 units and 0 failed; measured 243 and 0. Both new units are OK with
  DEF checked (`s_unit_check.log`).
- **pk_all with each row's own leaf** on the 4 lander objects: 0 NEQ.
- **Tracker** against the dump after HP15: exactly the stated moves, and agree_pdb stays 31,900.
  - 0x009D5EE0: agree_unverified -> agree_pdb.
  - 0x00B7F3B0: agree_unverified -> agree_descriptive.
  - 0x00B7EEC0: agree_pdb -> agree_descriptive.
- **Re-witness** of the 4 rows: 4 RELOCATION_MATCH; 0 missing pairs; the positive control reproduces 5 of 5.

## Holds and debt
- **Closed:** 0x00B7F3B0 and 0x009D5EE0.
- **Rerouted:** 0x00C89BE0 to R509-1, the vorbisfile half (NF510 item 3).
- **New:** a line for the lsp.c side (0x00CA3B10, R509-1).
- **0x008B0B60's line** gains O1's STLport out-of-line opt-in route.
- **Debt:** 0x009D5EB0 `vtable_definers_not_switched` (R509-3, NF510 item 2).

## Follow-up: 0x00B7EEC0's strict regrade (coordinator, after landing)
- NF506's F2 thin row 0x00B7EEC0 landed without `kind` S, so it was never graded under strict leaf, and `s_unit_check.log` above had 1
  unchecked unit (owner 0x00B761D0, member 0x00B7EEC0: no object).
- At HEAD, 0x00B761D0 graded normally and 0x00B7EEC0 under `LANDVERIFY_STRICT_LEAF=1`. Both are RELOCATION_MATCH. The self is
  `?SetupForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ`.
- s_unit_check `--objdir`, with those two objects added: 243 checked, 0 failed, 0 unchecked (`s_unit_check_regrade.log`).
- Every S member that landed in a 2026-11-28/29 batch was checked against its run's strict log. 32 were graded strict, and 0x00B7EEC0 was
  the only one that was not.
- The one-set descriptive lines above stay. They follow the owner's 2026-11-25 rule as written, and the per-landing rule is suspended
  pending the owner (`audits/2026-11-29_oneset_agree_pdb/`).
