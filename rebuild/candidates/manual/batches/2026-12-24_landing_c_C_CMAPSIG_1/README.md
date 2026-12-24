# Landing c_C_CMAPSIG_1 (2026-12-24): LF, kit C_CMAPSIG_1 C_CMAPSIG_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CMAPSIG_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account C) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0063a850: OBJEQ_RENAME PASS (2 map lines, 4 sections, 8 symbols)
    rename equality 00820080: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 06:48:03 +81s
    SELECTION_CHANGE summary: 7 rows measured, 7 unchanged, 0 changed, 0 not measured
    leaf equality 0081fb00: LEAFEQ PASS (442 bytes, 3 relocations, map 1 lines)
    leaf equality 0081fcc0: LEAFEQ PASS (500 bytes, 8 relocations, map 2 lines)
    leaf equality 0081fec0: LEAFEQ PASS (433 bytes, 11 relocations, map 2 lines)
    [step 7b] 06:48:05 +83s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:48:07 +85s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:48:22 +100s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:48:22 +100s
    [step end] 06:48:22 +100s
    steps (s): 0=11 0b=4 0e=1 1=2 1e=1 1b=0 2=1 2b=1 3=1 3d=6 3b=6 4=9 4c=1 4d=0 4b=0 4w=0 4p=0 5=22 6=0 6b=11 7=0 7c=3 7d=2 7b=2 8=15 9=0 10=0 total=100
    KIT_C_CMAPSIG_1_GATES_PASS
