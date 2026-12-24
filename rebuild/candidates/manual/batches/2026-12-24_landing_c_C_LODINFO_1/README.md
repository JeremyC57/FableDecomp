# Landing c_C_LODINFO_1 (2026-12-24): LF, kit C_LODINFO_1 C_LODINFO_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LODINFO_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 22:00:19 +130s
    SELECTION_CHANGE summary: 8 rows measured, 8 unchanged, 0 changed, 0 not measured
    leaf equality 00a24430: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 00a24520: LEAFEQ PASS (847 bytes, 42 relocations, map 3 lines)
    leaf equality 00a24a80: LEAFEQ PASS (580 bytes, 18 relocations, map 5 lines)
    leaf equality 00a256f0: LEAFEQ PASS (637 bytes, 19 relocations, map 4 lines)
    leaf equality 00a2b690: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 22:00:22 +133s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 22:00:23 +134s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:00:37 +148s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:00:37 +148s
    [step end] 22:00:37 +148s
    steps (s): 0=17 0b=6 0e=1 1=4 1e=1 1b=1 2=1 2b=3 3=1 3d=12 3b=3 4=16 4c=0 4d=0 4b=12 4w=0 4p=0 5=21 6=6 6b=22 7=0 7c=2 7d=3 7b=1 8=14 9=0 10=0 total=148
    KIT_C_LODINFO_1_GATES_PASS
