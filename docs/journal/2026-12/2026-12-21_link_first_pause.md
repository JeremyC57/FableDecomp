# 2026-12-21: link-first naming paused for a chat reset (Account A)

The owner paused all work so the coordinator could reset its chat:
- GEN4, LF22 and PB1 are stopped, and their states and tools are committed.
- The landing runner finished LF22_TINST_A1 (landed 166605ff08) and exited.
- Eight shipped kits are parked in the queue, ready to restart.

**Owner goal (unchanged):** finish the naming that blocks linking as fast and efficiently as possible, using automated work.
- A name proven from retail or a PDB is used.
- Otherwise a name is created and marked descriptive or `generated:link-only`.
- Everything must still match retail and link.

The owner's next step is a **full recheck of what can be automated** (brief:
`rebuild/candidates/manual/naming/link_first/research/auto1/PROMPT.md`). It is to be done with **two agents at most**, and PB1's
released work goes to one of them.

`$S` = `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad` (this container only).

## Count

Census refresh 39 (87823cd6ef), groups 1-3 of the link-breaking lists:

| group | baseline | fixed | open |
|---|---:|---:|---:|
| 1 collision | 3,518 | 1,108 | 2,410 |
| 2 wrong binding | 1,651 | 198 | 1,453 |
| 3 unresolved | 84 | 13 | 71 |
| total | 5,253 | 1,319 | 3,934 |

- Fixed means one of `agree_pdb`, `agree_std`, `agree_descriptive`, `generated_linkonly`.
- Counted by joining `LINK_BREAKING_OPEN.part*.tsv`, groups 1-3, with the tracker `NAMES.tsv`.
- Refresh 40 was started at d048d8914c and then stopped at 12:52 (advisor: pause everything). It ran no further than
  `inv.py --apply`, so `$S/census/out` is partial and `$S/census/cache` lacks about 11.5k of 58,957 rows
  (47,447 entries). The latest full tracker is `$S/census/NAMES_r39.tsv`. Run a full refresh
  (`$S/census/final.sh`) before the next landing: gate step 6b (`strongdef_check.py`) treats every uncached row as a
  candidate definer and compiles it, which made LF22_TINST_A1's step 6b take more than 3.5 h.

## Landing queue: parked

Landed today after the summary point (selection):
- B_HEAPPOP_1 2b17c08e2c (EXPECTED_MOVES fix e0dcc7eda5)
- B_STDCOPY_1 18d07ff13b
- B_RTREECLEAR_8_2 fc00269b05
- B_GIFRAME_2 2299a9b225
- PB1_TOKRESP_1 7dc9d7723f
- PB1_HDRHOME_1 5dbcc47216

LF22_TINST_A1 landed 166605ff08 at 16:34 (48 rows, 52 tracker moves, all gates passed; gate step 6b took 14,898 s
because the census cache was partial, see above). The runner then exited (`queue drained, end`). Its 48 claim lines
were removed from `p7_inflight/LF1.txt` (451 lines left) and from the snapshot under `agents/coordinator/inflight/`. All of B's queued kits have landed.

Shipped and queued but not landed, in queue order:

| kit | dir, tag | ship commit | rows |
|---|---|---|---:|
| LF22_LIST_1 | 2026-12-20_lf14, lf | f9c9e27dc2 | 7 |
| GEN_SO_P1 | 2026-12-21_gen, gen | df873d4ad6 | 53 (link-only) |
| GEN_B04 | 2026-12-21_gen, gen | cec6a23ffc | 180 |
| LF21_VECOVF_1 | 2026-12-20_lf14, lf | 2e84bfafd5 | 4 |
| GEN_V02 | 2026-12-21_gen, gen | 5d3aa64a0d | 76 |
| GEN_V01 | 2026-12-21_gen, gen | 919f848454 | 199 |
| PB1_TINST_2 | 2026-12-21_pb1, pb1 | a2002f16b3 | 10 |
| GEN_SO_2 | 2026-12-21_gen, gen | 171932b45f | 16 (link-only) |

The full queue lines are in `$S/landq.txt.paused_1244`; a copy is at `agents/coordinator/landq/landq.paused.txt`.

To restart:
```
cp $S/landq.txt.paused_1244 $S/landq.txt; rm -f $S/landq.end $S/landq.stop
cd /home/user/FableDecomp; nohup setsid bash $S/landq3.sh >> $S/landq.log 2>&1 < /dev/null &
```
- `landq3.sh` skips kits already in `landq.done`.
- A FAILED landing on a positive unexpected move (split -> agree) means another landing made it agree. Add the line to the kit's
  `EXPECTED_MOVES.tsv` in the pending dir (commit from `$S/wt_coord`), copy it into `$S/codex_review/kits/<KIT>`, move
  `landq.stop` aside and restart.
- GEN4 warns that B04, V01 and V02 were each built at their own base, so a family's last-definer move may surface that way.

## Built or gated, not shipped

| kit | rows | state | resume |
|---|---:|---|---|
| PB1_TOKRESP_2 | 3 | gated; comment in 00b93df0 fixed after the gate, needs a re-gate | `bash tools/gchain.sh PB1_TOKRESP_2 t4h` in `$S/p9_pb1` (HEAD_MOVED: `kchain2.sh PB1_TOKRESP_2 3 t4h rl`); ship with `SHIP_HDRMODEL_OK=1` |
| PB1_MAPRESP_1 | 2 | 006af1e0 ported onto `engine/CMessageEventFilters.h` (MATCH); rebuild + gate | `kchain2.sh PB1_MAPRESP_1 2 m5` |
| PB1_HDRHOME_2 / _3, PB1_TINST_1 | 11 / 7 / 19 | ready to build | `kchain2.sh PB1_HDRHOME_2 11 h3f`, `... HDRHOME_3 7 h5f`, `... PB1_TINST_1 19 ti1d rl` |
| GEN_B05 | 24 | built at 2299a9b225; gate stopped at 6b | `agents/state/GEN4/STATE_GEN4.md` |
| GEN_G01 | 332 deleting destructors (ruling 443fa539d0) | planned; build stopped | same |
| LF22_TINST_B1 | 103 | built; gate rerun | `agents/state/LF22/STATE_LF22.md` "PAUSE RESUME STATE (12:48)" |
| LF22_TINST_X1 / R4B1 / RBDEBT_1 | 27 / 5 / 11 | rebuild / never built / never built | same |
| LF22_RBTREE_1 / PUSHHEAP_1 | 4 / 3 | built; gate | same |

## Automated pools measured but not started

- **PID pool** (FZ2's binder probe: every binder copy is pick-any and identical): 722 rows (`agents/state/GEN4/PID_FOR_LF22.tsv`).
  LF22's first generator pass: 166 of 348 free rows pass. 128 fail with C2945 (a member of a non-template class needs another
  emit form), which is a generator change to size.
- **split_fixable token respell:** 49 candidates, about 20 expected.
- **Probe re-run:** 56 rows FZ2's probe never covered.
- **SID/SDF declaration route** (`respell_batch --decl`): 123 rows; the pass rate has not been measured.
- **Deleting destructors:** G01 takes 332; 118 go to agents (a named class owns the vtable).
- **PB1 residue:** 52 cheaper-edit rows for GEN4, 12 hand ports, 84 tinst residue (address lists in `agents/state/PB1/lists`).

## Rulings and decisions today (all in EXTRA_RULES)

- Owner: vendor rows are generated after an SDK check; B's band is open while B is paused; CX1's claims are released.
- Owner: cleanup-marked local models are allowed; self-only renames are link-fix only; weak hints don't block a created name;
  undecidable direction takes the cheaper edit.
- Advisor (443fa539d0): deleting destructors no RTTI class reaches take `ScalarDeletingDestructor_<addr>`, judged per pool.
- 133 rows of B's band were used by GEN_B04 and GEN_SO_P1; logged in COORDINATION_LOG and `agents/A/BBAND_RELEASES.tsv`.
- Follow-up: verify_and_land's strict-header path ignores LOCAL_MODEL_CLEANUP. Seen on one row (0063ec80), so it was not
  patched.

## Where state lives

- **Committed:**
  - `agents/state/{GEN4,LF22,PB1}/` (tools, env, STATE);
  - coordinator tools: `tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/` (landq3.sh, resume2/ship.sh,
    ship_b.sh, qfront.py, gate_slot.sh, census/final.sh);
  - claim snapshot: `agents/coordinator/inflight/`.
- **Scratch only** (PDB-derived, never commit):
  - `$S/gen4` (AGENT_ROWS, ROW_NOTES);
  - `$S/p9_lf22/HELD_ROWS.tsv`, `PKD.tsv`;
  - `$S/p9_pb1/g4/*.tsv`;
  - the symbol map `$S/codex_review/symbol_map/out_d1bddab846`.
- **Worktrees:**
  - `$S/wt_coord`: coordinator commits;
  - `$S/wt_census`: census;
  - `$S/wt_gen1`, `$S/wt_gen4` (`--shared` clone, 4.1 GB): GEN4;
  - `$S/wt_p3_root` (= `wt_lf3`): LF22, dirty from a killed gate, which the next gate resets;
  - `$S/wt_mc1`: PB1.

Disk was about 5 GB free; keep at least 4 GB.

## Resumed (23:00 UTC)
- Census refresh 40 finished FINAL_OK at 70ffef6094 (18:55): 3,864 open (group 1 2,397, group 2 1,396, group 3 71); 70 fixed since census 39, none reopened.
- Census refresh 42 finished FINAL_OK at ec29a3fd27 (2026-12-22 04:19): 3,325 open (group 1 1,891, group 2 1,363, group 3 71); 1,928 of 5,253 fixed. Count tool: `link_first/coordinator/lbcount.py`.
- AUTO1's plan is final: `rebuild/candidates/manual/naming/link_first/research/auto1/PLAN.md`.
- The coordinator runs census refresh 41 on the merged head, then restarts the landing queue with the 8 parked kits. GEN4, LF22 and PB1 stay stopped until the owner answers.

## Lanes and swarm (23:35 UTC, owner: "Launch six, brief B")
- **Builders (3):** GEN5 (generated names, then GEN_VSLOT_1 with 18 PDB names), LF23 (template instances), TH1 (thin homes and tool change F6). Briefs: `link_first/agents/prompts/2026-12-21_{AUTO_LANES_common,GEN5,LF23,TH1}.md`. State: `$S/lanes_1221/STATE_<LANE>.md`.
- **Name research (6, read-only):** NR1 to NR6, 807 rows, brief `prompts/2026-12-21_NR_name_research.md`, output `$S/nr/NR*/PROPOSALS.tsv`, checked by `coordinator/name_proposal_check.py`. Main samples each table before an editor uses it.
- **Account B:** 347 strong-copy rows, `link_first/agents/B/STRONG_BRIEF.md`.
- **Owner answers:** the 92 third-spelling rows: automatic ones first, the rest by hand (82 / 10; EXTRA_RULES 2026-12-21). Still open: Q1 tier D (14 placeholder names), Q2 (invented classes, 14 rows plus the 10 above), Q6 (class rename), Q7 (lookalike PDB names), Q8 (TU flags).
- **Landed since the restart:** LF22_LIST_1 (7), GEN_SO_P1 (53), GEN_B04 (180). Queue: LF21_VECOVF_1, GEN_V02, GEN_V01, PB1_TINST_2, GEN_SO_2, LF22_RBTREE_1, LF22_PUSHHEAP_1.
- **Refused:** GEN_B05 as built. 18 of its 24 names are in FableWin.pdb (class-table slots); ship.sh now checks this (`slot_name_check.py`).
- After the queue drains: census refresh 42, clear landed rows from `$S/p7_inflight/*.txt`, plan editor kits of about 60 rows.

## 2026-12-22 00:15: state of the running work (replaces the lane and queue lists above)
- **Process.** Builders end with `LAND_PRE=1 land_check.sh` (PRECHECK_PASS). `ship.sh` accepts that; the landing runs the full gate. `landq4.sh` puts a refused kit in `$S/landq.aside` and goes on.
- **Builders** (briefs in `link_first/agents/prompts/`): LF23 and TH1 (template and thin-home rows), GEN5 (generated names, hand kits), NE2 (`2026-12-22_NE_name_editors.md`: lists NR2, then NR4), NE3 (NR3, then NR5).
  Claims: GEN1.txt GEN5, LF1.txt LF23, PB1.txt TH1, LF2.txt NE2, CX1.txt NE3, B_STRONG.txt account B. NR1 went to LF23 and GEN5, NR6 is reviewed and has no editor yet.
- **Queue:** GEN_SO_2, LF22_RBTREE_1, LF22_PUSHHEAP_1, GEN_V01. Set aside: PB1_TINST_2 (a landed caller still uses 00478743's old name; TH1 rebuilds it).
- **Worktrees:** wt_census, wt_gen1 (NE2) and wt_ne3 (NE3) are sparse: rebuild/candidates/manual/pending and /batches are not checked out there.
- **Repair booked:** 30 landed generated names sit on real PDB methods in class tables without RTTI (GEN5, GEN_VSLOT_2). slot_name_check.py now stops new ones.
- **After the queue drains:** census refresh 42 (`$S/census/final.sh`), clear landed rows from the claim files, tell LF23 that RBTREE_1 and PUSHHEAP_1 landed.
- **Open owner questions:** Q1 tier D (14 rows), Q2 (about 14 rows with invented game classes), Q6 class-rename pilot (up to about 97 rows), Q8 TU-flag restore, and a class name for libpk's 00c1ed80, 00c31e80 and 00c493e0.
