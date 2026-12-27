# RESUME: account C, read this first

State of 2026-12-27, 07:16 UTC. **Work goes on (owner, new chat, 27 Dec: "continue work with 2 agents").** Lane checked: compilers, checksums, five rows equal.
New builders of this chat: CB1 = `ad37eb4469fdf3bd6` (C_SHOTTAB_1, C_HEROCOMBAT_1, C_CTCLIST_1), CB2 = `a1e671b2c7328614b` (C_AISTATE_2, C_AISTATE_5, C_PSCTAB_1 after C_BANK_CLASS_2 has landed). Both kits handed over are in A's queue. Watcher log_seen525 runs; next number 526.
The paragraphs below were written at the pause of 07:10; the rules and the kit table still hold.

State of 2026-12-27, 07:10 UTC. The owner asked to pause when the kits in hand finish, and then clears the chat. The working folder stays.

**You are account C**, branch `FullDecomp-C`, coordinating with account A (`FullDecomp`, lands the kits) through `docs/journal/2026-11/COORDINATION_LOG.md` and `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv`.

`S=/tmp/claude-0/s/912842151751/scratchpad` (fixed path, also when the new session names another scratchpad). Never edit /home/user/FableDecomp (old checkout); commit from `$S/wt_coord` with `bash $S/research/cpush.sh "subject"`.

## Do first
1. Read this file, then `$S/REFERENCE.md` (rules, paths, helper scripts, backlog; long, sections 2, 3 and 7). Where they differ, this file is newer.
2. `bash $S/research/sync.sh`, then read A's new entries since 73d5bd81e0 in the log. Check `git ls-remote -q origin refs/heads/FullDecomp-C`.
3. Look with ListAgents whether the old builders still exist. Do not count on it: start two fresh builders with the files below. **Wait for the owner's word before resuming work.**
4. Start the watcher for A's messages (command in REFERENCE.md section 3, next number log_seen525).

## Owner's orders in force
- Kits by family, with the open tables of the same family in them (27 Dec): `$S/lanes/FAMILY_KITS.md`. Two builders, readers paused.
- A lands. C never lands, never edits landed sources, rebuild/oracles or tools; proposals go to A under agents/C/for_a/.
- Report the table count in closing messages, in short plain language. Count now: **1,591 of 2,000 tables done, 2,130 of 2,661 rows** (`python3 $S/research/pe2/tcount.py`).
- No question to the owner is open.
- The owner allowed taking the 99 name lines out of two old record files; done, findings unchanged.

## Kits
| Kit | State |
|---|---|
| C_BANK_CLASS_2 (521 rows) | **handed to A** 27 Dec 07:09 (gate passed, stored under agents/C/kits). After landing: `bash $S/research/lcheck.sh C_BANK_CLASS_2`, tcount, claims line "done" |
| C_OPINIONVEC_1 (7 rows, 3 tables) | **handed to A** 27 Dec 07:09, to be shipped with SHIP_UNUSED_OK=1. The same after landing; then CB2's folders w_ and run_C_OPINIONVEC_1 can go |
| C_AISTATE_2 (68 rows) | claimed, not built; everything answered. Trial must be repeated (two header members went behind switches) |
| C_AISTATE_5 (81 rows) | claimed, not built; everything answered; see the census point of 0x00901750 below |
| C_PSCTAB_1 (31 rows) | claimed, not built; checks with all 31 rows open; build after C_BANK_CLASS_2 has landed |
| C_SHOTTAB_1 (100 rows, 14 tables) | claimed, not built; all 100 drafts equal in the trial; build, pre-check and README numbers missing |
| C_HEROCOMBAT_1 (54 rows, 11 tables) | claimed (00458b81 since 27 Dec too), drafted, not built; its trial (pretrial.sh) was never run |
| C_CTCLIST_1 (37 rows) | claimed, drafted, not built; five objects would hold a USED size-form copy of 0x004A9710: try the cure (optimize option set back at the end of the file) first; repeat the trial; one README sentence on the copies in 0x008039A0 is open |
| next families | CB2: E4_STATICS_2, E4_GUIDEF_1, remaining particle components, surface cache; CB1: rest of the hero stats |

In REFERENCE.md section 3 the kit table is older than this one: this one counts. Details per kit stand in the builders' handover files.

Each kit is read by the coordinator before its gate (method in REFERENCE.md section 3), then stored with store.sh, checked on origin, and handed to A by a log entry. store.sh stops C_OPINIONVEC_1-like kits at "OUTSIDE DIFFER": FORCE_STOP_READ=1 only after reading.

## Builders
- CB1: `$S/lanes/CB1/HANDOVER_SUMMARY.md`, `STATE.md`, `NOTES_LATER.md`, `UNCURED_COPIES.tsv`; builds in wt_cb1, gate tree wt_cb4_t.
- CB2: the same files under `$S/lanes/CB2/` (`UNCURED_COPIES_ADD.tsv`); builds in wt_cb2, gate tree wt_cb2_g; build runner q.sh.
- Common rules for a new builder: `$S/lanes/HANDOVER_RULES.md`, `BUILDER_BRIEF.md`, `BUILDER_BRIEF_2.md`, `FAMILY_KITS.md`. Builders send the stage sha and wait for the coordinator's reading before the gate. They never fetch, never ask A, never edit oracles.
- Readers' plans: `agents/C/plans/R2/R1..R5` in the repository; restart order R3, R2, R4, R1, R5.

## A's last answers
- vtgate2.py takes a table only when its first slot is a function (ba6652cbf4). MAY lines for 0x008FD8D7, 0x008FE5DD, 0x004D7A76 (16a49b395b).
- size_stretch.tsv has 0x008FE880, 0x008FFCF0, 0x00901750 (b3cb9f3238). A: 0x00901750 has **no line of its own** in reloc_audit.tsv, so our census cache must have read the row once before the gate of C_AISTATE_5, else step 7d stops with "HEAD none".

## Care
- Disk about 5.3 GB free; folders that must stay are named in REFERENCE.md section 3. After C_BANK_CLASS_2 has landed, section 8 of the CB1 handover lists folders that can go.
- The RESCUE backup keeps equal text only once: a draft that is not in its kit folder there can stand elsewhere in the repository with the same content. Until 27 Dec 07:12 it left out inc/engine headers and in.txt of the CB2 kits; corrected.
- agents/C/state/CB1_LISTS holds the row lists pt_*.lst of the three CB1 kits. k/C_CTCLIST_1/newrow.py stays only in the working folder, because it quotes machine code.
- Backup: `S=$S python3 $S/research/rescue.py`, look at what is deleted, then cpush. It now also saves the coordinator's scripts and notes. research/{rescue,handover,pause,shipkit}*.py hold a private search pattern and stay out of the repository.
- cpush.sh writes the commit trailer of the present session; compare it with the system reminder of the new one.
- Refused steps that nobody may do another way: a_ok.py; gated.sh C_NAVTAB_1; removal of stray `/hand_new.tsv`.
