# Landing lf_LF20_SCOPEDPTR_1 (2026-12-21): LF, kit LF20_SCOPEDPTR_1 LF20_SCOPEDPTR_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF20_SCOPEDPTR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:14:06 +250s
    rename equality 0041732a: OBJEQ_RENAME PASS (1 map lines, 2 sections, 5 symbols)
    [step 7d] 01:14:07 +251s
    leaf equality 00417418: LEAFEQ PASS (217 bytes, 17 relocations, map 2 lines)
    leaf equality 004193a0: LEAFEQ PASS (23 bytes, 0 relocations, map 1 lines)
    leaf equality 0041940c: LEAFEQ PASS (23 bytes, 0 relocations, map 1 lines)
    [step 7b] 01:14:09 +253s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 01:14:09 +253s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:14:22 +266s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:14:22 +266s
    [step end] 01:14:22 +266s
    steps (s): 0=11 0b=2 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=112 3b=4 4=10 4b=0 4w=0 4p=0 5=9 6=1 6b=93 7=1 7c=1 7d=2 7b=0 8=13 9=0 10=0 total=266
    KIT_LF20_SCOPEDPTR_1_GATES_PASS
