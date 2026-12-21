# Landing lf_LF21_RTCLEAR_5 (2026-12-21): LF, kit LF21_RTCLEAR_5 LF21_RTCLEAR_5

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF21_RTCLEAR_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 05:50:49 +477s
    leaf equality 00623a40: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00739510: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 007560c0: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00769f70: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00776ef0: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 008832c0: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    [step 7b] 05:50:53 +481s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=12; LNK2005 symbols or definers gained 0
    [step 8] 05:50:53 +481s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:51:05 +493s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:51:05 +493s
    [step end] 05:51:05 +493s
    steps (s): 0=11 0b=5 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=7 3b=13 4=13 4b=0 4w=0 4p=0 5=25 6=0 6b=393 7=0 7c=4 7d=4 7b=0 8=12 9=0 10=0 total=493
    KIT_LF21_RTCLEAR_5_GATES_PASS
