# C09 hand-back (wfr3 naming porter, lock owner W3C09)

## Result
28 units: ported 8 (u7, u14-u20), header_lane 4 (u3, u6, u8, u22), held 16, not_naming 0. Verdicts with one reason each: VERDICTS.tsv.
One land_scripted run dir: batches/C09 (8 binder rows): 00f33b90 00f349f0 00f351f0 00f27ea0 00f28610 00f25c60 00f25f60 00a373b0.

## Route per row
- u18/u19/u20 (00f33b90, 00f349f0, 00f351f0) and u16/u17 (00f27ea0, 00f28610): onto the shared engine/CPersistContext.h named
  TransferVectorOfSubComponents body (the landed 0x00F334E0 form) with the STLport one-argument resize declared only. u16/u17 were on the
  descriptive CWaveRecord3C / CWaveRecord38 element models; the element classes are CArenaWaveDef / CHeroSoulsWaveDef (wrapper vftable
  0x012FB598 / 0x012FB5AC slot 1 Resize is agree_pdb with the private EAE spelling on those element types; ??_7CArenaWaveDef slots 1-24
  equal retail 0x012FB2F0). relabel.tsv moves their catalog labels to CPersistContext / TransferVectorOfSubComponents<...>.
- u14 (00f25c60 copy ctor) / u15 (00f25f60 operator=): row-local CDefClassBase / CArenaCreatureDefVector / CArenaWaveDef -> engine/CArenaWaveDef.h.
- u7 (00a373b0 CClassFactory ctor): row-local CBaseClassNonCopyable / CVector / CList / CClassTypeInfo -> engine/CClassFactory.h.

## Gates (8 rows, full gates)
- vland HEAD 8/8 RELOCATION_MATCH PASS, new 8/8 RELOCATION_MATCH PASS; every leaf RAW_EQUAL, relocation offsets equal, .drectve equal.
- strict r449d: HEAD 8 HEADER_POLICY -> new 8 PASS (00f27ea0 / 00f28610 WARN STANDIN_LEAF from the catalog label until relabel.tsv applies).
- name_gate: HEAD FAIL -> new PASS, except 00f27ea0 / 00f28610 FAIL(1) (the wrapper vftable datum carries the new PDB spelling that the
  tracker learns at landing; HEAD FAIL(10)): no worse.
- pk_all --leaf: neq_new 0 on 7 rows; 00a373b0 ??_GCClassFactory NEQ, leafref n reach n, at HEAD too (DEBT C09-D3). u14 gains EQ copies only.
- layout laymove r3: 78/78 SAME_OFFSET (evidence/layout).
- old-spelling census: evidence/oldspelling_census.tsv; 19 HEAD census objects compiled. The deleted line (??0CArenaCreatureDefVector,
  0x00F25D20, NF517 duplicate of the PDB pair under witness 0x00F281E0) and the replaced ??4 line: 00f25f50 / 00f25ca0 still reference
  the old tokens, but only outside their leaves (no leaf binds a pair): DEBT C09-D2, FOLLOWUPS C09-F7. Whether that still counts as
  "emitted" under NF514 / R522-6 is RULINGS_NEEDED C09-R2 (both outcomes and move counts stated there; the 8 rows do not depend on it).
- definer link: C09 HEAD 0 / new 0 duplicates; planted control C09plant stated 1 before the run, got 1 (??4CArenaWaveDef); C09own 1/1
  pre-existing (DEBT C09-D4, addendum in evidence/link_C09_expected.txt written after the run).
- table: TABLE_CHANGES.tsv 9 replace + 1 delete; apply_table --dry {'replace': 9, 'delete': 1}, misses 0, multi-target 21 -> 21.
  HAND_TABLE_CHANGES.tsv header only.
- tracker dry run (catalog lines first, EXPECTED_MOVES written before the run): exactly the 15 expected moves (13 split_fixable ->
  agree_pdb, 012fb598 / 012fb5ac agree_std -> agree_pdb), 0 new splits; agree_pdb 32920 -> 32935; REPO_STABLE stamps equal.
- purity: 16 genuine (rows + HEAD). Hash-keyed lists: no hits for the 8 rows.
- tests: none edited (DEBT C09-D1).

## T3
T3_PULL.tsv: 8 lines close (the entries these rows retire), 9 pull_and_restore. 0x00A373B0 appears in column 2 of line 27 (nf285):
pull_and_restore, the entry is about the CNavigatorBase stand-in spelling of that address from 0x00A15670, which this batch does not touch.

## Held / header lane
- u23 (0x006D50C0) probe passes vland but gains a NEQ pick-any copy: RULINGS_NEEDED C09-R1. Draft kept at drafts/006d50c0.cpp.
- header_lane u3 / u6 / u8 / u22: FOLLOWUPS C09-F1..F4.

## Process notes
- A stray `python3 $C` with C unset waited on stdin in the background; it was stopped with TaskStop (work/ops_log.txt). No output used.
- witness501s needs RV_A (set to work/rva). nf.py xr for 00f27ea0 / 00f28610 was re-derived from the tracker self leaf (the orig
  Leaf line named the old Transfer stand-in).
- No git, no rm; compile dirs cleaned with naming_batch/clean.py.
- At hand-back (03:07Z) a landing was in progress (`wfm4-EAX`, started 03:06:31Z; reloc_bindings.tsv rewritten 03:06:43Z). It began
  after every gate here. Read-only checks afterwards: the 8 orig/ copies still equal the repo rows; every TABLE_CHANGES old line
  (symbol, target, witness) is still in reloc_bindings.tsv (the delete's PDB pair still under 0x00F281E0). The headers these rows use
  (CPersistContext.h, CArenaWaveDef.h, CHeroSoulsWaveDef.h, CClassFactory.h, fable_containers.h) were unchanged then. The lock releases ran
  while that landing was in progress. They only release W3C09's own locks. Re-checked at 03:10Z after the landing finished
  (LANDING_IN_PROGRESS gone): orig/ still equals the repo for all 8 rows. Every TABLE_CHANGES old line is still present. No header these
  rows include is newer than 02:40Z. 0x00F25CA0 / 0x00F25F50 are unchanged. The apply_table / tracker dry runs and the definer link were
  NOT re-run on the post-EAX base.
- land_check stages run by import (no git): screen OK (no oracle.tsv, binaries, files over 400 KB or hex dumps in the run dir); results
  OK (one header, 8 lines); holds: every row unlocked, and only 0x00A373B0 is named by T3 (nf285 line 27). The lander holds it unless
  that line is pulled (T3_PULL: pull_and_restore). evidence/land_check_screen.txt.
