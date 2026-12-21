17:15 AUTO1 start; read brief
17:15 read PLAN, FZ1, README, common_brief, EXTRA_RULES tail
17:16 wt_gen4 borrowed: HEAD d99125f2075b9d0a4b1f4f1ac39e350ab22e3c62, git status porcelain lines=0, branch HEAD
17:18 wt_gen4 detached to 70ffef6094 for measurements (restore: git -C $S/wt_gen4 checkout -q --detach d99125f207)
17:26 started tinst3 PID run (471 rows, 2 workers) pids above -> work/pid3_*.jsonl
17:27 tinst3 workers PIDs 14451 14452 (setsid bash), python 14454 14455
17:31 MEASUREMENTS.tsv started with agent-measured lines
17:36 PID tinst3 done (471: 383 compile+ident pass, 287 clean; tiers A90 B23 C117 claim57). Started U-std tinst3 (208) and decl_probe (553 lines); bash PIDs above
24056 24057 
17:42 decl probe done (553 lines: 51 DECL_OK; SID move 61/99 lines). Pilot AUTO1_TINST_P1 (46 rows) kit input written; prebuild started PID 31411  (wt_gen4 will be at origin tip 79e6e0b7b4, docs-only over 70ffef6094)
17:48 P1 build 1: 15 proven / 34 LEFT (16 X==self or no-cache/residual dropped; 16 leafeq -> relpair HAND lines); build 2 started
17:54 P1 build 2: 26 proven, 2 LEFT (pk_all NEQ GetSubDef copies, PB1's known pattern) -> dropped; build 3 started
17:59 bprobe done on 173 unprobed rows (PID 69, U 39, SDF 7, PDF 4, >20 binders 54); tinst3 on the 69 new PID rows started
18:02 P1 build 3: 26 proven, 0 LEFT (kit at $S/auto1/kits/AUTO1_TINST_P1); assign.py v1 written (ASSIGN.tsv); waiting for census FINAL_OK to gate
18:03 pilot AUTO1_TINST_P2 (tier A+B not in P1, incl. spec-drop and re-probe rows) build chain started
18:12 PLAN.md v1 written (gate + r40 sections pending)
18:13 bprobe on the 54 rows with >20 binders started (1 worker)
18:25 P2 built: 35 rows (55 input: 16 already landed by A1, 1 test prototype, 5 stale census, 2 pk_all NEQ dropped)
18:25 gate_a1.sh (P1 then P2) started, waits for census FINAL_OK; pid 17668
18:30 stopped gate_a1 runner (pids 17666/17668) per advisor; finish_lf15 dry run
18:31 U-std diagnosis: bodies exist in the shared STLport headers (e.g. fable_deque.h); started hdr-form rerun on the NOT_EMITTED std rows
18:33 stopped my ustd2 run (pid 24118) at 69 rows: header form needs per-row assembly (C2084 placement-new redefinition, broken std blocks); time-box reached
18:33 P1 rebuild without the tier-O row 0085db50 started (chain_a1)
18:33 gate_a2.sh started (pid 27048): waits for FINAL_OK until 03:30 UTC, re-joins on r40, gates P2 then P1 with drop-and-regate (max 3 gates each)
18:42 P1 rebuilt: 25 rows (tier-O row dropped). Deleted both _work dirs. Waiting for FINAL_OK (gate_a2 pid 27048)
18:43 PLAN.md v2 written (advisor corrections; gate and r40 sections pending)
18:46 many-binder probe folded (SDF 17, U 12, PDF 6, PID 4, SID 1, >200 binders 14); ASSIGN regenerated
18:55 census refresh 40 FINAL_OK 70ffef6094 (18:5x, much earlier than the wdelta-rate estimate); gate_a2 re-join running
18:56 r40 re-join done: open 3,864 (g1 2,397 g2 1,396 g3 71); 70 fixed since r39 (64 of the 68 post-r39-landing rows), 0 reopened; P2 gate running
19:03 gate pass 1: P2 STOP step 3c (005cbdbd: caller spelling already another address's self -> new tier X2); P1 STOP step 4 regrade 23/25 (005697c0, 00c30a40 HEADER_POLICY: strict header path, known LOCAL_MODEL_CLEANUP gap). Rows dropped; run_regate.sh started (rebuild + gate P2 then P1)
19:20 P2 gate 1 (rebuilt, 34 rows): STOP step 4 regrade 23/34: all 11 refused rows are tier B (HEADER_POLICY). verify_and_land.py strict header path has no LOCAL_MODEL_CLEANUP support (hdr_gate.py has it): tier B cannot pass the stock gate; affects LF22_TINST_B1 (105) too. Runner drops them and regates.
19:41 P2 gate 2 (23 rows): STOP 6b, 3 rows (a landed non-binder row emits a differing pick-any copy of the new self, referenced from code). Gate 3 with 20 rows next
20:00 P2 gate 3 (20 rows): all 22 expected moves happen; STOP step 8: 2 non-kit addresses (006741e0, 0085dfd0) gain a second spelling through callee HAND pairs of 3 rows (0085e410, 0085e4c0, 0086d9d0). Drop file fixed (gate_drops took every MOVE line); manual gate 4 with 17 rows after P1
20:04 disk fell to 4.2 GB (P1 gate DISK_STOP before gating); deleted my gate dirs/_work/objects -> 4.8 GB. run_regate2.sh: P2 rebuild (17 rows) + gate 4.., then P1 gate
