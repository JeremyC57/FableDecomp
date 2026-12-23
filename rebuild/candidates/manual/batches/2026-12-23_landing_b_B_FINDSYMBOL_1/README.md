# Landing b_B_FINDSYMBOL_1 (2026-12-23): LF, kit B_FINDSYMBOL_1 B_FINDSYMBOL_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_FINDSYMBOL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 07:04:17 +441s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:04:17 +441s
    rename equality 006fa4e0: OBJEQ_RENAME PASS (0 map lines, 57 sections, 113 symbols)
    [step 7d] 07:04:18 +442s
    leaf equality 00490be0: LEAFEQ PASS (1646 bytes, 123 relocations, map 1 lines)
    leaf equality 009e5170: LEAFEQ PASS (76 bytes, 2 relocations, map 1 lines)
    [step 7b] 07:04:20 +444s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 07:04:21 +445s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:04:34 +458s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:04:34 +458s
    [step end] 07:04:34 +458s
    steps (s): 0=17 0b=3 0e=1 1=3 1e=1 1b=0 2=1 2b=3 3=0 3d=1 3b=1 4=5 4c=1 4b=170 4w=0 4p=0 5=5 6=1 6b=228 7=0 7c=1 7d=2 7b=1 8=13 9=0 10=0 total=458
    KIT_B_FINDSYMBOL_1_GATES_PASS
