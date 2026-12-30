# Landing c_C_NTEXT_2 (2026-12-30): LF, kit C_NTEXT_2 C_NTEXT_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_NTEXT_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00895a10: LEAFEQ PASS (128 bytes, 7 relocations, map 2 lines)
    leaf equality 0089b330: LEAFEQ PASS (91 bytes, 4 relocations, map 2 lines)
    leaf equality 008ba970: LEAFEQ PASS (138 bytes, 8 relocations, map 5 lines)
    leaf equality 008ed830: LEAFEQ PASS (27 bytes, 3 relocations, map 2 lines)
    leaf equality 00ae4ea0: LEAFEQ PASS (56 bytes, 0 relocations, map 1 lines)
    leaf equality 00ae4ee0: LEAFEQ PASS (52 bytes, 0 relocations, map 1 lines)
    leaf equality 00ae6c70: LEAFEQ PASS (219 bytes, 5 relocations, map 3 lines)
    [step 7b] 01:47:13 +544s
    owner link: 94 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:47:14 +545s
    moves 91 expected 91
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:47:26 +557s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:47:26 +557s
    [step end] 01:47:26 +557s
    steps (s): 0=24 0b=15 0e=2 1=17 1e=1 1b=1 2=3 2b=2 3=1 3d=97 3b=34 4=51 4c=1 4d=0 4b=58 4w=0 4p=0 5=101 6=3 6b=102 7=0 7c=5 7d=25 7b=1 8=12 9=0 10=0 total=557
    KIT_C_NTEXT_2_GATES_PASS
