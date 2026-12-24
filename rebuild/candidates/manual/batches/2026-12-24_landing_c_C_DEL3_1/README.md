# Landing c_C_DEL3_1 (2026-12-24): LF, kit C_DEL3_1 C_DEL3_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_DEL3_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007b0800: LEAFEQ PASS (127 bytes, 7 relocations, map 1 lines)
    leaf equality 007b2700: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 007b2720: LEAFEQ PASS (51 bytes, 3 relocations, map 1 lines)
    leaf equality 007ddf90: LEAFEQ PASS (156 bytes, 7 relocations, map 4 lines)
    leaf equality 007de420: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 007fec60: LEAFEQ PASS (69 bytes, 4 relocations, map 1 lines)
    leaf equality 007fefa0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 20:19:52 +259s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:19:53 +260s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:20:05 +272s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:20:05 +272s
    [step end] 20:20:05 +272s
    steps (s): 0=37 0b=3 0e=1 1=7 1e=0 1b=1 2=2 2b=1 3=2 3d=29 3b=5 4=13 4c=1 4d=0 4b=0 4w=0 4p=0 5=24 6=19 6b=106 7=0 7c=1 7d=7 7b=1 8=12 9=0 10=0 total=272
    KIT_C_DEL3_1_GATES_PASS
