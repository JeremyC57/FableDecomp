# Landing a_C_NCURE_14 (2026-12-31): LF, kit C_NCURE_14 C_NCURE_14

Prepared and gated by the agent (`pending/2026-12-31_a/C_NCURE_14/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0122a20a: LEAFEQ PASS (23 bytes, 3 relocations, map 1 lines)
    leaf equality 0122adb0: LEAFEQ PASS (17 bytes, 2 relocations, map 1 lines)
    leaf equality 01215020: LEAFEQ PASS (--eh: leaf 260 bytes, 2 tied and 0 named sections, 57 bytes, 22 relocations, 2 map lines used)
    leaf equality 01215220: LEAFEQ PASS (--eh: leaf 77 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 2 map lines used)
    leaf equality 012171e0: LEAFEQ PASS (--eh: leaf 501 bytes, 2 tied and 0 named sections, 92 bytes, 26 relocations, 2 map lines used)
    leaf equality 012171e8: LEAFEQ PASS (--eh: leaf 501 bytes, 2 tied and 0 named sections, 92 bytes, 26 relocations, 2 map lines used)
    leaf equality 012171f3: LEAFEQ PASS (--eh: leaf 501 bytes, 2 tied and 0 named sections, 92 bytes, 26 relocations, 2 map lines used)
    [step 7b] 09:38:29 +1599s
    owner link: 131 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=27; LNK2005 symbols or definers gained 0
    [step 8] 09:38:33 +1603s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:38:45 +1615s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 09:38:45 +1615s
    [step end] 09:38:45 +1615s
    steps (s): 0=15 0b=33 0e=4 1=27 1e=0 1b=0 2=5 2b=2 3=1 3d=38 3b=2 4=90 4c=1 4d=0 4b=518 4w=1 4p=0 5=183 6=105 6b=525 7=0 7c=1 7d=47 7b=4 8=12 9=0 10=0 total=1615
    KIT_C_NCURE_14_GATES_PASS
