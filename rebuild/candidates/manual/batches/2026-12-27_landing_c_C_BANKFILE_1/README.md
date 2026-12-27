# Landing c_C_BANKFILE_1 (2026-12-27): LF, kit C_BANKFILE_1 C_BANKFILE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_BANKFILE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a63420: LEAFEQ PASS (32 bytes, 1 relocations, map 1 lines)
    leaf equality 00a63440: LEAFEQ PASS (49 bytes, 2 relocations, map 1 lines)
    leaf equality 00a63630: LEAFEQ PASS (75 bytes, 6 relocations, map 1 lines)
    leaf equality 00a63680: LEAFEQ PASS (62 bytes, 6 relocations, map 1 lines)
    leaf equality 00a636c0: LEAFEQ PASS (203 bytes, 5 relocations, map 1 lines)
    leaf equality 00a63970: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a63b30: LEAFEQ PASS (83 bytes, 7 relocations, map 1 lines)
    [step 7b] 11:01:04 +335s
    owner link: 50 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 11:01:05 +336s
    moves 25 expected 25
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:01:16 +347s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:01:16 +347s
    [step end] 11:01:16 +347s
    steps (s): 0=13 0b=8 0e=1 1=8 1e=1 1b=0 2=2 2b=2 3=1 3d=56 3b=9 4=38 4c=1 4d=0 4b=48 4w=0 4p=0 5=61 6=32 6b=39 7=0 7c=3 7d=11 7b=1 8=11 9=0 10=0 total=347
    KIT_C_BANKFILE_1_GATES_PASS
