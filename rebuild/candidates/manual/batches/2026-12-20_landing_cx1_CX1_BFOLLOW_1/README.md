# Landing cx1_CX1_BFOLLOW_1 (2026-12-20): LF, kit CX1_BFOLLOW_1 CX1_BFOLLOW_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_BFOLLOW_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 01:41:12 +258s
    rename equality 008113c0: OBJEQ_RENAME PASS (1 map lines, 12 sections, 17 symbols)
    rename equality 009d6060: OBJEQ_RENAME PASS (1 map lines, 7 sections, 11 symbols)
    [step 7d] 01:41:13 +260s
    leaf equality 00461acd: LEAFEQ PASS (143 bytes, 2 relocations, map 2 lines)
    leaf equality 009d58d0: LEAFEQ PASS (152 bytes, 8 relocations, map 2 lines)
    leaf equality 009d6100: LEAFEQ PASS (235 bytes, 8 relocations, map 2 lines)
    [step 7b] 01:41:15 +262s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:41:16 +263s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:41:28 +275s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:41:28 +275s
    [step end] 01:41:28 +275s
    steps (s): 0=11 0b=3 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=209 3b=4 4=7 4b=0 4w=0 4p=0 5=10 6=2 6b=4 7=0 7c=2 7d=2 7b=1 8=12 9=0 10=0 total=275
    KIT_CX1_BFOLLOW_1_GATES_PASS
