# Landing lf_LF21_VECOVF_1 (2026-12-21): LF, kit LF21_VECOVF_1 LF21_VECOVF_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF21_VECOVF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:39:47 +657s
    [step 7d] 23:39:48 +658s
    leaf equality 0044be80: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00514f40: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 006422b0: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00765130: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    [step 7b] 23:39:52 +662s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:39:54 +664s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:40:15 +685s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:40:15 +685s
    [step end] 23:40:15 +685s
    steps (s): 0=14 0b=3 0e=0 1=8 1e=1 1b=1 2=1 3=1 3d=1 3b=2 4=6 4b=0 4w=0 4p=0 5=17 6=0 6b=602 7=0 7c=1 7d=4 7b=2 8=21 9=0 10=0 total=685
    KIT_LF21_VECOVF_1_GATES_PASS
