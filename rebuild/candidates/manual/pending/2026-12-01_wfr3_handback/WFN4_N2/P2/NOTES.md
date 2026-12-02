# WN4B: wfn4 POOL_2 (6 items, 40 addresses), 2026-12-02

**Read first (lander):**
- One run dir, `batches/N2` (14 rows, RESULTS.tsv verdict ACCEPT x 14), units in UNITS.tsv: 00662160; 00666d10 + 007331a0;
  0042dab0 (S); 0044c0c0 + 0044f620 (S); 00c4cf40 + 00c4cf80 (S) + 00c3c5c0 + 00c3f3d0; 00c3d9a0; 01224b60 + 00c1ec60 + 0122ae00.
- No header change. No edited test (`batches/N2/tests/` is empty: every HEAD test compiles and passes against the new rows).
- Option S: 0x0044F620 includes the 0x0044C0C0 owner and 0x00C4CF80 includes the 0x00C4CF40 owner by path. Land the owners from
  `rows/` at their CURRENT paths; the catalog relabel of 0x00C4CF40 (CATALOG.tsv) must NOT rename its source file
  (`00/c4/CVtable012B8778_CVtable012B8778_00c4cf40.cpp`), or the thin row's include breaks. 0x0042DAB0 is a thin row of the landed
  owner 0x0042D9E0, which this batch does not edit (RN-WN4B-4); after landing, regrade the includers by hand (GOTCHAS nf548 line).
- Table: TABLE_CHANGES.tsv (replace 4, delete 3, add 2) and HAND_TABLE_CHANGES.tsv (rewitness 1, add 2), both `--dry` misses 0,
  multi-target 21 -> 21 (evidence/apply_table_dry.txt, re-run at hand-back against the repo table). Slot adds are in the object spelling
  ??_E (witness501s folds ??_E to ??_G).
- DESCRIPTIVE.tsv has 5 lines; two are NOT run rows (012b8778 the vftable, 0143bb3c the datum): apply_records.py only adds lines for
  rows.txt addresses, so add those two by hand with the table replace.
- relabel.tsv (4) and batches/N2/CATALOG.tsv (same 4, D1 form).
- T3_PULL.tsv: 17 lines, all pull_and_restore (none answered by this batch; notes per line).
- Includers (GOTCHAS nf548): the only landed file that includes a run row's source is the EH funclet thin row 0x012151E0
  (01/21/global_Unwind012151e0_012151e0.cpp includes 0x00C3F3D0). Graded HEAD v new with the new 0x00C3F3D0 in the overlay:
  RELOCATION_MATCH PASS both, the new object binds ??1CCodaObject@@UAE@XZ (HEAD ??1CVtable_012B8778), pk 0 NEQ both
  (evidence/includers/). Regrade it after landing (recheck.py --with-includers). No file includes any other run row.
- Owner Leaf lines (GOTCHAS nf424 r2): 0x0042D9E0 has the Leaf line ??0CDefClassBase@@AAE@XZ (= its self_symbols line); the run owners
  0x0044C0C0 / 0x00C4CF40 carry full Leaf lines. 0x0042DAB0 on the unchanged landed owner follows NF549 / NF518 (thin rows on unchanged
  owners).
- Hash-keyed lists (naming_status.row_sha1: datum_witnesses / einit_anchors / einit_thunks): no line for any run row or for 0x012151E0, so
  no replacement line is needed. DATUM_WITNESSES.tsv is header-only on purpose (DATUMS.md).
- EXPECTED_MOVES 0143bb3c (standin -> agree_descriptive) depends on the hand-applied 0143bb3c DESCRIPTIVE line.
- RN-WN4B-6: the two non-PDB slot adds (??_ECCodaObject, ??_ECCodaListener) are kept with DESCRIPTIVE registrations; the fallback
  (drop both lines) was dry-run and moves nothing (tracker/trkdiff_N2_fallback_no_nonpdb_adds.txt).

## Verdicts (VERDICTS.tsv; every pool address probed)
ported 9 pool addresses (0x00C1EC60 0x00C3D9A0 0x00C4CF40 0x00C3C5C0 0x00666D10 0x007331A0 0x00662160 0x0042DAB0 0x0044F620) + 5 co-rows
added to close their units (0x0044C0C0 owner of 0x0044F620; 0x00C4CF80 thin row of 0x00C4CF40; 0x00C3F3D0 the last other emitter of
??1CVtable_012B8778; 0x01224B60 / 0x0122AE00 the other two emitters of the datum placeholder); held 6 (0x00C16580 RN-WN4B-1, 0x00C3CF40
F-WN4B-2, 0x006E9700 / 0x006EBA60 / 0x008B8BC0 F-WN4B-3, 0x00F2D300 F-WN4B-4); header_lane 25 (0x00C22A00 F-WN4B-6, 0x00C3CE50 /
0x00C3DCD0 F-WN4B-1, 22 F-WN3A-5 Def ??_G rows F-WN4B-4).

## Gates (batches/N2/evidence; final run over the final 14 rows)
- vland --recheck-landed HEAD v new (vland/): PASS x 14 both sides; new 00662160 MATCH, the rest RELOCATION_MATCH; 00c1ec60 HEAD MATCH
  (baked immediate) -> new RELOCATION_MATCH (the baked 0x0143BB3C now a DIR32 to ?g_EmptyCString). Tests PASS x 14 both sides.
- r449d strict: HEAD HEADER_POLICY x 7 (00662160 00666d10 007331a0 0042dab0 0044c0c0 0044f620 00c3d9a0) -> new PASS x 14.
- Leaf compare (SUMMARY.txt / objcmp / maskcmp): RAW_EQUAL every row except 00c1ec60 (MASKED_EQUAL: the one new DIR32) and 01224b60
  (static `_$E1`: objcmp_static RAW_EQUAL 27/27; maskcmp tool limit, D-WN4B-7). `.drectve` equal x 14.
- pk_all --leaf --addrs (pk/, pk_addrs/addrs.tsv): 0 NEQ on every HEAD and new object; every gained pick-any copy EQ at its address
  (??_GCSubDefClassBase 36/36 at 0x0044F620, ??_GCCodaObject 30/30 at 0x00C4CF80, ??_GCDefClassBase 36/36 at 0x0042DAB0, ...).
- name_gate (name_gate/SUMMARY.txt): PASS x 6 that FAIL at HEAD; fewer FAILs on 00c4cf40 5->3, 00c4cf80 5->2, 00c3d9a0 7->1; equal on
  00c3c5c0 00c3f3d0 00c1ec60 0122ae00; 01224b60 tool limit (D-WN4B-6). Never worse.
- laymove r3 (layout/laymove.tsv, `--new-inc ovS/inc`): every member line SAME_OFFSET; sizeof DIFF only on HEAD stubs (D-WN4B-1/-2), retail
  sizes proven in layout/SIZES.tsv (RN571-4; CThingCreatureBase is the full header class asserted 0x160, not a reduced view: RN570-4 n/a).
- callee / reloc_identity (callee/): every HEAD->new pair change is a TABLE / HAND line; rederive.txt lists each table line the run
  witnesses (GONE / NEW / REPRODUCES).
- Slots (witness501s slots_obj + derive against the table with the changes, work/tabroot): run objects 177 exact, 1 missing =
  ??_ECParentDefClassBase -> 0x004303F0 (withheld, R527-1, D-WN4B-3); 2 self_target (??_ECDefClassBase / ??_ECSubDefClassBase: in HAND /
  TABLE with a landed / co-row witness). GameCODA tables have no RTTI: 0x012B8778 (one slot, 0x00C4CF80) and 0x012B5A80 (slot 0 =
  0x00C3D9A0) read from retail (census/slot_00c3d7b0.txt). Census objects (17 landed rows, all re-graded RELOCATION_MATCH PASS): 8 missing
  slot pairs, all on rows outside the run and not caused by N2 (F-WN4B-10); 0x00C3D7B0's object emits ??_7CCodaListener slot 0
  ??_ECCodaListener (backs the HAND add); 0x00C3DFD0's object carries ??_ECCodaListener EQ 84/84 at 0x00C3D9A0.
- Census of old spellings (R504-5 / R522-6): ?GetPCombatTypeDef@CThingCreatureBase_Methods, ?GetSub@@YIPAVCThingCreatureBase@@PAVCTCCombat,
  ??_7CVtable_012B5868, ??_7CVtable_012B8778, ??1CVtable_012B8778, ??1CMorphAction_00c3dcd0 (in the 0x00C3D9A0 sense), g_CString_0143bb3c:
  spelled only by run rows (CVtable_012B8778 also in comments of 0x00C4CF20 / 0x00C40410). ?g_vtable@@3PAPAXA: 22 other landed rows ->
  rewitness, never delete (R522-6). ??1CMorphAction_00c3dcd0 remains as an UND of 0x00C3CE50's own pick-any ??_G (census/census_morph.txt); NF514: pk --leaf of 0x00C3CE50 /
  0x00C3DCD0 against the changed table reads 0 NEQ (census/pk_nf514_morphaction_tabroot.txt).
- Definer link (RHP8-6, link_N2_expected.txt written before the run; one object per TU per GOTCHAS Option S): HEAD 1 / new 1 (the same
  pre-existing ??0CMorphAction_00c3dcd0 pair 00c3dcd0 v 00c3ce50): 0 new duplicates. Planted control (second copy of each side's
  00662160 object): HEAD 2 / new 2, each reporting its planted self: not vacuous. The new set resolves 9 externals HEAD leaves unresolved
  and adds none.
  Definer completeness (evidence/link_definers.tsv: every external the new objects define v self_symbols and every landed Leaf line): 4
  more landed definers (0042d910 0042d9a0 00430300, and 00405730 as a sample of the ~60 rows whose self is the stand-in ?Get@T@@QAEHXZ)
  joined both sets: run N2b HEAD 2 / new 2 (+ the pre-existing ?Get@T pair 00405730 v 00c1ec60), N2bplant 3 / 3: 0 new duplicates.
- Tracker dry run (tracker/; base2 and n2 on the same tree stamp, REPO_STABLE both): 8 moves (EXPECTED_MOVES.tsv), 0 new splits, totals
  equal (64221). Predicted before the run (tracker/expected_written_before_run.txt); one difference: 00c3d9a0 reads agree_std, not
  agree_descriptive (RN-WN4B-5). Run 1 recorded two sandbox-only records because the spec fed unfiltered xr pairs; re-run filtered.

## Things to know
- setup489 (orig/ copy) ran once while LANDING_IN_PROGRESS existed (a marker-check slip). orig/ was compared to the repo afterwards and
  again at hand-back: all 14 sources and 14 tests byte-equal.
- Two landings (wfm4 SCRIPTS, then wfm4-COVER) interrupted the chain; they touched only unrelated rows (0x00EBE620 0x00E70460 0x0097B3F0
  0x0097A1B0) and the oracles. rsroot was resynced and every gate re-run after the second landing.
- 0x00C3D9A0: the tracker's HEAD record says ??_GCMorphAction_00c3dcd0 but the HEAD object's leaf is ??_ECMorphAction_00c3dcd0 (a vector
  deleting destructor): RESULTS old = the object leaf. work/HEADLEAF.tsv records the same.
- 0x007331A0: the PDB bool return compiles to the retail bytes only as `? true : false` (`!= false` and the plain read DIFFER).
- 0x00C4CF40: `#pragma auto_inline(off)` keeps ~CCodaObject out of line in the TU so the pick-any ??_GCCodaObject is EQ at 0x00C4CF80
  (RN-WN4B-2).
- The datum name g_EmptyString collides with the landed ?g_EmptyString@@3QBDB (0x0129AAF4), hence ?g_EmptyCString (RN-WN4B-3).
- vland warns RELOC_CONFLICT on 0x01224B60 (`_$E2` -> 0x0122AE00 here, 0x01228930 in landed 0x01219F00): static compiler names, identical on HEAD and new (pre-existing).
- 0x00C3F3D0 has an SDK name in NAME_FIXES_QUEUE (??1CSalBaseVoice, nf175) that this batch did not take (F-WN4B-8).
