# Landing c_C_LASTTABLES_2 (2026-12-28): LF, kit C_LASTTABLES_2 C_LASTTABLES_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_LASTTABLES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 19:59:52 +62s
    SELECTION_CHANGE 006f89f0 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ??0CCreatureAction_SummonerFlameSlice@@QAE@ABV0@@Z
    SELECTION_CHANGE summary: 3 rows measured, 2 unchanged, 1 changed, 0 not measured
    HOME_CHANGE 006f89f0 NODUPLICATES -> ANY, as measured (compiler-generated copy constructor: the class records of CCreatureAction_SummonerFlameSlice in the type streams of Ego_r.pdb (0x3C34F), FableWin.pdb and Ego_d.pdb (0x40FE3) list the method (const CCreatureAction_SummonerFlameSlice&) with the compiler-generated bit 0x100; the symbol stands in FableWin.pdb and Ego_d.pdb)
    leaf equality 00557340: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 00557350: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 006f89f0: LEAFEQ PASS (67 bytes, 6 relocations, map 3 lines)
    [step 7b] 19:59:54 +64s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 19:59:55 +65s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:00:07 +77s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:00:07 +77s
    [step end] 20:00:07 +77s
    steps (s): 0=14 0b=1 0e=1 1=2 1e=0 1b=0 2=2 2b=2 3=1 3d=5 3b=2 4=10 4c=0 4d=0 4b=0 4w=0 4p=0 5=4 6=6 6b=10 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=77
    KIT_C_LASTTABLES_2_GATES_PASS
