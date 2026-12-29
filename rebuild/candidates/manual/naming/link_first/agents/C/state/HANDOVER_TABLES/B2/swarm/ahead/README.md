# The pre-check of a kit without a build ("ahead")

Runs the unchanged `land_check.sh` as pre-check (LAND_PRE=1: files, policy, tables, tracker) on a kit that is only prepared: it compiles nothing. It gives the measured moves, so `EXPECTED_ADD.tsv` can be written before the build, and it shows most stops of the table steps. Written and used on the second builder machine on 29 December 2026 for 14 kits (results: `in/LISTS_AHEAD/PROPOSALS.md`). Control: the counts for C_NHEAD_3 were those of its real build.

**Install.** The scripts name their folder as `@S@`: put your scratch folder in, for example `sed -i "s#@S@#$S#g" *` in a copy at `$S/lanes/ahead`, then `mkdir log run o sel in fixin`. They expect the checkout at `/home/user/FableDecomp`, `$S/wine/env.sh`, `$S/census/cache` and the symbol cache of the builders. Not tried on another machine: read the first lines of each script before the first run.

**Once for each head** (about 1.2 GB of disk; the census cache has to be complete for the head):
1. `bash mktree.sh FULLSHA` : own sparse tree `t` (its own .git with the checkout's objects as alternates).
2. `python3 pairs0.py` : `P.pkl`, the census pairs of the head.
3. in `t`: `python3 tools/decomp_pipeline/naming_status.py --out $A/trk0 --dump-rec $A/base.json` : the tracker's record of the head.

**For each kit:** a line in `kits.txt` (kit, lane folder, folder of the trial objects), its input at `lanes/LANE/in/KIT` (src, tests, hdr, HAND.tsv and the other tables, rows.txt), then `bash two.sh KIT`:
- `sim.py` lets `respell_batch.assemble()` write the kit's tables from the input (every row counted as proven);
- `orph.py` finds names that lose their last address while rows outside still hold them;
- `pre.sh` runs `land_check.sh`; log `log/KIT.pre.txt`;
- `why.py` explains each UNEXPECTED / MISSING line; `fin.py` writes the exact EXPECTED_ADD lines, `log/KIT.fin.txt`.
Trial changes go into `fixin/KIT/` (laid over the input, the input stays as it is).

**Beside it:** `flags2.py` (`// Flags:` lines against the catalog), `sel.py` (strong to pick-any with the MAY list), `proof.py` (the builder's proof on trial objects: finds a lost section alignment), `outpairs.py` (landed rows outside a kit that still call the old name of one of its homes; it reads `wt_census`).

**What it does not see:** step 6b, class tables (step 6), links, tests, rows that join because a header gives them another text. A kit that waits for another kit is measured again on its real base.
