# Landing lf_LF8_COMPARE_E (2026-12-20): LF, kit LF8_COMPARE_E LF8_COMPARE_E

Prepared and gated by the agent (`pending/2026-12-20_lf8/LF8_COMPARE_E/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 05:32:43 +40s
    [step 7d] 05:32:43 +40s
    leaf equality 009c7ef0: LEAFEQ PASS (120 bytes, 1 relocations, map 2 lines)
    leaf equality 009e50c0: LEAFEQ PASS (95 bytes, 1 relocations, map 2 lines)
    leaf equality 00aee180: LEAFEQ PASS (86 bytes, 1 relocations, map 2 lines)
    leaf equality 00aee1e0: LEAFEQ PASS (86 bytes, 1 relocations, map 2 lines)
    [step 7b] 05:32:45 +42s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:32:46 +43s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:32:57 +54s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:32:57 +54s
    [step end] 05:32:57 +54s
    steps (s): 0=11 0b=2 0e=0 1=3 1e=0 1b=0 2=1 3=1 3d=1 3b=0 4=8 4b=0 4w=0 4p=0 5=8 6=0 6b=4 7=0 7c=0 7d=2 7b=1 8=11 9=0 10=0 total=54
    KIT_LF8_COMPARE_E_GATES_PASS
