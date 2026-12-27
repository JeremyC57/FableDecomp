# Landing c_C_ACTPTR_2 (2026-12-27): LF, kit C_ACTPTR_2 C_ACTPTR_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_ACTPTR_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00715710: LEAFEQ PASS (468 bytes, 15 relocations, map 3 lines)
    leaf equality 007158f0: LEAFEQ PASS (372 bytes, 8 relocations, map 1 lines)
    leaf equality 00778d60: LEAFEQ PASS (127 bytes, 3 relocations, map 1 lines)
    leaf equality 00779d20: LEAFEQ PASS (239 bytes, 4 relocations, map 1 lines)
    leaf equality 0080c250: LEAFEQ PASS (127 bytes, 3 relocations, map 1 lines)
    leaf equality 0082d920: LEAFEQ PASS (153 bytes, 5 relocations, map 1 lines)
    leaf equality 00833800: LEAFEQ PASS (197 bytes, 6 relocations, map 1 lines)
    [step 7b] 19:27:22 +122s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:27:23 +123s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:27:34 +134s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:27:34 +134s
    [step end] 19:27:34 +134s
    steps (s): 0=11 0b=4 0e=1 1=3 1e=0 1b=1 2=1 2b=1 3=1 3d=29 3b=1 4=10 4c=1 4d=0 4b=23 4w=0 4p=0 5=9 6=6 6b=16 7=0 7c=1 7d=3 7b=1 8=11 9=0 10=0 total=134
    KIT_C_ACTPTR_2_GATES_PASS
