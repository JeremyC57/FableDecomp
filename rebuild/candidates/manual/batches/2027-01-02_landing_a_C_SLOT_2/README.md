# Landing a_C_SLOT_2 (2027-01-02): LF, kit C_SLOT_2 C_SLOT_2

Prepared and gated by the agent (`pending/2027-01-02_a/C_SLOT_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00e02930: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00ea7a60: LEAFEQ PASS (145 bytes, 6 relocations, map 1 lines)
    leaf equality 00ea7b00: LEAFEQ PASS (4 bytes, 0 relocations, map 1 lines)
    leaf equality 00ea7b20: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00ef3e20: LEAFEQ PASS (145 bytes, 6 relocations, map 1 lines)
    leaf equality 00ef3ec0: LEAFEQ PASS (4 bytes, 0 relocations, map 1 lines)
    leaf equality 00ef3ee0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 11:06:49 +95s
    owner link: 14 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=10; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols or definers gained 0
    [step 8] 11:06:50 +96s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:07:00 +106s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:07:00 +106s
    [step end] 11:07:00 +106s
    steps (s): 0=10 0b=4 0e=0 1=16 1e=0 1b=1 2=1 2b=1 3=1 3d=1 3b=1 4=10 4c=0 4d=0 4b=0 4w=0 4p=0 5=20 6=20 6b=3 7=0 7c=0 7d=4 7b=1 8=10 9=0 10=0 total=106
    KIT_C_SLOT_2_GATES_PASS
