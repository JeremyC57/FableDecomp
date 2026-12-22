# Landing gen_GEN_VSLOT_1 (2026-12-22): LF, kit GEN_VSLOT_1 GEN_VSLOT_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_VSLOT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00f25b30: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00f25e10: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00f26de0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00f26f30: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00f29d90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 04:53:53 +480s
    leaf equality 0085a680: LEAFEQ PASS (31 bytes, 0 relocations, map 1 lines)
    [step 7b] 04:53:54 +481s
    owner link: 64 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=18; LNK2005 symbols or definers gained 0
    [step 8] 04:53:57 +484s
    moves 48 expected 48
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:54:08 +495s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:54:08 +495s
    [step end] 04:54:08 +495s
    steps (s): 0=10 0b=39 0e=1 1=4 1e=1 1b=0 2=2 3=1 3d=5 3b=55 4=84 4b=7 4w=0 4p=0 5=139 6=34 6b=41 7=0 7c=56 7d=1 7b=3 8=11 9=0 10=0 total=495
    KIT_GEN_VSLOT_1_GATES_PASS
