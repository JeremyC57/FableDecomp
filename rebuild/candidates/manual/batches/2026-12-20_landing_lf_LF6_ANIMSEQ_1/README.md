# Landing lf_LF6_ANIMSEQ_1 (2026-12-20): LF, kit LF6_ANIMSEQ_1 LF6_ANIMSEQ_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_ANIMSEQ_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:10:31 +337s
    rename equality 00a51190: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00a511a0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 03:10:32 +338s
    leaf equality 00a52ce0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 00a52d90: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 03:10:34 +340s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:10:35 +341s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:10:48 +354s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:10:48 +354s
    [step end] 03:10:48 +354s
    steps (s): 0=11 0b=2 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=17 3b=6 4=5 4b=0 4w=0 4p=0 5=9 6=0 6b=280 7=0 7c=1 7d=2 7b=1 8=13 9=0 10=0 total=354
    KIT_LF6_ANIMSEQ_1_GATES_PASS
