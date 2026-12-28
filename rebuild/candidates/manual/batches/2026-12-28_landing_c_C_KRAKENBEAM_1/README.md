# Landing c_C_KRAKENBEAM_1 (2026-12-28): LF, kit C_KRAKENBEAM_1 C_KRAKENBEAM_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_KRAKENBEAM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007fc710: LEAFEQ PASS (32 bytes, 3 relocations, map 5 lines)
    leaf equality 007fc730: LEAFEQ PASS (104 bytes, 12 relocations, map 5 lines)
    leaf equality 007fc7a0: LEAFEQ PASS (38 bytes, 3 relocations, map 5 lines)
    leaf equality 007fc7d0: LEAFEQ PASS (38 bytes, 3 relocations, map 5 lines)
    leaf equality 007fc800: LEAFEQ_R1E PAD_ACCEPT head align 1, new align 16: 10 bytes 0xCC from the end 0x007FC7F6 of 0x007FC7D0 to 0x007FC800, 9 behind it from 0x007FC817 to 0x007FC820; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 007fc800: LEAFEQ PASS (23 bytes, 2 relocations, map 1 lines)
    leaf equality 007fc820: LEAFEQ PASS (180 bytes, 16 relocations, map 5 lines)
    [step 7b] 11:18:06 +71s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=31; LNK2005 symbols or definers gained 0
    [step 8] 11:18:07 +72s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:18:20 +85s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:18:20 +85s
    [step end] 11:18:20 +85s
    steps (s): 0=12 0b=4 0e=1 1=3 1e=1 1b=0 2=1 2b=2 3=1 3d=1 3b=1 4=18 4c=1 4d=0 4b=0 4w=0 4p=0 5=11 6=0 6b=4 7=0 7c=1 7d=7 7b=1 8=13 9=0 10=0 total=85
    KIT_C_KRAKENBEAM_1_GATES_PASS
