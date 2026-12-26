# Landing c_C_ALIGN_1 (2026-12-26): LF, kit C_ALIGN_1 C_ALIGN_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_ALIGN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004ea1f0: LEAFEQ PASS (26 bytes, 3 relocations, map 1 lines)
    leaf equality 00477460: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004e27c4: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004e27e0: LEAFEQ_R1D SIZE_STRETCH_ACCEPT head align 16, new align 1: retail 0x004E27E0 mod 16 = 0 by chance: no filler byte before it; 10 starts of alignment 1 down to 0x004E26B6 and 10 up to 0x004E28F1 before any filler (10 on each side needed); section alignment in FableWin.pdb 1, in Ego_r.pdb 1; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d, measured)
    leaf equality 004e27e0: LEAFEQ PASS (41 bytes, 5 relocations, map 1 lines)
    leaf equality 004e281f: LEAFEQ PASS (44 bytes, 4 relocations, map 1 lines)
    leaf equality 004eba84: LEAFEQ PASS (44 bytes, 4 relocations, map 1 lines)
    [step 7b] 06:28:37 +100s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 06:28:38 +101s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:28:54 +117s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:28:54 +117s
    [step end] 06:28:54 +117s
    steps (s): 0=12 0b=3 0e=1 1=5 1e=0 1b=1 2=1 2b=2 3=1 3d=1 3b=1 4=9 4c=0 4d=0 4b=0 4w=1 4p=0 5=27 6=14 6b=14 7=0 7c=0 7d=6 7b=1 8=16 9=0 10=0 total=117
    KIT_C_ALIGN_1_GATES_PASS
