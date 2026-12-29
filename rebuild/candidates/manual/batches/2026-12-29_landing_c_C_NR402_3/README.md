# Landing c_C_NR402_3 (2026-12-29): LF, kit C_NR402_3 C_NR402_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_NR402_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b76bc0: LEAFEQ PASS (1965 bytes, 78 relocations, map 7 lines)
    leaf equality 00bad2e0: LEAFEQ_DATA_ADDEND +0x4e ?g_renderStateDefault_01396dd0@@3KA 0x01396DD0+0 == ?D3DTextureUVModeTable@CRenderStateManager@@0PAKA 0x01396DC8+8 = 0x01396DD0 LEAFEQ_DATA_ADDEND +0xc1 ?g_renderStateDefault_01396dd0@@3KA 0x01396DD0+0 == ?D3DTextureUVModeTable@CRenderStateManager@@0PAKA 0x01396DC8+8 = 0x01396DD0 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00bad2e0: LEAFEQ PASS (908 bytes, 25 relocations, map 5 lines)
    leaf equality 00bb8090: LEAFEQ_DATA_ADDEND +0x34 ?g_renderStateDefault_01396f3c@@3KA 0x01396F3C+0 == ?D3DStencilOperationModeTable@CRenderStateManager@@0PAKA 0x01396F38+4 = 0x01396F3C LEAFEQ_DATA_ADDEND +0xa2 ?g_renderStateDefault_01396f3c@@3KA 0x01396F3C+0 == ?D3DStencilOperationModeTable@CRenderStateManager@@0PAKA 0x01396F38+4 = 0x01396F3C LEAFEQ_DATA_ADDEND +0x10e ?g_renderStateDefault_01396f3c@@3KA 0x01396F3C+0 == ?D3DStencilOperationModeTable@CRenderStateManager@@0PAKA 0x01396F38+4 = 0x01396F3C LEAFEQ_DATA_ADDEND +0x17a ?g_renderStateDefault_01396e34@@3KA 0x01396E34+0 == ?D3DStencilFuncModeTable@CRenderStateManager@@0PAKA 0x01396E18+28 = 0x01396E34 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00bb8090: LEAFEQ PASS (1407 bytes, 38 relocations, map 3 lines)
    leaf equality 00bcb800: LEAFEQ_DATA_ADDEND +0xf6 ?g_renderStateDefault_01396fb8@@3KA 0x01396FB8+0 == ?D3DPolyCullModeTable@CRenderStateManager@@0PAKA 0x01396FB0+8 = 0x01396FB8 LEAFEQ_DATA_ADDEND +0x20e ?g_renderStateDefault_01396dd0@@3KA 0x01396DD0+0 == ?D3DTextureUVModeTable@CRenderStateManager@@0PAKA 0x01396DC8+8 = 0x01396DD0 LEAFEQ_DATA_ADDEND +0x279 ?g_renderStateDefault_01396dd0@@3KA 0x01396DD0+0 == ?D3DTextureUVModeTable@CRenderStateManager@@0PAKA 0x01396DC8+8 = 0x01396DD0 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00bcb800: LEAFEQ PASS (1022 bytes, 38 relocations, map 5 lines)
    [step 7b] 20:22:54 +422s
    owner link: 54 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=22; LNK2005 symbols or definers gained 0
    [step 8] 20:22:55 +423s
    moves 43 expected 43
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:23:07 +435s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:23:07 +435s
    [step end] 20:23:07 +435s
    steps (s): 0=11 0b=20 0e=1 1=7 1e=0 1b=1 2=2 2b=3 3=1 3d=38 3b=21 4=81 4c=0 4d=0 4b=11 4w=0 4p=0 5=93 6=17 6b=83 7=0 7c=7 7d=22 7b=1 8=12 9=0 10=0 total=435
    KIT_C_NR402_3_GATES_PASS
