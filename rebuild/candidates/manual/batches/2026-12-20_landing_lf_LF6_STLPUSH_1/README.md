# Landing lf_LF6_STLPUSH_1 (2026-12-20): LF, kit LF6_STLPUSH_1 LF6_STLPUSH_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_STLPUSH_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 09:34:45 +2349s
    leaf equality 004ba550: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 004cc820: LEAFEQ PASS (45 bytes, 1 relocations, map 1 lines)
    leaf equality 00617230: LEAFEQ PASS (53 bytes, 1 relocations, map 1 lines)
    leaf equality 0067bcc0: LEAFEQ PASS (45 bytes, 1 relocations, map 1 lines)
    leaf equality 00711a10: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 0075f660: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    [step 7b] 09:34:48 +2352s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:34:49 +2353s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:34:58 +2362s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:34:58 +2362s
    [step end] 09:34:58 +2362s
    steps (s): 0=8 0b=3 0e=0 1=2 1e=1 1b=0 2=1 3=0 3d=170 3b=6 4=8 4b=0 4w=0 4p=0 5=12 6=0 6b=2136 7=0 7c=1 7d=3 7b=1 8=9 9=0 10=0 total=2362
    KIT_LF6_STLPUSH_1_GATES_PASS
