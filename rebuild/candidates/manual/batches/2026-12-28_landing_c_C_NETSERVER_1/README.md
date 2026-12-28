# Landing c_C_NETSERVER_1 (2026-12-28): LF, kit C_NETSERVER_1 C_NETSERVER_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NETSERVER_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 09:24:46 +40s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:24:46 +40s
    [step 7d] 09:24:46 +40s
    SELECTION_CHANGE summary: 1 rows measured, 1 unchanged, 0 changed, 0 not measured
    leaf equality 00415e50: LEAFEQ_R1D SIZE_STRETCH_ACCEPT head align 16, new align 1: retail 0x00415E50 mod 16 = 0 by chance: no filler byte before it; at the edge of its source file: the functions beside it, 0x00415E17 and 0x00415E67, have alignment 1; 1 and 10 such starts before any filler; section alignment in FableWin.pdb 1, in Ego_r.pdb -; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 00415e50: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    [step 7b] 09:24:48 +42s
    owner link: 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:24:48 +42s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:25:00 +54s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:25:00 +54s
    [step end] 09:25:00 +54s
    steps (s): 0=17 0b=0 0e=1 1=3 1e=1 1b=0 2=1 2b=1 3=1 3d=1 3b=0 4=5 4c=1 4d=0 4b=0 4w=0 4p=0 5=3 6=1 6b=3 7=0 7c=0 7d=2 7b=0 8=12 9=0 10=0 total=54
    KIT_C_NETSERVER_1_GATES_PASS
