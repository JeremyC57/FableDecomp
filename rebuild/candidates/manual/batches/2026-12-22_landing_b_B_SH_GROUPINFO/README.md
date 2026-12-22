# Landing b_B_SH_GROUPINFO (2026-12-22): LF, kit B_SH_GROUPINFO B_SH_GROUPINFO

Prepared and gated by the agent (`pending/2026-12-20_b/B_SH_GROUPINFO/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0092c070: LEAFEQ PASS (493 bytes, 11 relocations, map 2 lines)
    leaf equality 00adac30: LEAFEQ PASS (62 bytes, 0 relocations, map 1 lines)
    leaf equality 00adba40: LEAFEQ PASS (518 bytes, 12 relocations, map 5 lines)
    leaf equality 00aeb060: LEAFEQ PASS (301 bytes, 6 relocations, map 1 lines)
    leaf equality 00aeb600: LEAFEQ PASS (202 bytes, 13 relocations, map 4 lines)
    leaf equality 00aeb6d0: LEAFEQ PASS (192 bytes, 13 relocations, map 4 lines)
    leaf equality 00aeb790: LEAFEQ PASS (171 bytes, 10 relocations, map 1 lines)
    [step 7b] 10:20:16 +179s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 10:20:17 +180s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:20:30 +193s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:20:30 +193s
    [step end] 10:20:30 +193s
    steps (s): 0=11 0b=4 0e=1 1=3 1e=1 1b=0 2=2 3=1 3d=23 3b=6 4=19 4b=0 4w=1 4p=0 5=22 6=4 6b=71 7=0 7c=1 7d=8 7b=1 8=13 9=0 10=0 total=193
    KIT_B_SH_GROUPINFO_GATES_PASS
