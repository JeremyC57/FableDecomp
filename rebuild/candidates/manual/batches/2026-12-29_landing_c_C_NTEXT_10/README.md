# Landing c_C_NTEXT_10 (2026-12-29): LF, kit C_NTEXT_10 C_NTEXT_10

Prepared and gated by the agent (`pending/2026-12-23_c/C_NTEXT_10/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00cb2820: LEAFEQ PASS (50 bytes, 4 relocations, map 1 lines)
    leaf equality 00cb2d90: LEAFEQ PASS (50 bytes, 4 relocations, map 1 lines)
    leaf equality 01224600: LEAFEQ PASS (21 bytes, 3 relocations, map 3 lines)
    leaf equality 01224830: LEAFEQ PASS (21 bytes, 3 relocations, map 4 lines)
    leaf equality 012248b0: LEAFEQ PASS (21 bytes, 3 relocations, map 3 lines)
    leaf equality 01215e50: LEAFEQ PASS (--eh: leaf 224 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 2 map lines used)
    leaf equality 01215ef0: LEAFEQ PASS (--eh: leaf 202 bytes, 2 tied and 0 named sections, 54 bytes, 25 relocations, 3 map lines used)
    [step 7b] 21:33:24 +839s
    owner link: 120 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 21:33:25 +840s
    moves 108 expected 108
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:33:39 +854s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:33:39 +854s
    [step end] 21:33:39 +854s
    steps (s): 0=21 0b=16 0e=3 1=22 1e=1 1b=1 2=4 2b=2 3=1 3d=160 3b=42 4=52 4c=1 4d=0 4b=245 4w=0 4p=0 5=136 6=9 6b=89 7=0 7c=13 7d=20 7b=1 8=14 9=0 10=0 total=854
    KIT_C_NTEXT_10_GATES_PASS
