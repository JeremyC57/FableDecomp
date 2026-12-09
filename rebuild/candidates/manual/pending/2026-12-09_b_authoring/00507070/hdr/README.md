# 0x00507070 overlays (B12A run 17)
| header | opt-in | adds | evidence |
|---|---|---|---|
| engine/CWorldMap.h (A-area header; A's wfh4 claim done) | FABLE_RETAIL_CWORLDMAP_STATICMAPVISIBILITY | forward decl CStaticMapGenerationVisibiilityInfo + public `void BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo&)` | Ego_r 0x004DAF10 / FableWin 0x01C91A40 ?BuildStaticMapGenerationVisibilityInfo@CWorldMap@@QAEXAAVCStaticMapGenerationVisibiilityInfo@@@Z |
| engine/CArray.h | FABLE_RETAIL_CARRAY_COPY_CTOR_VISIBLE_NOINLINE | user-written copy ctor, visible body, __declspec(noinline) under _MSC_VER | retail calls 0x00514160 at the two CSeaBodyDesc copies, expands the vector<long> copies; PDB copy ctor attr 0x3 (PASS22 note); a4 1432v1432 |
| (B13B run 1, 2026-12-09) | FABLE_RETAIL_CARRAY_COPY_CTOR_VISIBLE_NOINLINE kept under the 2026-12-09 ruling (noinline allowed where evidenced: retail calls 0x00514160 out of line at both CSeaBodyDesc copies). The row also defines the repo's FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30 (not an overlay opt-in). |
