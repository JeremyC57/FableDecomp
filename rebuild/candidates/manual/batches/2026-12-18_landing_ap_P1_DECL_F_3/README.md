# Landing ap_P1_DECL_F_3 (2026-12-18): PLAN5, kit P1_DECL_F_3 P1_DECL_F_3

Prepared and gated by the agent (`pending/2026-12-18_autoport/P1_DECL_F_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 07:44:42 +35s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:44:42 +35s
    [step 7d] 07:44:43 +36s
    leaf equality 0069e2e0: LEAFEQ PASS (237 bytes, 9 relocations, map 4 lines)
    leaf equality 00c67c00: LEAFEQ PASS (854 bytes, 34 relocations, map 1 lines)
    leaf equality 00c68a50: LEAFEQ PASS (798 bytes, 32 relocations, map 1 lines)
    [step 7b] 07:44:44 +37s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:44:45 +38s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:44:54 +47s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:44:54 +47s
    [step end] 07:44:54 +47s
    steps (s): 0=9 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=0 3b=0 4=7 4b=0 4w=0 4p=0 5=6 6=0 6b=7 7=0 7c=1 7d=1 7b=1 8=9 9=0 10=0 total=47
    KIT_P1_DECL_F_3_GATES_PASS
