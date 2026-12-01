# WN1C / POOL_3 (wfn1), 2026-12-01

Verdicts (VERDICTS.tsv, 15 rows): ported 11, held 2, header_lane 2, not_naming 0.
- ported: 0x00614700 0x00655C86 0x00675BE0 0x00687C80 0x00687DB0 0x0068E4D0 0x0068F9D0 0x00692920 0x006A4B80 0x006BAA40 0x006E0DB0
- held: 0x00675790 (co-binders 0x0086E950/920/770 keep binding 0x006755E0's stand-in), 0x00698D10 (two /Zs probes: the row-local
  camera-def models collide with the retail CDefPointer chain; errors verbatim in VERDICTS.tsv)
- header_lane: 0x006B84E0 (C2039, interpolator header lacks the 3-arg RadialBlurFadeTo), 0x006CD9C0 (single C2248, CThing::PeekWorldMap protected)

## Batch batches/W3 (land_scripted run dir, 12 rows)
rows.txt = the 11 ported pool rows + 0x006E1620 (not a pool row: the census found its landed object also binding the old QAE
UpdateEmitterCameraAttachment spelling at 0x006E0230; it is in unit 006e0db0 with 0x006E0DB0, access-only respell, vftable slots
HEAD = new in evidence/slots_006e1620_*). Units: one per row except 006e1620 -> 006e0db0. No Option S rows.

Gates (all under timeout 900, one heavy job at a time):
- vland --recheck-landed: 12/12 RELOCATION_MATCH PASS, HEAD and new.
- objcmp: every LEAF RAW_EQUAL, RELOC_OFFSETS_EQUAL, DRECTVE_EQUAL (evidence/SUMMARY.txt). Every // Leaf: is defined by its new object.
- pk_all --leaf: only 0x00675BE0 (57 gained COMDATs, RN-W3-2) and 0x00655C86 (allocate, NOADDR n/n) gain copies; VTDEF unchanged.
- callee diff / abs: only the intended rebinds (evidence/callee, callee_abs.txt).
- name_gate: equal or better on every row (table in VERDICTS.tsv).
- strict r449d: identical status HEAD v new (HEADER_POLICY rows stay HEADER_POLICY; none worse). The STANDIN_LEAF warning on 0x00655C86
  is answered by the CATALOG relabel.
- laymove r3: SAME_OFFSET everywhere; sizeof DIFF only on placeholder owner stubs of 0x00675BE0 / 0x006BAA40 (RN-W3-1) and the
  CInputEvent 1 -> 52 of 0x00687DB0 (Ego_r 52 exact).
- definer link (nf.py link, planted control 0x0068E4D0 twice -> exactly the expected duplicate): no other duplicate.
- table re-derive + apply_table --dry: replace 4, delete 7 (NF517 delete-not-replace where the new pair is already tabled), misses 0,
  multi-target 21 -> 21. HAND_TABLE_CHANGES.tsv is header only.
- tracker dry run vs a same-tree base: base agree_pdb 32,730 (HEAD had moved from the brief's 32,723 by coordinator landings), W3 32,742;
  12 SPLIT_CLOSED split_fixable -> agree_pdb (EXPECTED_MOVES.tsv), 0 NEW_SPLIT, REPO_STABLE both; 0x00655C86 CHANGED (self stand-in ->
  std spelling, stays split_unknown because 0x0065600A still binds a stand-in at it).
- Every pool target closes except the held / header-lane rows' targets (they are not in the batch).

Naming: every new spelling is in Ego_r and FableWin (one exception: 0x00655C86's self is the STLport std spelling, the NF94 / HP21-4
library form, no descriptive line). DESCRIPTIVE.tsv is header only. relabel.tsv / CATALOG.tsv: 0x00655C86, 0x00687C80.

T3_PULL.tsv: 5 close (W3 answers them), 12 pull_and_restore (relocation targets whose binding W3 does not change). Column 2 verbatim.

Includers (NF549): no shared header is changed by this hand-back (rows only), so no includer census applies.
orig/: re-checked at the end; every src and test copy is byte-identical to the repo.
Locks: released at the end (LOCKS.txt).
Header-lane probes: drafts_hl/ (006b84e0, 006cd9c0, 00698d10), errors in work/pre_zs.log and evidence/hl/.

## Conditional rows (rulings)
0x00675BE0 (RN-W3-1, RN-W3-2) and 0x006BAA40 (RN-W3-1) default to drop. Each is its own unit; a drop removes:
- the moves 0086c4d0 / 006ba420 from EXPECTED_MOVES (12 -> 10, or 11 with one drop);
- their TABLE_CHANGES delete lines (??0CRandomAppearanceMorphMember@@QAE@XZ / ??0CMember_006ba420Member@@QAE@XZ);
- the T3_PULL line 740 (nf303 0x0086C4D0) close for 0x00675BE0 (it reverts to pull_and_restore / untouched).
rows.txt has 12 rows against 11 ported pool rows: 0x006E1620 is the non-pool co-binder of 0x006E0230 (unit 006e0db0).

## End-of-run checks (after the advisor review)
- Staleness: 8 engine / stlport headers changed after the W3 grade (coordinator landings); an over-approximate include closure
  (every #include, ifdefs ignored) of every W3 row and test reaches none of them, so no regrade.
- reloc_bindings.tsv changed after the first apply_table dry run: rerun against the live table, same result (replace 4, delete 7,
  misses 0, multi-target 21 -> 21), appended to evidence/apply_table_dry.txt.
- Old-spelling text census for every removed / replaced stand-in (FOLLOWUPS F-W3-5 / F-W3-8): no untabled co-binder outside the unit.
