# Landing b_B_TPLHOME_1 (2026-12-21): LF, kit B_TPLHOME_1 B_TPLHOME_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_TPLHOME_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:30:22 +654s
    rename equality 009fff90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00a32100: OBJEQ_RENAME PASS (1 map lines, 3 sections, 3 symbols)
    [step 7d] 01:30:24 +656s
    leaf equality 00913cc0: LEAFEQ PASS (150 bytes, 3 relocations, map 3 lines)
    leaf equality 009d2af0: LEAFEQ PASS (94 bytes, 1 relocations, map 1 lines)
    [step 7b] 01:30:26 +658s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:30:27 +659s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:30:41 +673s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:30:41 +673s
    [step end] 01:30:41 +673s
    steps (s): 0=11 0b=3 0e=0 1=4 1e=1 1b=0 2=1 3=1 3d=231 3b=5 4=10 4b=0 4w=0 4p=0 5=9 6=0 6b=377 7=0 7c=2 7d=2 7b=1 8=14 9=0 10=0 total=673
    KIT_B_TPLHOME_1_GATES_PASS
