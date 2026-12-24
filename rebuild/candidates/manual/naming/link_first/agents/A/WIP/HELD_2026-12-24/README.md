# Held on 2026-12-24, about 03:00 UTC: everything stands still until the owner restarts account A

The owner stopped the landing queue and all tasks of A. C_SCRIPTTAB_09 was in its last steps and was allowed to finish. Nothing starts after it.

**1. Kits that stood in the queue, read by A, not landed** (`QUEUE_HELD.tsv` = their queue lines, in order; their folders are committed under the paths in column 4):
C_RES_1 (69 rows), E1_CALLS_2 (79), C_MOVIEDTOR_1 (22), E2_GETSUBDEF_2 (26, repaired after its refusal), C_LHNET_2 (39), C_CHUNKEDFILE_2 (13), C_GUILDWILL_1 (3).

**2. Kits that are built, not read by A, not in the queue** (folders here):
- `E2_STHINGBODY_1` (80 rows, two opt-ins in engine/CScriptThing.h): pre-check passed. To do: ownlink.sh (gate step 7b), A's reading, then the queue. C_RESLOT_3 and C_STHINGDTOR_1 of account C wait for its header text.
- `E1_CALLS_3` (84 rows and one more line): built, strict check 89 of 89. The rest of finish.sh was stopped: pre-check, kit tests, 7b, README.
Not here, because it has to be built again on the landed kits: E2_GETDEF_1 (inputs in the rescue copy of ED2).

**3. Agents** ED1, ED2, NE4: resume notes RESUME.md in their rescue folders (agents/A/WIP/ED1, ED2, NE4), more in STATE_ED1.md and STATE_ED2.md. The worktree of ED1 (`$S/wt_gen`) still has the edits of E1_CALLS_3 in it; `keep/ED1/restore.sh` puts it back.

**4. How to go on** (only on the owner's word):
1. `rm $S/landq.end; cat $S/landq.held >> $S/landq.txt`, then start the runner: `cd /home/user/FableDecomp; nohup setsid bash $S/landq4.sh >> $S/landq.log 2>&1 < /dev/null &`. If the scratchpad is gone, `QUEUE_HELD.tsv` has the lines.
2. Arm both monitors (queue_watch.sh, c_watch.sh).
3. `bash $S/lfc/sync.sh`, read the coordination log, tell C that landing goes on, and read the kits that C has held back.
4. E2_STHINGBODY_1 first (point 2), then wake ED1 and ED2 if the owner wants them.
After C_RES_1 has landed: the pair 00bf8ce0 / 00bf6e20 leaves link_order_first.tsv. After E2_GETSUBDEF_2: 0x005AF64E goes back to C, ED2 builds E2_GETDEF_1.
