# Landing lf_LF20_GFSEROUT_1 (2026-12-21): LF, kit LF20_GFSEROUT_1 LF20_GFSEROUT_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF20_GFSEROUT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 01:43:07 +77s
    leaf equality 0046486f: LEAFEQ PASS (50 bytes, 2 relocations, map 1 lines)
    leaf equality 00465820: LEAFEQ PASS (50 bytes, 2 relocations, map 1 lines)
    leaf equality 00468ee2: LEAFEQ PASS (51 bytes, 2 relocations, map 2 lines)
    leaf equality 00469728: LEAFEQ PASS (50 bytes, 2 relocations, map 1 lines)
    leaf equality 00475dc7: LEAFEQ PASS (51 bytes, 2 relocations, map 3 lines)
    leaf equality 004e85dc: LEAFEQ PASS (50 bytes, 2 relocations, map 1 lines)
    [step 7b] 01:43:12 +82s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 01:43:13 +83s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:43:25 +95s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:43:25 +95s
    [step end] 01:43:25 +95s
    steps (s): 0=12 0b=3 0e=0 1=3 1e=1 1b=0 2=1 3=1 3d=5 3b=6 4=14 4b=0 4w=0 4p=0 5=13 6=0 6b=18 7=0 7c=0 7d=5 7b=1 8=12 9=0 10=0 total=95
    KIT_LF20_GFSEROUT_1_GATES_PASS
