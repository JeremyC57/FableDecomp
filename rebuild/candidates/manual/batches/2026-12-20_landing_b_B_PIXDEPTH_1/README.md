# Landing b_B_PIXDEPTH_1 (2026-12-20): LF, kit B_PIXDEPTH_1 B_PIXDEPTH_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_PIXDEPTH_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 27 candidate objects read (27 landed compiled, 0 not compilable), 2 define the self: 2 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 23:17:43 +63s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:17:43 +63s
    [step 7d] 23:17:44 +64s
    leaf equality 009e3800: LEAFEQ_DATA_ADDEND +0x8 ?g_pixFmtTable@@3PAUPixFmtEntry@@A 0x0129BA48+0 == ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40+8 = 0x0129BA48 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009e3800: LEAFEQ PASS (22 bytes, 1 relocations, map 1 lines)
    [step 7b] 23:17:45 +65s
    owner link: 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:17:46 +66s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:17:58 +78s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:17:59 +79s
    [step end] 23:17:59 +79s
    steps (s): 0=11 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=0 3b=1 4=4 4b=0 4w=0 4p=0 5=2 6=0 6b=39 7=0 7c=1 7d=1 7b=1 8=12 9=1 10=0 total=79
    KIT_B_PIXDEPTH_1_GATES_PASS
