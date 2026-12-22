# Landing pb1_PB1_HDRHOME_2 (2026-12-22): LF, kit PB1_HDRHOME_2 PB1_HDRHOME_2

Prepared and gated by the agent (`pending/2026-12-21_pb1/PB1_HDRHOME_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:04:22 +91s
    [step 7d] 06:04:23 +92s
    leaf equality 00411980: LEAFEQ PASS (37 bytes, 0 relocations, map 1 lines)
    leaf equality 0048c740: LEAFEQ PASS (36 bytes, 2 relocations, map 1 lines)
    leaf equality 00656197: LEAFEQ PASS (26 bytes, 1 relocations, map 2 lines)
    leaf equality 00941be0: LEAFEQ PASS (91 bytes, 2 relocations, map 1 lines)
    [step 7b] 06:04:28 +97s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:04:29 +98s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:04:40 +109s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:04:40 +109s
    [step end] 06:04:40 +109s
    steps (s): 0=10 0b=2 0e=1 1=3 1e=0 1b=0 2=1 3=1 3d=5 3b=4 4=13 4b=0 4w=0 4p=0 5=8 6=0 6b=42 7=0 7c=1 7d=5 7b=1 8=11 9=0 10=0 total=109
    KIT_PB1_HDRHOME_2_GATES_PASS
