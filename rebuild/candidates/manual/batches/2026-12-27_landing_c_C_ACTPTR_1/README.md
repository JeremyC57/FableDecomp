# Landing c_C_ACTPTR_1 (2026-12-27): LF, kit C_ACTPTR_1 C_ACTPTR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_ACTPTR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00905320: LEAFEQ PASS (4 bytes, 0 relocations, map 3 lines)
    leaf equality 00905360: LEAFEQ PASS (190 bytes, 10 relocations, map 1 lines)
    leaf equality 00905440: LEAFEQ PASS (48 bytes, 4 relocations, map 2 lines)
    leaf equality 00905470: LEAFEQ PASS (40 bytes, 3 relocations, map 2 lines)
    leaf equality 009054a0: LEAFEQ PASS (40 bytes, 3 relocations, map 2 lines)
    leaf equality 009054d0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0099a300: LEAFEQ PASS (7 bytes, 1 relocations, map 1 lines)
    [step 7b] 22:13:10 +620s
    owner link: 83 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=535; LNK2005 symbols or definers gained 0
    [step 8] 22:13:13 +623s
    moves 42 expected 42
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:13:25 +635s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:13:25 +635s
    [step end] 22:13:25 +635s
    steps (s): 0=11 0b=30 0e=2 1=20 1e=2 1b=0 2=3 2b=2 3=1 3d=16 3b=23 4=126 4c=1 4d=0 4b=6 4w=0 4p=0 5=133 6=86 6b=101 7=0 7c=3 7d=53 7b=3 8=12 9=0 10=0 total=635
    KIT_C_ACTPTR_1_GATES_PASS
