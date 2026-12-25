# Landing c_C_UITABLES_3 (2026-12-25): LF, kit C_UITABLES_3 C_UITABLES_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_UITABLES_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00656c77: LEAFEQ PASS (51 bytes, 3 relocations, map 1 lines)
    leaf equality 00656caa: LEAFEQ PASS (86 bytes, 3 relocations, map 1 lines)
    leaf equality 006579b0: LEAFEQ PASS (39 bytes, 2 relocations, map 2 lines)
    leaf equality 00658020: LEAFEQ PASS (536 bytes, 11 relocations, map 3 lines)
    leaf equality 00658240: LEAFEQ PASS (50 bytes, 3 relocations, map 2 lines)
    leaf equality 0055c560: LEAFEQ_DATA_ADDEND +0x12 ?g_mousePositionY@@3MA 0x013B8ADC+0 == ?GPosition@CMouseCursor@NUISystem@@1VC2DVector@@A 0x013B8AD8+4 = 0x013B8ADC ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 0055c560: LEAFEQ PASS (27 bytes, 3 relocations, map 3 lines)
    [step 7b] 10:00:05 +573s
    owner link: 96 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=25; LNK2005 symbols or definers gained 0
    [step 8] 10:00:09 +577s
    moves 76 expected 76
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:00:22 +590s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:00:22 +590s
    [step end] 10:00:22 +590s
    steps (s): 0=19 0b=16 0e=2 1=8 1e=1 1b=0 2=5 2b=4 3=1 3d=45 3b=33 4=63 4c=1 4d=0 4b=7 4w=0 4p=0 5=101 6=183 6b=52 7=0 7c=5 7d=27 7b=4 8=13 9=0 10=0 total=590
    KIT_C_UITABLES_3_GATES_PASS
