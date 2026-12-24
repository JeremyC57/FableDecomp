# Landing c_C_GUILDWILL_1 (2026-12-24): LF, kit C_GUILDWILL_1 C_GUILDWILL_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_GUILDWILL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account C) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:01:52 +125s
    [step 7d] 06:01:53 +126s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00d5dc50: LEAFEQ PASS (45 bytes, 2 relocations, map 1 lines)
    leaf equality 00d5e070: LEAFEQ PASS (67 bytes, 4 relocations, map 1 lines)
    leaf equality 00d61bb0: LEAFEQ PASS (75 bytes, 3 relocations, map 1 lines)
    [step 7b] 06:01:59 +132s
    owner link: 3 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 06:02:01 +134s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:02:43 +176s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:02:43 +176s
    [step end] 06:02:43 +176s
    steps (s): 0=32 0b=7 0e=1 1=7 1e=2 1b=0 2=3 2b=2 3=2 3d=2 3b=0 4=20 4c=2 4d=0 4b=5 4w=1 4p=0 5=22 6=6 6b=8 7=0 7c=1 7d=6 7b=2 8=42 9=0 10=0 total=176
    KIT_C_GUILDWILL_1_GATES_PASS
