# Landing lf_LF12_EVTCTOR_1 (2026-12-20): LF, kit LF12_EVTCTOR_1 LF12_EVTCTOR_1

Prepared and gated by the agent (`pending/2026-12-20_lf12/LF12_EVTCTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 11:07:46 +177s
    [step 7d] 11:07:47 +178s
    leaf equality 00811190: LEAFEQ PASS (87 bytes, 2 relocations, map 2 lines)
    leaf equality 008111f0: LEAFEQ PASS (213 bytes, 10 relocations, map 2 lines)
    leaf equality 00811ec0: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    leaf equality 00811ef0: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    [step 7b] 11:07:49 +180s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 11:07:50 +181s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:08:00 +191s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:08:00 +191s
    [step end] 11:08:00 +191s
    steps (s): 0=13 0b=3 0e=1 1=3 1e=0 1b=0 2=1 3=1 3d=123 3b=1 4=8 4b=2 4w=0 4p=0 5=7 6=4 6b=9 7=0 7c=1 7d=2 7b=1 8=10 9=0 10=0 total=191
    KIT_LF12_EVTCTOR_1_GATES_PASS
