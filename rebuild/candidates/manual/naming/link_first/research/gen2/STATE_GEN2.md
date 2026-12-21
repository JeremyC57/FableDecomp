# STATE_GEN2 (2026-12-21)
RESUME POINT: step 1 + step 2 done, counts reported to main; WAITING for main's rulings on Q1-Q4 before step 3 (body-hash stems).
- Worktree: $S/wt_gen1 reused (wt_gen2 failed: disk full, about 2.1 GB free), detached at 382bcc598e (contains 9f20b6792f and the census
  commit f39d5cb805); origin/FullDecomp is now 2aacbaf566: sync before any build. Census FINAL_OK at f39d5cb805.
- Tools ($S/gen2/tools): tmatch.py (many-to-many masked compare at catalog size [symmap_in/starts.tsv.gz]: Ego_r, FableWin, retail rows
  with status agree_pdb / agree_std / rtti_identified / agree_descriptive) -> t4/HITS.tsv, TMATCH.tsv, SIZES.tsv;
  step2.py t4 -> STEP2.tsv (CTCCarryable_OnKill vs the 3 CX1_RTREECLEAR_1 clears); classify.py t4 -> CLASSES.tsv (llvm-undname, keys,
  T evidence: vft / binder at current census sha / caller spelling or Ego_r typed member / ref / run neighbours). t4/FAMILY_COUNTS.txt.
- Run env: export S W=$S/wt_gen1 REPO=$S/wt_gen1 FABLE_EXE=".../Fable.exe" EGO_R_EXE="$S/pdb/debug tlc/ego_r.exe"
  FABLEWIN_EXE="$S/pdb/debug tlc/FableWin.exe" CACHE=$S/symmap_cache. tmatch ~8 min (nice), classify 30 s.
- Outputs hold PDB-derived names: scratch only, never the repo.

## Update 2026-12-21 (after rulings 35870614a5)
RESUME POINT: stem table $S/gen2/FAMILY_STEMS2.draft.tsv (117 lines keyed on family + body hash + size) and pilot rows
$S/gen2/pilot2_rows.txt (20) SENT to main; WAITING for approval. Then: gen_kit2 (GEN1's gen_kit + body-hash refusal + per-row class
check + Q2 neighbour note + template note/basis), build GEN_PILOT_2 on wt_gen1 synced to HEAD, gate, report with FILES.tsv count.
- Current classification: t5 (tmatch with the callee-consistency check; classify with G structural detection, Q2 sandwich rule):
  i 191, GX 12, T/iii 234, Q/iii 260 (generatable 697); K 9, T/ii 22, Q/ii 4 (agents 35); G 102 (held; t5/G_VTABLES.tsv).
- Q1 xref (tools/xref.py -> t5/XREF.tsv): all 264 CDefPointer/CIVCP Q rows unreferenced (no E8/E9, no funclet; 2 coincidental imm32).
- naming_status generated_ok / genb accept `generated:link-only:template=A::m|B::m` (startswith); no patch needed.
- No candidate row is in any inflight list, B_LIST/SHIPPED/B state or hp active (t5/OWNED_NOW.tsv empty).
- wt_gen1 now at 35870614a5.

## Update: pilot built (main approved the stems with 3 changes, applied in stems2.py -> FAMILY_STEMS2.tsv)
RESUME POINT: GEN_PILOT_2 (20 rows, base 51180ab2df) built by tools/gen_kit2.py ($S/codex_review/kits/GEN_PILOT_2); gate running via
$S/gen2/gate_pilot2.sh (log gen2/gate_pilot2.log; output gen2/gate/GEN_PILOT_2). After the gate: in wt_gen1 `git checkout -- .` and
rm -r rebuild/candidates/manual/pending/GEN_PILOT_2. $S/p7_inflight/GEN1.txt = the 20 pilot rows.
- ?thingbuilding_ip_equal (4 rows) HELD until LF21_IPEQ_1 lands; then re-run classify on them (operator== hit -> T/iii, stem per Q4
  (existing operator== stand-in spelling, else Equal), basis template=operator==<CIntelligentPointer>; no hit -> i IntelligentPointersEqual).
- Step 5 (batches of 100-200) waits for main's go-ahead after the pilot lands, with a census refresh between kits.

## Update: GEN_PILOT_2 KIT_GEN_PILOT_2_GATES_PASS at 51180ab2df (20 rows, FILES.tsv 23 lines: 20 src + 3 tests, 20 moves -> generated_linkonly)
RESUME POINT: pilot handed to main. wt_gen1 clean at 51180ab2df (pending copy removed). Next = step 5 after main ships the pilot and it
lands: batches of 100-200 rows per kit (rows = CLASSES.tsv i / GX / T-iii / Q-iii with a table stem; exclude pause files, the 4 held
thingbuilding rows), each built with tools/gen_kit2.py (env: source $S/gen2/env.sh; ROWS file absolute path), gated with a copy of
gen2/gate_pilot2.sh; census refresh + main's go-ahead between kits. Before each batch: re-run tmatch.py / step2.py / classify.py /
stems2.py at HEAD (new landings can add oracles) and send main any new table lines.

## Update: thingbuilding re-classified after LF21_IPEQ_1 (da49161916)
- 006a28a0 00737310 0074cb00 007c2880: masked body (30 bytes) and both callees (CBaseIntelligentPointer::GetPItem 0x00A01B50) equal the
  six landed operator==<T>(CIntelligentPointer<T> const&, CIntelligentPointer<T> const&) rows 0x0065D655..0x0065D700; no call / jmp /
  data / imm32 reference; neighbours one-sided (006a28a0, 0074cb00, 007c2880) or none (00737310) -> T/iii, stem Equal, basis
  generated:link-only:template=operator==<CIntelligentPointer>. Recorded in t5/RECLASS.tsv (applied by classify.py) because the census
  tracker (real.json 02:51) predates da49161916; after the next refresh tmatch finds these oracles natively. stems2 -> FAMILY_STEMS2.tsv
  (thingbuilding line: Equal). gen_kit2 pre-proof plans all 4 (?Equal_<addr>@@YI_NPAUCIntelligentPointer@@0@Z). Not in the pilot.
- Totals now: i 187, GX 12, T/iii 238, Q/iii 260 (generatable 697); agents 35; held 102.
