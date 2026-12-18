# Landing cx_CX_D8_BufferedSampleList_1 (2026-12-18): PLAN6 Codex, kit CX_D8_BufferedSampleList_1 CX_D8_BufferedSampleList_1

Prepared and gated by the agent (`pending/2026-12-17_codex_plan5/CX_D8_BufferedSampleList_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c0f140: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c0f150: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c0fc00: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 16:32:51 +77s
    leaf equality 00c0f4e0: LEAFEQ PASS (76 bytes, 5 relocations, map 5 lines)
    leaf equality 01211180: LEAFEQ PASS (76 bytes, 5 relocations, map 5 lines)
    [step 7b] 16:32:52 +78s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 16:32:53 +79s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 16:33:02 +88s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:33:02 +88s
    [step end] 16:33:03 +88s
    steps (s): 0=8 0b=2 0e=1 1=2 1e=0 1b=0 2=1 3=1 3d=3 3b=5 4=5 4b=0 4w=0 4p=0 5=12 6=3 6b=33 7=0 7c=1 7d=1 7b=1 8=9 9=0 10=0 total=89
    KIT_CX_D8_BUFFEREDSAMPLELIST_1_GATES_PASS
