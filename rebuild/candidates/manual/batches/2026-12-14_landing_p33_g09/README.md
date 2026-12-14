# Landing p33_g09 (2026-12-14): Codex pass 33 rows, kit g09

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g09/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    regrade 1 / 1 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    00ade080 retail_asm expected retail_asm OK
    engine/C3DBoundingBoxOBBSSE.h            vc71-hdr-asm       OK
    engine/C3DBoundingBoxOBBSSE.h            vc71-hdr-portable  OK
    test_C3DBoundingBoxOBBSSE.cpp            vc71-asm           PASS   test_C3DBoundingBoxOBBSSE asm: PASS (36864 vectors, 0 errors)
    test_C3DBoundingBoxOBBSSE.cpp            vc71-dual          PASS   test_C3DBoundingBoxOBBSSE asm+portable: PASS (36864 vectors, 0 errors)
    test_C3DBoundingBoxOBBSSE.cpp            vc71-portable      PASS   test_C3DBoundingBoxOBBSSE portable: PASS (36864 vectors, 0 errors)
    engine/C3DBoundingBoxOBBSSE.h            gxx-hdr            OK
    test_C3DBoundingBoxOBBSSE.cpp            gxx-portable       PASS   test_C3DBoundingBoxOBBSSE portable: PASS (36864 vectors, 0 errors)
    test_C3DBoundingBoxOBBSSE.cpp            gxx-m32-compile    SKIPPED   no 32-bit glibc headers on this host (the VC7.1 steps are the 32-bit build)
    TWIN_STEPS 8 FAILED 0
    pk_all EQ 2 NOADDR 19 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 1 row objects + 2 definers: rc=0 LNK2005/LNK1169 lines=0; definers alone: rc=0 LNK2005/LNK1169 lines=0; new LNK2005 symbols 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    P33_G09_GATES_PASS
