# Landing lf_LF1_DISPFADE_1 (2026-12-19): LF, kit LF1_DISPFADE_1 LF1_DISPFADE_1

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_DISPFADE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 23:27:03 +57s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:27:03 +57s
    rename equality 00488a80: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00488ab0: OBJEQ_RENAME PASS (1 map lines, 3 sections, 7 symbols)
    [step 7d] 23:27:05 +59s
    leaf equality 004349e0: LEAFEQ PASS (7 bytes, 0 relocations, map 1 lines)
    [step 7b] 23:27:05 +59s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:27:06 +60s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:27:17 +71s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:27:17 +71s
    [step end] 23:27:17 +71s
    steps (s): 0=11 0b=4 0e=0 1=3 1e=0 1b=1 2=1 3=1 3d=4 3b=2 4=9 4b=4 4w=0 4p=0 5=6 6=0 6b=11 7=0 7c=2 7d=0 7b=1 8=11 9=0 10=0 total=71
    KIT_LF1_DISPFADE_1_GATES_PASS
