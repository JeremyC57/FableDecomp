# Landing c_C_SORTFAM_1 (2026-12-23): LF, kit C_SORTFAM_1 C_SORTFAM_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SORTFAM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a7f060: LEAFEQ PASS (58 bytes, 1 relocations, map 2 lines)
    leaf equality 00a81bc0: LEAFEQ PASS (103 bytes, 2 relocations, map 2 lines)
    leaf equality 00a81c50: LEAFEQ PASS (104 bytes, 2 relocations, map 3 lines)
    leaf equality 00a81cc0: LEAFEQ PASS (104 bytes, 2 relocations, map 3 lines)
    leaf equality 00a82820: LEAFEQ PASS (68 bytes, 1 relocations, map 2 lines)
    leaf equality 00a82870: LEAFEQ PASS (68 bytes, 1 relocations, map 2 lines)
    leaf equality 00a841f0: LEAFEQ PASS (115 bytes, 4 relocations, map 4 lines)
    [step 7b] 19:53:52 +341s
    owner link: 59 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:53:54 +343s
    moves 66 expected 66
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:54:14 +363s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:54:14 +363s
    [step end] 19:54:14 +363s
    steps (s): 0=11 0b=12 0e=0 1=11 1e=0 1b=1 2=4 2b=2 3=1 3d=40 3b=41 4=37 4c=1 4d=0 4b=0 4w=0 4p=0 5=90 6=1 6b=41 7=0 7c=1 7d=46 7b=2 8=20 9=0 10=0 total=363
    KIT_C_SORTFAM_1_GATES_PASS
