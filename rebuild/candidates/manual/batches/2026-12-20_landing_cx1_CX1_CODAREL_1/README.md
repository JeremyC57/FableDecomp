# Landing cx1_CX1_CODAREL_1 (2026-12-20): LF, kit CX1_CODAREL_1 CX1_CODAREL_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODAREL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 1 candidate objects read (1 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 22:58:58 +268s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 22:58:58 +268s
    [step 7d] 22:58:58 +268s
    leaf equality 00c44170: LEAFEQ_DATA_ADDEND +0x4d ?gResourceManager@@3PAUCResourceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C LEAFEQ_DATA_ADDEND +0x63 ?gResourceManager@@3PAUCResourceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C LEAFEQ_DATA_ADDEND +0x80 ?gRegistrationContext@@3PAUCRegistrationContext@@A 0x0143BB70+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+24 = 0x0143BB70 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c44170: LEAFEQ PASS (182 bytes, 10 relocations, map 3 lines)
    [step 7b] 22:59:00 +270s
    owner link: 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:59:00 +270s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:59:13 +283s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:59:13 +283s
    [step end] 22:59:13 +283s
    steps (s): 0=12 0b=1 0e=0 1=3 1e=0 1b=1 2=1 3=0 3d=29 3b=4 4=4 4b=0 4w=0 4p=0 5=3 6=0 6b=210 7=0 7c=0 7d=2 7b=0 8=13 9=0 10=0 total=283
    KIT_CX1_CODAREL_1_GATES_PASS
