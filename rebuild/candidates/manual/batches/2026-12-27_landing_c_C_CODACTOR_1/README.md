# Landing c_C_CODACTOR_1 (2026-12-27): LF, kit C_CODACTOR_1 C_CODACTOR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CODACTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 4 rows measured, 2 unchanged, 2 changed, 0 not measured
    HOME_CHANGE 00c3cea0 NODUPLICATES -> ANY, as measured (GameCODA library records (EXTRA_RULES 2026-12-26): the library has the constructor written in the class body (??0CCodaEnvironment@@QAE@XZ in CodaContext.obj, selection 2, bytes equal over the whole length); on the MAY list)
    HOME_CHANGE 00c3d970 NODUPLICATES -> ANY, as measured (GameCODA library records (EXTRA_RULES 2026-12-26): the type record of the constructors is 0x103, compiler-generated (??0CCoda3DSource@@QAE@XZ in CodaContext.obj, selection 2, bytes equal over the whole length); on the MAY list)
    leaf equality 00c3cea0: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 00c3d970: LEAFEQ PASS (18 bytes, 2 relocations, map 3 lines)
    leaf equality 00c3db80: LEAFEQ PASS (335 bytes, 20 relocations, map 3 lines)
    leaf equality 01215000: LEAFEQ PASS (--eh: leaf 335 bytes, 2 tied and 0 named sections, 57 bytes, 25 relocations, 2 map lines used)
    [step 7b] 01:34:12 +94s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 01:34:13 +95s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:34:26 +108s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:34:26 +108s
    [step end] 01:34:26 +108s
    steps (s): 0=16 0b=4 0e=0 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=9 3b=2 4=5 4c=1 4d=0 4b=2 4w=0 4p=0 5=5 6=4 6b=33 7=0 7c=1 7d=2 7b=1 8=13 9=0 10=0 total=108
    KIT_C_CODACTOR_1_GATES_PASS
