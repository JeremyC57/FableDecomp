# WN2C — wfn2 POOL_3 (15 rows) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed, probe logs in evidence/probes/): ported 8 / held 3 / header_lane 4 / not_naming 0.

- ported (batches/W3, 8 units, each its own unit, kind `-`): 0x008270C0, 0x0082EA50, 0x008326A0, 0x0084DB30, 0x0085ECF0, 0x00870750,
  0x00873030, 0x0087ED70
- header_lane: 0x0083AF30 (F-W2C-1), 0x0083C230 (F-W2C-2; co-binder 0x0083D940 spells the same old name), 0x00850410 (F-W2C-5, overlay
  proven: ov/cpo + drafts/p50410ov.cpp), 0x00856DD0 (F-W2C-4)
- held: 0x00853830 (rebind DIFFER, F-W2C-3), 0x0086E5C0 (element-type port, by rule; F-W2C-6), 0x0087B910 (name_gate trade, RN-W2C-1)

## Run dir batches/W3 (land_scripted)
No header change (no includers to regrade). orig/ = repo files (cmp-checked again at the end) and head/payload.json = recheck.py read of
the repo at the runpair (source and test equal per row). No edited tests (the HEAD tests are standalone). Taken after the wfh3 landing.
Two rows were pulled after per-row gates (0x0087B910, then 0x00850410); per-row gates below come from the last runpair (10 -> 9 rows,
per-object), batch-level gates were rerun on the final 8 rows.

Gates (evidence under batches/W3/evidence/):
- vland --recheck-landed HEAD v new (runpair481): RELOCATION_MATCH both sides, all 8 (runpair_h/n.txt).
- strict r449d HEAD v new (strict_h/n.txt): 008270c0 and 0082ea50 HEADER_POLICY -> RELOCATION_MATCH; 0085ecf0 RELOCATION_MATCH both;
  the other five HEADER_POLICY both (their row-local models, unchanged). Never worse.
- objcmp (SUMMARY.txt): leaf RAW_EQUAL + RELOC_OFFSETS_EQUAL for all 8, DRECTVE_EQUAL, vt/dtor definer sets equal (VTDEF_EQUAL). Every
  `// Leaf:` line is a full mangled symbol the new object defines (`defined=` column).
- pk_all --leaf on every new object (pk/): 0 NEQ on all 8 (HEAD 0 too): the strict-debt rows meet R502-2. No row gains a pick-any copy
  (every defined-symbol diff in syms/ is empty).
- name_gate like for like (name_gate/): every row only loses lines, each its split_fixable line (008270c0 3 -> 1, 0082ea50 4 -> PASS,
  008326a0 13 -> 12, 0084db30 6 -> 5, 0085ecf0 4 -> 2, 00870750 9 -> 5, 00873030 11 -> 10, 0087ed70 10 -> 9); none gained.
- laymove r3 (layout/laymove.tsv, 15 lines, all numeric): SAME_OFFSET everywhere except the two CScriptedMapBrush stub sizeof DIFF lines
  (008270c0 4 -> 84, 0082ea50 44 -> 84): HEAD's method-only / pad models against the full header class, sizeof 0x54 asserted in
  engine/CScriptedMapBrush.h. Retail size from ghidra_out/struct_layouts_egor.tsv: CScriptedMapBrush 100 bytes = vptr/base 0..8, Cells
  +8, ThingsToDelete +24, ThingsToMove +40, ThingsToAdd +56 (four 16-byte debug containers), GameArea +72, BrushName +88,
  CreationTimeSeconds +92, CreationPattern +96; with retail 12-byte STLport containers 100 - 4 x 4 = 84 = 0x54, ThingsToMove at
  8 + 12 + 12 = 32 (retail `lea esi,[ecx+20h]` in 0x0082EA50). No sizeof use; the only member read (ThingsToMove) SAME_OFFSET 32 (RN571-4 form).
- definer link with planted control (link_W3.txt; expected stated first in link_W3_expected.txt): sets = the 8 rows + their 8 target
  definers + one copy of 00873030. HEAD 1 dup, new 1 dup (the plant's ?Update@CZTargetNew@NCameraModes@@UAEXXZ), nothing else. HEAD leaves
  the eight old spellings unresolved; the new set resolves every new spelling (residual unresolved: 0x0082FB90's own tree callees and the
  NGlobalConsole global, the same on both sides). No row gains a symbol that is another landed row's Leaf.
- callee pairs differential (callee/*_diff.txt: exactly the rebound target per row) and absolute (rederive.txt: every new pair is the
  target's PDB self, tabled under another witness or untabled).
- table (TABLE_CHANGES.tsv, apply_table_dry.txt): replace 5, delete 3 (NF517: the PDB pair is already tabled under 0x00820F80,
  0x0084DC10, 0x00870530), misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES: header only ({} misses 0).
- old-spelling census (census.txt, broad source patterns): no other landed source spells any of the eight old callee declarations, so
  every deleted / replaced line has no other emitter.
- tracker dry run (tracker/trkdiff_W3.tsv; trk_sandbox25 against a same-tree base, REPO_STABLE stamps equal): exactly 8 SPLIT_CLOSED
  (0x00686F60, 0x006D5D30, 0x00746EC0, 0x0082E780, 0x0082FB90, 0x0084D2F0, 0x0085D0A0, 0x00872AF0 split_fixable -> agree_pdb;
  agree_pdb 32,770 -> 32,778), 0 new splits, no other change. These are EXPECTED_MOVES.tsv.
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt over the rows and every HEAD / new relocation target): close nf303 0x00686F60 (759), nf310
  0x00746EC0 (1094), nf374 0x0082FB90 (2955); pull_and_restore nf290 (266), nf302 0x004C12D0 (524), nf303 0x00A01B50 (585), nf303
  0x004C73D0 (797), nf340 0x0040F020 (2764).

## Things the coordinator should know
- 0x00870750 has no self_symbols.tsv line at HEAD: its SELF_SYMBOLS.tsv line is an add (current_line `-`).
- 0x0085ECF0 keeps HEAD's stand-in member self and casts to NThingMap::CThingMap (DEBT.tsv standin_cast); 008326a0 / 0084db30 pointer ->
  reference respells are DEBT (no_header_retype, R489-3 / NF544-1).
- 0x00850410: the header form makes the object define ~CPhysicsCollisionPointsObject, the Leaf of the landed 0x00850330 (1 new
  duplicate); the row-local namespace form fails strict (RELOCATION_MATCH -> HEADER_POLICY). A declaration-only destructor in the header
  (ov/cpo) makes the port clean: header_lane.
- Names: every new callee spelling is in Ego_r + FableWin (evidence/pdb_sets.txt); no descriptive names; relabel.tsv is empty.
- Pulled rows' evidence: evidence/0087b910_w3/, evidence/00850410_w3/.
- Lock owner WN2C; every lock released at the end (LOCKS.txt).
