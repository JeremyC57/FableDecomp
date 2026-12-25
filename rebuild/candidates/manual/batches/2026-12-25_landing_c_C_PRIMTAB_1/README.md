# Landing c_C_PRIMTAB_1 (2026-12-25): LF, kit C_PRIMTAB_1 C_PRIMTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bddf30: LEAFEQ PASS (119 bytes, 1 relocations, map 1 lines)
    leaf equality 00bddfb0: LEAFEQ PASS (101 bytes, 4 relocations, map 3 lines)
    leaf equality 00bde390: LEAFEQ PASS (618 bytes, 18 relocations, map 1 lines)
    leaf equality 00bdf9e0: LEAFEQ PASS (38 bytes, 3 relocations, map 1 lines)
    leaf equality 00bdfa10: LEAFEQ PASS (38 bytes, 3 relocations, map 1 lines)
    leaf equality 00b91460: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00bbbba0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 09:10:58 +174s
    owner link: 32 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 09:10:59 +175s
    moves 20 expected 20
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:11:11 +187s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:11:11 +187s
    [step end] 09:11:11 +187s
    steps (s): 0=11 0b=5 0e=1 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=13 3b=11 4=22 4c=1 4d=0 4b=4 4w=0 4p=0 5=40 6=23 6b=22 7=0 7c=1 7d=9 7b=1 8=12 9=0 10=0 total=187
    KIT_C_PRIMTAB_1_GATES_PASS
