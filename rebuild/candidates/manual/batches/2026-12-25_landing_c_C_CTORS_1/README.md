# Landing c_C_CTORS_1 (2026-12-25): LF, kit C_CTORS_1 C_CTORS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CTORS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    HOME_CHANGE 008c5b30 NODUPLICATES -> ANY, as measured (home_change.py MAY list (A, 2026-12-24 19:00 UTC): FableWin.pdb takes it from combat_action_scorpion.obj number 55, right behind its first user (54, FinishAction of WaspQueenDeath) and before the ordinary functions of the class (61 to 63); expanded at 0x008C532C and 0x008C53D5)
    HOME_CHANGE 0090a760 NODUPLICATES -> ANY, as measured (home_change.py MAY list (A, 2026-12-24 19:00 UTC): FableWin.pdb takes it from combat_sequence_whisper.obj number 46, right behind its first user CCombatSequence_WillForcePush::OnCreate (45), while the Initialise of the class stands in creature_action_will.obj; expanded at 0x0090A58D)
    leaf equality 006f7e40: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 008b9150: LEAFEQ PASS (53 bytes, 2 relocations, map 1 lines)
    leaf equality 008b9190: LEAFEQ PASS (58 bytes, 2 relocations, map 1 lines)
    leaf equality 008c5b30: LEAFEQ PASS (63 bytes, 2 relocations, map 1 lines)
    leaf equality 0090a760: LEAFEQ PASS (63 bytes, 2 relocations, map 1 lines)
    [step 7b] 00:12:45 +82s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:12:46 +83s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:12:59 +96s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:13:00 +97s
    [step end] 00:13:00 +97s
    steps (s): 0=11 0b=3 0e=1 1=2 1e=0 1b=0 2=2 2b=1 3=1 3d=6 3b=1 4=9 4c=1 4d=0 4b=2 4w=0 4p=0 5=6 6=5 6b=26 7=0 7c=1 7d=3 7b=1 8=13 9=1 10=0 total=97
    KIT_C_CTORS_1_GATES_PASS
