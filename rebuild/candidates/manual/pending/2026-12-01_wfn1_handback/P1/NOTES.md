# WN1A — wfn1 POOL_1 (15 rows) — 2026-12-01

Verdicts (VERDICTS.tsv): ported 8 / held 2 / header_lane 4 / not_naming 1.

- ported (batches/W1): 0x0047EEE4, 0x00497F80, 0x004C7CA0, 0x004D4C88, 0x004DA4FA (own unit, pending RN-W1A-1), 0x004FD020, 0x005063D0, 0x00520C80
- header_lane (overlays in ov/, drafts in drafts/, queue lines H-W1A-1..4 in FOLLOWUPS.tsv): 0x00476505, 0x0048F50C, 0x004ADF40, 0x004EA1F0
- held: 0x004E6D8A (push_back 0x004E40C3 has no definer row, F-W1A-3), 0x004EBDF1 (NEQ same-TU vector<C2DVector> copy, F-W1A-4)
- not_naming: 0x004EB9E8 (the target self of 0x004DF84E is a propagated label, F-W1A-1)

## Run dir batches/W1 (land_scripted)
Each row is its own unit (UNITS.tsv kind `-`); no header change, so no includers. orig/ was cmp-equal to the repo for all 8 at the final check.

Gates (evidence under batches/W1/evidence/):
- vland --recheck-landed HEAD v new: RELOCATION_MATCH both sides, all 8.
- strict r449d: never worse; 00497f80 and 004d4c88 HEADER_POLICY -> RELOCATION_MATCH; 0047eee4, 004c7ca0, 00520c80 HEADER_POLICY both sides.
- objcmp (SUMMARY.txt): leaf RAW_EQUAL and RELOC_OFFSETS_EQUAL, DRECTVE_EQUAL, neq_new=0 for all 8.
- pk_all --leaf: 0 NEQ; gained copies EQ or NOADDR (n n).
- name_gate like for like: 0047eee4 11 -> 10 (the split_fixable line gone; a SHARED_HEADER_AVAILABLE line swaps CTCHeroStats for CTCInventoryStats, same count), 00497f80 4 -> PASS, 004c7ca0 8 -> 2, 004d4c88 3 -> PASS, 004da4fa 5 -> PASS, 004fd020 5 -> PASS, 005063d0 2 -> PASS, 00520c80 7 -> 2. R505-3: the renamed GetTC COMDAT of 0047eee4 is raw-equal (0047eee4_gettc_R505-3.txt). R499-3b: the other gained COMDATs carry PDB names.
- laymove r3 (layout/laymove.tsv): SAME_OFFSET except 4 stub-record sizeof DIFF lines, each with the retail size proven and no field access or sizeof in the body: CProgressDisplay 0x88, CPlayer 0x22c, CPlayerManager 44 (RN571-4), NThingManager::CEntityRuntimePersistence 40 (Egor 52 less container deltas).
- definer link with planted control (evidence/link_W1.txt at the folder top; expected in batches/W1/evidence/link_W1_expected.txt): the planted 005063d0 duplicate gives 1 per set; no other duplicates. Only unresolved names are the same CTCPhysicalShieldSpell vtable names on both sides; HEAD's extra unresolved pointer ctor is gone.
- callee checks, differential and absolute (callee/, callee_abs.txt); table re-derive (rederive.txt); apply_table --dry (re-run at the final HEAD): delete 4, replace 4, rewitness 1, 0 misses, multi-target 21 -> 21 (apply_table_dry.txt). The four deletes (005ccc91, 00487510, 00449910, 00502620) are NF517 cases: the new PDB pair is already tabled under another witness, so only the old line goes; applied to a copy of the table, duplicate (symbol, target) keys stay at 144.
- old-spelling census (R495-2 / R522-6): 0x004DA525 and 0x004E40C3 still emit ??0CElement16_004d788d, so that line is rewitnessed (HAND_TABLE_CHANGES.tsv; census probe output in evidence/census.txt) and 0x004D788D does not move.
- tracker dry run (tracker/trkdiff_W1.txt): moves exactly as stated in EXPECTED_MOVES.tsv (10 split_fixable -> agree_pdb, 004da4fa split_unknown -> agree_std); 0 new splits; REPO_STABLE both runs.

## Things the coordinator should know
- HEAD moved during the run: the base tracker reads agree_pdb 32,730; W1 reads 32,740 (+10) and agree_std +7.
- Sandbox artifact: six ??_C string literals of 0x0047EEE4 (0x01231728, 0x01236A1C/38/50/58/74) enter as agree_std in the dry run only because record_bindings records every relpair; HEAD binds the same literals untabled. They are not stated moves.
- 0x00449910 narrows from 4 to 3 spellings and stays split_fixable (T3 nf301 pull_and_restore): 0x004C7CA0 now binds the PDB const GetPlayer; stand-ins at 0x0083C690 / 0x0044A2A0 remain.
- 0x0079E5F0: the table line was the stale ??0CClass_0079e5f0 while HEAD binds ??0CTCPhysicalShieldSpell@@QAE@PAVCThing@@@Z untabled; TABLE_CHANGES replaces it with the PDB ??0CTCPhysicalShieldSpell@@QAE@AAVCThing@@@Z (the 0x0079E5F0 object defines exactly that).
- 0x00520C80 now binds 0x0129AAF4 as ?NullChar@CCharString@@1DB (PDB spelling; HEAD bound it as an empty-string literal).
- 0x0047EEE4 is an NF544-1 row-local respell (local CTCInventoryStats::GetTimeSpentInGame declaration agreeing with engine/CTCInventoryStats.h); including the header fails while the CTCBase chain is local (F-W1A-2).
- RN-W1A-2 (RULINGS_NEEDED.tsv) asks whether the 0x0047EEE4 like-for-like SHARED_HEADER_AVAILABLE swap is acceptable; default if no: drop that row with its 005ccc91 delete line, move and T3 536 close.
- RN-W1A-1 (RULINGS_NEEDED.tsv) decides 0x004DA4FA; if no, drop it plus the HAND rewitness, its EXPECTED_MOVES line and its CATALOG / relabel lines; the other 7 rows are independent of it.
- No descriptive names: every landed name is a PDB name (Ego_r / FableWin, except ?NullChar@CCharString@@1DB at 0x0129AAF4: Ego_d only, one PDB set; coordinator correction at landing).
- Probe parity lines for all 15 probes: evidence/probes.txt.
