# Landing ap_P1_HTHIN_2 (2026-12-18): PLAN5, kit P1_HTHIN_2 P1_HTHIN_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P1_HTHIN_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 11:41:41 +56s
    [step 7d] 11:41:42 +57s
    leaf equality 0075d580: LEAFEQ PASS (809 bytes, 31 relocations, map 1 lines)
    leaf equality 0057a43e: LEAFEQ PASS (41 bytes, 0 relocations, map 1 lines)
    leaf equality 0075cfe0: LEAFEQ PASS (101 bytes, 3 relocations, map 1 lines)
    leaf equality 00b2af50: LEAFEQ PASS (115 bytes, 0 relocations, map 1 lines)
    [step 7b] 11:41:45 +60s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 11:41:46 +61s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:41:55 +70s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:41:55 +70s
    [step end] 11:41:55 +70s
    steps (s): 0=9 0b=2 0e=0 1=1 1e=1 1b=0 2=1 3=0 3d=5 3b=1 4=12 4b=0 4w=0 4p=0 5=6 6=1 6b=17 7=0 7c=1 7d=3 7b=1 8=9 9=0 10=0 total=70
    KIT_P1_HTHIN_2_GATES_PASS
