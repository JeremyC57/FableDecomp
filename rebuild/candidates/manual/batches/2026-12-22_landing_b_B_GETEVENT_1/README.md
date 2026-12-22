# Landing b_B_GETEVENT_1 (2026-12-22): LF, kit B_GETEVENT_1 B_GETEVENT_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_GETEVENT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 05:22:50 +64s
    [step 7d] 05:22:51 +65s
    leaf equality 008d1130: LEAFEQ PASS (499 bytes, 18 relocations, map 3 lines)
    leaf equality 008d43c0: LEAFEQ PASS (48 bytes, 1 relocations, map 1 lines)
    leaf equality 008d48f0: LEAFEQ PASS (186 bytes, 4 relocations, map 1 lines)
    leaf equality 008d49b0: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    [step 7b] 05:22:56 +70s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:22:57 +71s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:23:09 +83s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:23:09 +83s
    [step end] 05:23:09 +83s
    steps (s): 0=11 0b=3 0e=0 1=3 1e=0 1b=1 2=1 3=1 3d=6 3b=3 4=13 4b=0 4w=0 4p=0 5=12 6=1 6b=8 7=0 7c=1 7d=5 7b=1 8=12 9=0 10=0 total=83
    KIT_B_GETEVENT_1_GATES_PASS
