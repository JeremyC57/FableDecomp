# Landing c_C_MODETAB_3 (2026-12-25): LF, kit C_MODETAB_3 C_MODETAB_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_MODETAB_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00740420: LEAFEQ PASS (42 bytes, 5 relocations, map 1 lines)
    leaf equality 00743fe0: LEAFEQ PASS (94 bytes, 6 relocations, map 1 lines)
    leaf equality 008d7c20: LEAFEQ_TEXT_SITE 008d7c20 +0x4c: ??_C@_00CNPNBAHC@?$AA@ -> ?NullChar@CCharString@@1DB, Fable.exe 0129aaf4 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH
    leaf equality 008d7c20: LEAFEQ PASS (116 bytes, 10 relocations, map 3 lines)
    leaf equality 008e3610: LEAFEQ PASS (40 bytes, 3 relocations, map 2 lines)
    leaf equality 008e37c0: LEAFEQ PASS (59 bytes, 6 relocations, map 1 lines)
    TEXT_SITE.tsv: 1 of 1 lines used
    [step 7b] 06:35:15 +108s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:35:16 +109s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:35:31 +124s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:35:31 +124s
    [step end] 06:35:31 +124s
    steps (s): 0=19 0b=1 0e=1 1=4 1e=0 1b=0 2=2 2b=2 3=1 3d=10 3b=5 4=12 4c=0 4d=0 4b=0 4w=1 4p=0 5=12 6=8 6b=23 7=0 7c=1 7d=5 7b=1 8=15 9=0 10=0 total=124
    KIT_C_MODETAB_3_GATES_PASS
