# WN2B — wfn2 pool 2 (15 one-binder closure binders), 2026-12-01

Run dir: `batches/W2/` (land_scripted), 7 rows: 0079d2d0 0079e500 007b1eb0 007d4a60 007d7ec0 0080d750 00815c40. That is 6 pool
rows plus the co-binder 0x007D7EC0, which emits the same stand-in. Units: 007d4a60 = {007d4a60, 007d7ec0}; every other row is its own unit.
`batches/W2P/` is ready-built but NOT ready: unit 0079e300 = {0x0079E300, co-binder 0x0079EB30}, measured on top of W2 and held on
RN-W2B-2 (definer link: 1 new duplicate, GetString@CDefString). Both runs were gated together as 9 rows. The unit was then moved out,
so a ruling either way needs no edits. head/payload.json is the final 9-row runpair payload, split 7 / 2.

## Verdicts (VERDICTS.tsv)
- ported 6 (W2): 0x0079D2D0, 0x0079E500, 0x007B1EB0, 0x007D4A60, 0x0080D750, 0x00815C40
- held 3: 0x0079E300 (RN-W2B-2, ready in W2P), 0x007E9410 (RN-W2B-1, R502-2), 0x007D5AD0 (two binders in object terms: CardPairs
  ctor 0x007D7520; F-W2B-4)
- header_lane 6: 0x007A9800 (H-W2B-1), 0x00814D90 (H-W2B-2), 0x007BDAC7 (H-W2B-3), 0x007EEB20 (H-W2B-4), 0x007EB110 (H-W2B-5),
  0x007EDCD0 (H-W2B-6). Overlay probes / zs diagnostics are in evidence/probes/.
- not_naming 0

## No shared-header change
W2 edits no file under rebuild/include and uses no overlay, so there are no includers to re-grade. Header ports use existing
opt-ins and headers: CTCPhysicalShieldSpell.h, CSpecialAbilitiesPhysicalShieldDef.h, CTCTavernGameCoinGolf.h,
CTCTavernGameSpotTheAddition.h, NBBBMaths_CCylinder.h. The ov/ overlays belong to the header_lane probes only.

## HEAD state and probe parity
The per-row gates ran on the final row text as 9 rows (work/job_w2b.log), and they carry over to W2 and W2P. laymove and the
old-spelling census ran before the last two edits. Neither edit changes them: one only adds comment lines, the other only adds a
const qualifier to the local GetCombatRadius in 0x00815C40, which changes no layout. The batch-level gates (tracker, apply_table,
rederive, T3) were re-run on the 7-row W2.
- vland --recheck-landed (9 rows): HEAD 9/9 RELOCATION_MATCH; new 9/9 RELOCATION_MATCH.
- strict r449d: HEAD 0 wins (all HEADER_POLICY). New: 0079e300 / 0079e500 / 0079eb30 / 007d4a60 / 007d7ec0 RELOCATION_MATCH; the
  other 4 stay HEADER_POLICY (not worse).
- objcmp: leaf RAW_EQUAL and reloc offsets equal 9/9. .drectve equal 8/9; 007d4a60 gains the shared header's
  GetSubDef<CTavernGameDef> /alternatename (NF531-1: the declaration is in the header, the RHS is not in the table or src, no T3 line
  for 0x005ED4A0).
- pk_all --leaf: neq_new 0 and neq_head 0 for all rows. Gained copies are EQ or NOADDR n n. No ??_7 / ??_G definitions (VTDEF_EQUAL).
- name_gate: every row PASS or strictly fewer FAILs; no new FAIL line (evidence/name_gate).
- laymove r3: every named member SAME_OFFSET. The sizeof DIFFs are header classes whose retail size is proven
  (CTCPhysicalShieldSpell 0x54 assert + alloc; Def 0x148; CoinGolf alloc 0x180; SpotTheAddition alloc 0x188); no body uses sizeof.
- callee differential: only the intended respells (evidence/callee/*_diff.txt). Absolute: NOT_BOUND only for literals
  (??_C@ / __real@), which reloc_identity.SKIP_PREFIXES never records.
- rederive (W2): 6 GONE, matching TABLE_CHANGES (2 delete, 4 replace). apply_table --dry: misses 0, multi-target 21 -> 21.
  W2P carries the 7th line (delete of the PlayEffect stand-in).
  HAND_TABLE_CHANGES: header only.
- old-spelling census (evidence/census.txt): no other emitter outside W2.
- Definer link with a planted control, run on the 9-row set (W2P/evidence/link_W2_9rows*.txt). The plant reads as expected in both
  sets, and the definer set includes 0x00661F90. The only new duplicate is GetString@CDefString, the W2P rows' pick-any EQ copy
  against its NoDuplicates owner 0x00415D70 (RN-W2B-2). W2 is a subset of that set, so it has 0 new duplicates. Every symbol a W2 row
  newly defines was crossed against the landed self leaves: no hit (evidence/gained_defs_owner_check.txt, evidence/link_W2.txt).
- Tracker dry run (evidence/tracker): base and W2 come from the same repo stamp (REPO_STABLE 0e5ee27e). The 7-row W2 observed moves
  equal the 9 stated moves (EXPECTED_MOVES.stated.txt, written before the run): 7 split_fixable -> agree_pdb and 2 agree_unverified ->
  agree_pdb, with 0 new splits. The 9-row run gave the 11 stated moves, also with 0 new splits; it adds 0079deb0 and 0079eb30, which
  are W2P's EXPECTED_MOVES.

## Course corrections during the run
- The first tracker try showed 2 new splits (evidence/tracker/trkdiff_W2_try1.txt):
  - 0x00661F90: 0x00815C40 re-recorded its non-const GetCombatRadius. The local declaration is now const, matching the PDB
    QBEMXZ (qualifier only, R522-7).
  - 0x0129BA3C: a __real@ literal pair that my spec builder fed in but the landing never records. mkspec_w2.py now filters
    SKIP_PREFIXES, which also removes the two ??_C@ lines.
  After these fixes the whole gate chain was re-run on the final text.
- The 0x0079D2D0 CTCHaste.h header port gained leaf-referenced NEQ STLport copies, so it was rejected in favour of a row-local
  respell (F-W2B-7).
- 0x0079E300 / 0x0079EB30: the conversion form `= PDef->EndSound` DIFFERed 178v155. The rows use the explicit `.GetString()`.

## T3
T3_PULL.tsv (column 2 verbatim, with a batch column):
- W2: 3 lines close (nf295 0x00a593f0, nf310 0x005ECA50, nf309 0x0079DDB0) and 6 are pull_and_restore.
- W2P: nf307 0x0079DEB0 closes and 5 lines are pull_and_restore. W2P's lines are pulled only if W2P lands.
Each run dir carries its own T3_PULL.tsv.

## Files
VERDICTS.tsv, T3_PULL.tsv, FOLLOWUPS.tsv (H-W2B-1..6, F-W2B-4..7), RULINGS_NEEDED.tsv (RN-W2B-1, RN-W2B-2), DEBT.tsv
(0x00815C40 standin_cast), relabel.tsv (0x0079E500), LOCKS.txt.
