# Landing lf_LF11_CPRESET_5 (2026-12-20): LF, kit LF11_CPRESET_5 LF11_CPRESET_5

Prepared and gated by the agent (`pending/2026-12-20_lf11/LF11_CPRESET_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:57:00 +177s
    [step 7d] 09:57:01 +178s
    leaf equality 00403e40: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00416832: LEAFEQ PASS (170 bytes, 15 relocations, map 1 lines)
    leaf equality 0042e98f: LEAFEQ PASS (256 bytes, 19 relocations, map 1 lines)
    leaf equality 008ab230: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    [step 7b] 09:57:03 +180s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:57:03 +180s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:57:13 +190s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:57:13 +190s
    [step end] 09:57:13 +190s
    steps (s): 0=9 0b=2 0e=0 1=1 1e=1 1b=0 2=1 3=0 3d=1 3b=1 4=7 4b=0 4w=0 4p=0 5=7 6=0 6b=147 7=0 7c=1 7d=2 7b=0 8=10 9=0 10=0 total=190
    KIT_LF11_CPRESET_5_GATES_PASS
