# B2: hand-over page of the second builder machine (account C), 30 December 2026

**The work on this machine ends with C_ONE_10** (owner, 30 December 21:08 UTC). No agent and no new kit runs here. The day-by-day log is `STATE_LOG.md`; paths that begin with `swarm/` or `lanes/` there are folders of the machine, not of the repository.

## Finished
18 kits since 27 December, all landed; stages in `kits/`, last one C_NMIX_24 (c4279a09f2). `swarm/BUILT.tsv` has the stage sha of each hand-over.

| Kit | State |
|---|---|
| C_ONE_10 | HANDED OVER again in `kits/C_ONE_10`: 178 rows + 21 thin (0x00749810 joined on the word of account A), 204 addresses, stage 18a5dd94790310eb84bdd46bcedfca5b8b452e49, base 23234c3989, BUILDER_PASS at 5fb2c709ad, 199 of 199 equal to Fable.exe |

## Prepared, not built
| What | Where | Laid on | What it needs |
|---|---|---|---|
| C_GETSUBDEF_4, 20 rows | `in/C_GETSUBDEF_4` | 29 December, 09:43, partly on prepared texts of C_NCURE_17 and C_NENGINE_1 (both landed since) | C_NHARD_17 and C_NENGINE_2 have to land first (C_NCURE_6, C_NCURE_8, C_NCURE_17, C_NENGINE_1 and C_NR402_1 have landed): all strong copies of a lookup turn pick-any in one step. Then the edits go on the final texts and every check runs again; first with `strongdef_check.py` |
| Single finished rows | `LATER_ROWS.tsv` names them; texts in `in/LATER_C_NTEXT_2`, `in/LATER_005c9a95`, `in/LATER_006edc50`, `in/LATER_0070b1c0`, `in/ROWS_FOR_C_NR402_1` | 29 and 30 December | the partner rows in column 2 |
| Drafts, not sorted | `in/LATER_DRAFTS`, `drafts_later`, `drafts_wait`, `closing/D1`, `closing/D2`, `archive_2026-12-30` (class drafts, laterrows) | various | compare with the head first; some rows have landed since |

## Only planned (nothing of them exists here but the plan)
- **C_ONE_12, C_ONE_14, C_ONE_16:** row lists in the coordinator's pack `../../SWARM_2026-12-28/names1` (KITS.tsv, kits/). C_ONE_14 without 006fb9c0 006fbd60 006fbfd0 006fc070 006fcb90 (landed with C_ONE_09); C_ONE_16 without 005bacec. Model of a finished kit: `kits/C_ONE_10`; order text: `swarm/orders/C_ONE_10_build.md`; scripts: bundles `archive_2026-12-30/scripts_*`, folder `swarm/names1d`.
- **C_NSOUND_4:** 00c4aa30 00c4aa40 (buffer memory of PKCBufferedReader), 00c48f80, 01215a30, five reply records of libpk/PKCOneShotQueue.h.
- **The 32 later kits** of 29 December: `swarm/PLAN_FINAL.md`, `swarm/PLAN_FINAL.tsv`, `swarm/DEPS.md`. Copy kits come last (owner): C_NCURE_20 C_WSCRIPT_4 C_NCURE_7 C_WSCRIPT_3 C_NCURE_1 C_NCURE_11 C_WCURE_3 C_WCURE_4 C_NCURE_12 C_WSCRIPT_5. Some may have been taken over by the other machine: look at the claims first.

## How a kit was made here
1. Rules: `swarm/RULES.md` (the end counts most). Checks before the build: `swarm/drypass.sh`; which script does what stands in the first line of each script in `swarm/` and `swarm/lane_tools/`.
2. Build: `lane_tools/CB3_sh2/buildone.sh KIT FOLDER "TITLE"` (lane 3), then `builderrun.sh` by itself (pre-check, LAND_BUILDER=1, kit_tests). Limit of the command two hours, not 30 minutes.
3. Closing, in this order: `tool/exekit.sh`, `mknames.py`, `exekit.sh` again (last line `rc 0`), `eq7.sh`, `homerep.sh` (absolute paths), `unwindself.py`, `testhash.py`, `bookown.py`, `cuttest.sh`, `joint.py`, README part "On the built objects", `lane_tools/GATE/publish.sh`.
4. Merge only with `swarm/syncmerge.sh`: account A keeps the B2 folder out of FullDecomp, a plain merge deletes it.

## Known traps
- A thin row (its text does not change) whose own function calls a renamed function needs its own HAND.tsv and KIT.tsv line; only the build sees it (0055f710).
- A name whose table line the build deletes while landed rows outside still carry it: NOHOME_BOOK line, or keep the table line. Step 3d on the built tables decides (009b4a20).
- A name of an unnamed namespace with two homes: `mknames.py` says NOT BOUND; read the call in Fable.exe, write the line by hand (GetPActionAnimSet, 00693250 and 008f4aa0).
- A check that read 0 objects also says 0: look at the number of things read.
- `Leaf:` lines that end in `?A0x` without the number: `home_change.py` says "function not found"; give it the whole name (008686e0).
- The builder's trial does not know TEXT_SITE.tsv in `eqdry.py`: one STOP there is no fault when `leafeq.py --text-site` passes (008d87c0).

- A pass that deletes the HEAD objects first and makes its lists before they are compiled again writes wrong lists without a stop (MODEL_TESTS, copies without a home of C_ONE_10, 30 December): compare every list with the one before.
- An inline switch taken anew: compile the row without it and compare all functions of the object; if nothing changes, the line goes (009b02e0).

## Where things lie
| Folder | What |
|---|---|
| `kits/` | stages of all kits as handed over |
| `in/` | inputs, questions, header batches, joint headers, later rows, `LISTS_AHEAD` (list faults measured ahead at 7af61ff8a2) |
| `swarm/` | rules, plans, orders, state pages of the agents, answers of the coordinator (`yes/`), scripts, exe.out of the last kits (`exe/`) |
| `swarm/lane_tools/` | build lanes CB3 and CD2, gate folder |
| `archive_2026-12-30/` | everything else that stood only on the machine, as text bundles with an index and `unpack.py` |

Not saved on purpose: Fable.exe, PDBs, compilers, foreign packages, objects, caches (census, orphan cache), logs and measurement output, earlier drafts of rows that have landed. Setting up a machine again: `STATE_LOG.md`, part "Setting up again on a new machine", and `BRIEF_B2.md`.
