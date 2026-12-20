# Landing lf_LF17_RFTRAITS_1 (2026-12-20): LF, kit LF17_RFTRAITS_1 LF17_RFTRAITS_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF17_RFTRAITS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 19:58:07 +214s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 19:58:07 +214s
    [step 7d] 19:58:08 +215s
    leaf equality 00677810: LEAFEQ PASS (40 bytes, 2 relocations, map 1 lines)
    leaf equality 0067a520: LEAFEQ PASS (40 bytes, 2 relocations, map 1 lines)
    leaf equality 0067b820: LEAFEQ PASS (140 bytes, 6 relocations, map 2 lines)
    [step 7b] 19:58:10 +217s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 19:58:10 +217s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:58:22 +229s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:58:23 +230s
    [step end] 19:58:23 +230s
    steps (s): 0=11 0b=4 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=1 3b=2 4=9 4b=2 4w=0 4p=0 5=6 6=0 6b=173 7=0 7c=1 7d=2 7b=0 8=12 9=1 10=0 total=230
    KIT_LF17_RFTRAITS_1_GATES_PASS
