# WN2D — wfn2 POOL_4 (15 rows) — 2026-12-01

**Open / partial gates (read first):** the tracker dry run ran without the CATALOG relabel copy (disk hit 0 MB free once; RN-W2D-2), so
0x00880200 read agree_unverified in the sandbox where agree_pdb is the stated move. Every other gate ran on the final row text.

Verdicts (VERDICTS.tsv): ported 10 / held 3 / header_lane 2 / not_naming 0.
- ported (batches/W4, 10 units, each its own unit, kind `-`): 0x00880200, 0x0088ED20, 0x008A8EB0, 0x008A9DD0, 0x008A9E30, 0x008A9E60,
  0x008CB780 (table-only, RN-W2D-1), 0x008D6780, 0x008D9530, 0x008F0280
- header_lane: 0x0088A070 (H-W2D-1), 0x008A9DB0 (H-W2D-2, overlay proven)
- held: 0x008953A0 (R525-2 / NF529-1, nf345 identity), 0x008C0900 (whole-row header port, F-W2D-2), 0x008D03A0 (PDB self needs
  CGameScriptThing.h, F-W2D-3; pulled from W4 after try-1 gates: its new self QAEX_N is in no PDB set and name_gate gained a LOCAL_CLASS line)

## Run dir batches/W4 (land_scripted)
No shared-header change, no overlay: no includers to re-grade. orig/ equals the repo sources and head/payload.json (checked at the end).
Base: HEAD after the wfh3 landing (13:40-13:45Z); all W4 gates ran after it.
- vland --recheck-landed HEAD v new (runpair481): RELOCATION_MATCH both sides, 10/10 (work/vland_W4{h,n}.log).
- strict r449d HEAD v new: 7 RELOCATION_MATCH both; 0x008A8EB0 / 0x008CB780 / 0x008D6780 HEADER_POLICY both (their row-local models,
  unchanged). Never worse. pk_all --leaf on those strict-debt rows' new objects: 0 NEQ.
- objcmp (evidence/SUMMARY.txt): leaf RAW_EQUAL + RELOC_OFFSETS_EQUAL 10/10, DRECTVE_EQUAL 10/10, ??_7/??_G/??_E/??_R definer sets
  equal (evidence/syms). Every `// Leaf:` is a symbol its new object defines (exact match).
- pk_all --leaf HEAD and new: 0 NEQ everywhere. Gained copies, all NOADDR leafref n / reach n and in neither reloc_bindings nor
  self_symbols: ??1CCreatureAction_InterruptableMidAttack@@UAE@XZ (0x008A8EB0, replaces the stand-in class's), ??$_Construct@VCoin@@V1@@std@@...
  (0x008F0280, try-1; the final text uses stlport/fable_containers.h). New self ??$__uninitialized_copy@PAVCoin@@... : 0x008F0450 (the only
  other emitter) reads EQ at 0x008F0280 (evidence/pk_008f0450_census.txt).
- name_gate HEAD v new: 00880200 5 -> 1 (the self line, now agree_unverified until the catalog relabel), 008a8eb0 4 -> 1, 008a9dd0 /
  008a9e30 / 008a9e60 / 0088ed20 / 008f0280 -> PASS, 008cb780 17 -> 17 (unchanged source), 008d6780 9 -> 8, 008d9530 15 -> 14. No new line.
- laymove r3 (evidence/layout/laymove.tsv, 15 lines, all numeric): SAME_OFFSET except 0x00880200's empty CSpellContainerList stub (1) ->
  CTCPhysicsBase 64 (Egor 64, header asserts 0x40, full view; the body uses no member and no sizeof: RN571-4 form).
- definer link with planted control (evidence/link_W4.txt, expectation written first in link_W4_expected.txt): sets = 10 rows + target
  self objects 0x006AF630 0x0063A300 0x007F1AC0 0x008AE160 0x008AE5E0 0x008AE810 0x008AEA40 0x004C7990 0x00662B10 0x006A15A0 0x008EFF40
  + 0x008F0450 + 0x008F0570 + one plant of 0x00880200. HEAD 1 dup (AddChild, the plant), new 1 dup (GetGroundHeight, the plant): 0 new.
  Every rebound name resolves in the new set; the stand-ins are unresolved only in HEAD; ??0CElement60 stays unresolved once (0x008F0570).
- callee pairs: differential (evidence/callee/*_diff.txt) exactly the intended rebinds (0x008CB780: no diff); absolute (callee_abs.txt):
  39 SELF, 4 TABLE, 7 NOT_BOUND = string / float literals only.
- table: rederive.txt (10 GONE = the 10 TABLE_CHANGES deletes, NF517 each: every new pair is tabled under another witness; 1 GONE =
  0x008F0280's copy-ctor line -> HAND rewitness to 0x008F0570). apply_table --dry: delete 10, misses 0, multi-target 21 -> 21
  (evidence/apply_table_dry.txt); HAND: rewitness 1, misses 0, 21 -> 21 (evidence/apply_table_dry_hand.txt).
- old-spelling census (evidence/census.txt): only 0x008F0570 still emits a dropped spelling (the CElement60 copy ctor).
- tracker dry run (trk_sandbox26 = trk_sandbox25 + disk patches, tools/PATCHES/trk_sandbox26.py.patch; base and W4 both REPO_STABLE
  40ae600c..): 11 SPLIT_CLOSED, 1 SPLIT_NARROWED (0x0063A300 3 -> 2), 1 CHANGED (0x008EFF40 witness list), 0 new splits
  (evidence/tracker/trkdiff_W4.tsv). Matches EXPECTED_MOVES.stated.txt except 0x00880200 (agree_unverified in the sandbox: RN-W2D-2).
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt over rows + every HEAD / new relocation target, column 2 verbatim): 9 close, 14
  pull_and_restore. Column-4-only mentions checked too (nf311 0x006A1440 names 0x008d9530: listed; nf423 0x0088EA20 names 0x008D03A0,
  which is not in W4).

## Course corrections
- Probes PR..PR4 (drafts/probe_batches): three drafts hung VC7.1 (CDefPointer.h `#error` cascade, see F-W2D-5); clang prechecks fixed them.
- 0x008F0280's first port (row-local namespace std) gained a LOCAL_CLASS __false_type name_gate line; the final text uses
  stlport/fable_containers.h (FABLE_STLP_OUTOFLINE_UNINIT_COPY) and passes name_gate. W4 gates were re-run whole on the final text.
- No descriptive names: every new name is in Ego_r and/or FableWin (the CTCAIScratchpad statics are FableWin-only: one PDB, used as
  proven) or std-scoped (0x008F0280).
- Lock owner WN2D; locks released (LOCKS.txt). work/ kept small; disk ran at 0-90 MB free.

## Final-review corrections
- 0x006A15A0: the tracker dry run shows agree_pdb because it sees table spellings only. Source read of the other binders: 0x00859D80 and 0x00890220 use the PDB spelling; 0x008D75D0 declares a free `IsThingCarryingMeleeWeapon(CThing*)` (untabled, non-PDB; DEBT + F-W2D-6); 0x00857B70 declares `(Creature*)` but retail shows no call in its first 1200 bytes. Not compiled (disk was 34 MB free), so the full object census is still open.
- 0x00880200: EXPECTED_MOVES now gives the observed value agree_unverified (tracker ran without the relabel; see RN-W2D-2). agree_pdb is the expectation once relabel.tsv is applied.
- ??1CCreatureAction_InterruptableMidAttack@@UAE@XZ (FableWin PDB only) is now emitted as a pick-any copy by 0x008A8EB0, which resolves 0x008AE160's reference; no landed row has it as self.
