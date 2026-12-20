# Landing b_B_STDAUX_1 (2026-12-20): LF, kit B_STDAUX_1 B_STDAUX_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_STDAUX_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:53:08 +498s
    rename equality 00a311b0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 23:53:09 +499s
    leaf equality 00a95c00: LEAFEQ PASS (115 bytes, 1 relocations, map 1 lines)
    leaf equality 00adcc80: LEAFEQ PASS (168 bytes, 4 relocations, map 2 lines)
    leaf equality 00b6c4c0: LEAFEQ PASS (259 bytes, 2 relocations, map 1 lines)
    [step 7b] 23:53:12 +502s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:53:12 +502s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:53:24 +514s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:53:24 +514s
    [step end] 23:53:24 +514s
    steps (s): 0=11 0b=2 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=179 3b=3 4=9 4b=0 4w=0 4p=0 5=9 6=0 6b=280 7=0 7c=1 7d=3 7b=0 8=12 9=0 10=0 total=514
    KIT_B_STDAUX_1_GATES_PASS
