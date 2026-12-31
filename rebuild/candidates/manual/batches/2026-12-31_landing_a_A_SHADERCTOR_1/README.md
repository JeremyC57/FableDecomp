# Landing a_A_SHADERCTOR_1 (2026-12-31): LF, kit A_SHADERCTOR_1 A_SHADERCTOR_1

Prepared and gated by the agent (`pending/2026-12-31_a/A_SHADERCTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:10:13 +53s
    rename equality 0098b860: OBJEQ_RENAME PASS (1 map lines, 25 sections, 31 symbols)
    [step 7d] 07:10:14 +54s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00a5d870: LEAFEQ PASS (51 bytes, 3 relocations, map 1 lines)
    leaf equality 00a5ebe0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 07:10:15 +55s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 07:10:16 +56s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:10:28 +68s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:10:28 +68s
    [step end] 07:10:28 +68s
    steps (s): 0=11 0b=1 0e=0 1=3 1e=0 1b=1 2=1 2b=2 3=1 3d=6 3b=1 4=9 4c=0 4d=0 4b=0 4w=1 4p=0 5=5 6=2 6b=9 7=0 7c=1 7d=1 7b=1 8=12 9=0 10=0 total=68
    KIT_A_SHADERCTOR_1_GATES_PASS
