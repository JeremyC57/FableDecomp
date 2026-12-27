# Landing c_C_HITPRIM_1 (2026-12-26): LF, kit C_HITPRIM_1 C_HITPRIM_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_HITPRIM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00815aa0: LEAFEQ PASS (256 bytes, 8 relocations, map 1 lines)
    leaf equality 00815ba0: LEAFEQ PASS (158 bytes, 4 relocations, map 3 lines)
    leaf equality 00815c40: LEAFEQ PASS (153 bytes, 4 relocations, map 3 lines)
    leaf equality 00815ce0: LEAFEQ PASS (409 bytes, 8 relocations, map 1 lines)
    leaf equality 00816000: LEAFEQ PASS (324 bytes, 21 relocations, map 1 lines)
    leaf equality 00816150: LEAFEQ PASS (406 bytes, 26 relocations, map 1 lines)
    leaf equality 00816410: LEAFEQ PASS (1174 bytes, 17 relocations, map 1 lines)
    [step 7b] 20:22:37 +182s
    owner link: 36 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 20:22:38 +183s
    moves 21 expected 21
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:22:55 +200s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 20:22:55 +200s
    [step end] 20:22:55 +200s
    steps (s): 0=12 0b=7 0e=1 1=4 1e=0 1b=1 2=1 2b=3 3=1 3d=25 3b=7 4=31 4c=0 4d=0 4b=4 4w=0 4p=0 5=45 6=9 6b=15 7=0 7c=2 7d=13 7b=1 8=17 9=0 10=0 total=200
    KIT_C_HITPRIM_1_GATES_PASS
