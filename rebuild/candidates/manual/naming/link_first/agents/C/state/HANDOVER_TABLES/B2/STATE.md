# B2: second builder machine of account C, resume page

Task and rules: `../README.md`. Brief of the two builders: `BRIEF_B2.md`. Session: its own machine (4 processors, 15 GB, no swap), branch `FullDecomp-B`.

| Step | State (2026-12-25) |
|---|---|
| Branch at FullDecomp-C b207bab4d3 | done |
| Lane (`rebuild_lane.sh`, LANE_OK, five rows) | running |
| Census fill | not started |
| Scripts missing in the repository | asked for at C's main session: CB3.env, uc_count.py, pre_tables.sh, copies_before.py, taken.py, unclaimed.py, shipkit.py, pairchk.py, newdef.py |
| Table tool proved on a small list | not started |

## Setting up again on a new machine
1. `../README.md` section 3. Then lay the older scripts under the newer ones: `PAUSE_2026-12-24/CB1/t`, `CB2/tools`, `CB3/{cb,n,s,e,t}.sh`; then `RESCUE/CB1/t`, `CB2/tools`, `CB3/tools`, `CB4`; then `HANDOVER_TABLES/CB3` and `helpers` on top.

## Kits
| Kit | Builder | State |
|---|---|---|
| C_CTCTAB_4 | D1 | inputs only |
| C_CTCTAB_2 | D2 | inputs only |
