# Landing a_C_SLOT_3 (2027-01-02): LF, kit C_SLOT_3 C_SLOT_3

Prepared and gated by the agent (`pending/2027-01-02_a/C_SLOT_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00aaeeb0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00aaeed0: LEAFEQ PASS (40 bytes, 3 relocations, map 1 lines)
    leaf equality 00ab0a10: LEAFEQ PASS (40 bytes, 3 relocations, map 1 lines)
    leaf equality 00abfb90: LEAFEQ PASS (23 bytes, 3 relocations, map 1 lines)
    leaf equality 00ac1900: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00bba240: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 11:16:42 +255s
    owner link: 39 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 11:16:44 +257s
    moves 35 expected 35
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 11:16:57 +270s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:16:57 +270s
    [step end] 11:16:57 +270s
    steps (s): 0=19 0b=24 0e=3 1=11 1e=0 1b=1 2=2 2b=2 3=2 3d=7 3b=2 4=30 4c=1 4d=0 4b=3 4w=0 4p=0 5=62 6=33 6b=38 7=0 7c=3 7d=11 7b=2 8=13 9=0 10=0 total=270
    KIT_C_SLOT_3_GATES_PASS
