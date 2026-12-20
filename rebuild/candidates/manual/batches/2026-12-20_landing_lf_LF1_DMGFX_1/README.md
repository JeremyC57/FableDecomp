# Landing lf_LF1_DMGFX_1 (2026-12-20): LF, kit LF1_DMGFX_1 LF1_DMGFX_1

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_DMGFX_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 00:09:14 +249s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:09:14 +249s
    [step 7d] 00:09:15 +250s
    leaf equality 00661ee0: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 00838a30: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    leaf equality 008444a0: LEAFEQ PASS (242 bytes, 16 relocations, map 3 lines)
    [step 7b] 00:09:18 +253s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:09:19 +254s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:09:31 +266s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:09:31 +266s
    [step end] 00:09:32 +267s
    steps (s): 0=10 0b=3 0e=1 1=2 1e=1 1b=0 2=2 3=0 3d=27 3b=4 4=10 4b=78 4w=0 4p=0 5=5 6=0 6b=105 7=0 7c=1 7d=3 7b=1 8=12 9=0 10=1 total=267
    KIT_LF1_DMGFX_1_GATES_PASS
