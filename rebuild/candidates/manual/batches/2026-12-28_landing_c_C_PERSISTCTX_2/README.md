# Landing c_C_PERSISTCTX_2 (2026-12-28): LF, kit C_PERSISTCTX_2 C_PERSISTCTX_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_PERSISTCTX_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009ba9d0: LEAFEQ PASS (58 bytes, 0 relocations, map 1 lines)
    leaf equality 009badd0: LEAFEQ PASS (60 bytes, 0 relocations, map 1 lines)
    leaf equality 009bb0d0: LEAFEQ PASS (50 bytes, 1 relocations, map 2 lines)
    leaf equality 009bb110: LEAFEQ PASS (2340 bytes, 163 relocations, map 1 lines)
    leaf equality 009bba40: LEAFEQ PASS (417 bytes, 19 relocations, map 1 lines)
    leaf equality 009bbcc0: LEAFEQ PASS (1106 bytes, 52 relocations, map 1 lines)
    leaf equality 009bc120: LEAFEQ PASS (1639 bytes, 97 relocations, map 1 lines)
    [step 7b] 21:22:25 +118s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 21:22:27 +120s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:22:43 +136s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:22:43 +136s
    [step end] 21:22:43 +136s
    steps (s): 0=15 0b=2 0e=0 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=1 4=16 4c=0 4d=0 4b=0 4w=1 4p=0 5=13 6=8 6b=47 7=0 7c=0 7d=4 7b=2 8=16 9=0 10=0 total=136
    KIT_C_PERSISTCTX_2_GATES_PASS
