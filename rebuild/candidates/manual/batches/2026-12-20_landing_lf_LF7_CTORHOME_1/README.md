# Landing lf_LF7_CTORHOME_1 (2026-12-20): LF, kit LF7_CTORHOME_1 LF7_CTORHOME_1

Prepared and gated by the agent (`pending/2026-12-20_lf7/LF7_CTORHOME_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:12:25 +4293s
    rename equality 004ab170: OBJEQ_RENAME PASS (1 map lines, 7 sections, 90 symbols)
    [step 7d] 07:12:26 +4294s
    leaf equality 00cdd450: LEAFEQ PASS (80 bytes, 4 relocations, map 2 lines)
    leaf equality 00ce1110: LEAFEQ PASS (153 bytes, 6 relocations, map 2 lines)
    leaf equality 00ce1200: LEAFEQ PASS (48 bytes, 4 relocations, map 2 lines)
    [step 7b] 07:12:28 +4296s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 07:12:29 +4297s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:12:39 +4307s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:12:39 +4307s
    [step end] 07:12:39 +4307s
    steps (s): 0=9 0b=4 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=3 3b=1 4=7 4b=115 4w=0 4p=0 5=8 6=6 6b=4133 7=0 7c=1 7d=2 7b=1 8=10 9=0 10=0 total=4307
    KIT_LF7_CTORHOME_1_GATES_PASS
