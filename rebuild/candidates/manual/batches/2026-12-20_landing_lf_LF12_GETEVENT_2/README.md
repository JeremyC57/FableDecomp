# Landing lf_LF12_GETEVENT_2 (2026-12-20): LF, kit LF12_GETEVENT_2 LF12_GETEVENT_2

Prepared and gated by the agent (`pending/2026-12-20_lf12/LF12_GETEVENT_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 12:06:18 +55s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 12:06:18 +55s
    [step 7d] 12:06:18 +55s
    leaf equality 008d0fb0: LEAFEQ PASS (383 bytes, 12 relocations, map 3 lines)
    leaf equality 008d47a0: LEAFEQ PASS (153 bytes, 2 relocations, map 1 lines)
    leaf equality 008d4840: LEAFEQ PASS (166 bytes, 3 relocations, map 1 lines)
    [step 7b] 12:06:21 +58s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:06:22 +59s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:06:31 +68s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:06:31 +68s
    [step end] 12:06:31 +68s
    steps (s): 0=9 0b=4 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=6 3b=3 4=8 4b=6 4w=0 4p=0 5=6 6=0 6b=9 7=0 7c=0 7d=3 7b=1 8=9 9=0 10=0 total=68
    KIT_LF12_GETEVENT_2_GATES_PASS
