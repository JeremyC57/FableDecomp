# Unit wh2f_f568_4 = F568-4 (WH2F, workflow wfh2; HEAD cce341f68e; tracker base = own sandbox base at HEAD, 0 differences from lwh1/post_trk)

One row, one unit. 0x00B33010 CEnginePrimitiveRenderer::Render (self unchanged, agree_pdb). This is the held wh1d_f568_4 unit returned with
RWH1D-2's step one done first.
- **Step one: the params port.** The row-local `CEngineComponentRenderParams` / `CCamera` view moves onto `engine/CEngineComponentRenderParams.h`.
  A new add-only opt-in `_RENDERLAYER` types `RenderLayer` as `EEngineRenderLayer`. The three `(EEngineRenderLayer)params.Layer` casts are gone.
- **Then the held port.** It is re-applied on the CURRENT headers. RWH1D-1, -3 and -4 are accepted (BRIEF_NF_BATCH wfh1 section).
- **Item scope note.** The task named the CEngineShadowRenderer.h and CEngineSubPrimitiveRenderer.h hunks. The held CEngineScene.h `_RENDERSCENE` hunk
  is re-applied too: the current CEngineScene.h has no RenderScene* declaration, and the row cannot compile without it.

## Row
- **0x00B33010** `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z` (unchanged; rows/00b33010.cpp).
  - **Step one (new in this unit).**
    - `#define FABLE_RETAIL_CENGINECOMPONENTRENDERPARAMS_RENDERLAYER` + `#include "engine/CEngineComponentRenderParams.h"`. The two row-local
      classes `CCamera` and `CEngineComponentRenderParams` are deleted.
    - The member names are now the PDB ones (struct_layouts_egor): `params.Camera->Flags & 1` -> `params.Params->SceneFilterFlags & 1`
      (CEngineComponentParams +0x78), `params.Layer` -> `params.RenderLayer` (EEngineRenderLayer), `params.Flags` -> `params.RenderLayerFlags`.
    - Every cast on a params member is gone. `RenderSceneShadowBuffer`, `RenderSceneAndCheckVisibility` and `RenderScene` take
      `params.RenderLayer` directly. `PreRenderLayer(params.RenderLayer)` converts the enum to the kept `long` parameter implicitly.
    - The `switch` keeps HEAD's integer case labels (no relabelling in this unit).
  - **Re-applied from wh1d_f568_4 (its rows text, unchanged).**
    - The capture block moves onto CRenderStateCaptureBlock.h CRenderStateScopedCaptureBlock (RWH1D-1).
    - 0x01436E60 is now NEngineInternal::GPShadowRenderer on CEngineShadowRenderer.h (`_MEMBERS` + `_PEEKSCENEDATA_DECL`).
    - 0x01436E74 is now NEngineInternal::GPSubPrimitiveRenderer on CEngineSubPrimitiveRenderer.h (`_ADD` + `_RENDERTYPE_PASS23` +
      `_GETCOUNT_CLEARTYPE`), with the ESubPrimitiveType enumerators.
    - CEngineScene now comes from CEngineScene.h (`_RENDERSCENE`).
  - **Kept, HEAD's text character for character (evidence/census/kept_models_cmp.txt).** The row-local CEnginePrimitiveRenderer and
    CEngineRendererBase, the `PreRenderLayer(long)` declaration and the `(EEngineOcclusionLayer)LightIndexMode` cast on a kept self-model
    member (DEBT.tsv; F-WH1D-1).
  - **Test.** HEAD's test is kept (not edited, so the run has no tests/ dir). Its behaviour reads PASS in both non-strict vland runs.
  - **Records.** SELF_SYMBOLS.tsv is header-only: the self is unchanged and self_symbols.tsv has no 00b33010 line. Catalog unchanged;
    relabel.tsv and CATALOG.tsv are empty.

## Headers (HEADERS/, HEADERS_wh2f_f568_4.diff against the CURRENT repo copies; bases cmp-equal to the repo at hand-back, evidence/stale_cmp.txt)
- **All four hunks are add-only.** The diff has 0 removed lines and 42 added.
- **engine/CEngineComponentRenderParams.h `FABLE_RETAIL_CENGINECOMPONENTRENDERPARAMS_RENDERLAYER` (new).**
  - Adds `#include "engine/CEnginePrimitiveEnums.h"` (where `EEngineRenderLayer` is defined) and an `#ifdef` / `#else` around the
    `RenderLayer` member: `EEngineRenderLayer` under the opt-in, HEAD's `long` otherwise.
  - Both are placed after the unpinned `FABLE_STATIC_ASSERT(sizeof(CEngineComponentParams) == 0x80)`, so no unpinned assert moves. The
    CEngineComponentRenderParams assert is already `_AT(32, ...)`.
- **engine/CEngineShadowRenderer.h `_PEEKSCENEDATA_DECL`, engine/CEngineSubPrimitiveRenderer.h `_GETCOUNT_CLEARTYPE` and engine/CEngineScene.h
  `_RENDERSCENE`.** These are the held unit's hunks. They applied to the current headers with `patch --dry-run` clean, and the result is
  cmp-equal to the held unit's full files (the bases are unchanged since 53ae959c97).
- **Macro names.** The four opt-in macro names occur nowhere in rebuild/ or tools/ outside candidates/manual (evidence/census/macros_rowfile.txt).
- **pin_asserts** (evidence/pin_asserts.txt; repo tree v overlay, all four headers): pinned 0. The headers are unchanged by the tool.
- **No new header**, so the RHP37-3 same-named-class census does not apply.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed on rv/p1; overlay on the new side only). This was the first probe; the row did not
  change after it.
  - Non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS.
  - Strict: HEADER_POLICY on both sides, not worse. The SHARED_HEADER_AVAILABLE warns drop 6 -> 1: CRenderStateManager,
    CEngineSubPrimitiveRenderer, CEngineScene, CCamera and CEngineComponentRenderParams leave, and CEnginePrimitiveRenderer is the kept view.
- **objects** (objcmp/00b33010.txt, syms/; the vland objects).
  - Graded symbol: the same on both sides.
  - Leaf: raw-equal and masked-equal, 892 / 892. The `// Leaf:` symbol is defined (T) in the new object.
  - DEF gained (pick-any): `??0` / `??1CRenderStateScopedCaptureBlock`, `?StartCaptureBlock@CRenderStateManager@@QAEXPAX@Z`,
    `?PeekRenderingTechnique@CEngineShadowRenderer@@...`. DEF lost (pick-any): `?OpenCaptureBlock@CRenderManagerCoreView@@QAEXXZ`.
  - UND: exactly the 8 respelled callees / datums.
  - The params port adds no symbol line. The camera-flags test is still `test BYTE PTR [eax+0x78],0x1`.
  - No `??_7` / `??_G` / `??_E` / `??_R` in either object (syms/vftables.txt), so no slot probe is needed.
- **.drectve** (drectve.txt): EQUAL.
- **pk_all** (pk/; repo pk_all `--leaf=<self> --tsv --merge-anon --fold-eg`, HEAD and new).
  - The `# leaf` line names the self.
  - No NEQ on either side. Every copy is pick-any NOADDR, leafref n, reach n (the four gained copies included), so they may land (R524-1).
  - No reach-y copy, so no `--addrs` run.
- **layout** (layout/; committed laymove.py r3, `--new-inc` = the overlay).
  - **Moved classes** (LAYMOVE_moved.tsv, 20 lines).
    - The held unit's 14 lines reproduce exactly. Its 4 pointer-only sizeof DIFFs are accepted under RWH1D-3.
    - **New in this unit:**
      - CEngineComponentRenderParams: sizeof 12 = 12; Camera -> Params 0 = 0, Layer -> RenderLayer 4 = 4, Flags -> RenderLayerFlags 8 = 8,
        all SAME_OFFSET.
      - CCamera.Flags 0x78 v CEngineComponentParams.SceneFilterFlags 0x78: SAME_OFFSET.
      - CCamera sizeof 0x79 v CEngineComponentParams 0x80: **DIFF**. The class is reached only through the pointer `params.Params`; the row
        has no object, array, new or sizeof of it. Retail 0x80 is asserted in the header and is 128 in struct_layouts_egor. NF531-2's
        conditions are met, the same ones RWH1D-3 accepted (RULINGS_NEEDED RWH2F-2 asks only for confirmation; non-blocking).
      - The field widens from HEAD's `unsigned char` to the PDB `unsigned long`. Leaf raw-equal is the proof that the bytes do not move.
  - **Kept self model** (LAYMOVE_kept.tsv): 5 / 5 SAME_OFFSET. CEnginePrimitiveRenderer sizeof 0x344, Scenes 0x338, LightIndexMode 0x78,
    ShadowsActive 0xBD, SelfShadowing 0xBE.
- **callee pairs** (callee/pairs.txt; witness501s grade_src, data references included).
  - HEAD RELOCATION_MATCH 892 v new RELOCATION_MATCH 892, at the same 63 offsets.
  - The differential is exactly 8 lost / 8 gained, identical to the held unit's: ClearList -> ClearType, GetListSize -> GetCount,
    GetRenderInfo -> PeekSceneData, RenderOcclusion -> RenderSceneShadowBuffer, RenderList -> RenderType, and three datums.
  - The params port adds no pair (as EXPECT stated).
  - Absolute: each gained callee is its target's self (SELF_EQ: GetCount, PeekSceneData, RenderSceneShadowBuffer, RenderType), except
    ClearType, whose target 0x00B847B0 has the T3 stand-in self (F-WH1D-2). The datums have no self; they are PDB data names already tabled
    under other witnesses.
- **table** (table/derive.txt; TABLE_CHANGES.tsv; HAND_TABLE_CHANGES.tsv; apply_table_dry.txt).
  - 8 of 19 lines witnessed by 00b33010 do not reproduce (= the held unit's).
  - Changes: 4 `replace` (same target, same witness) and 2 `delete` (RenderList 00b849f0, NF517 duplicate; g_pOcclusionRenderer 01436e60).
  - HAND: 2 `rewitness` (R522-6): `?g_pRenderStateManager@@3PAUCRenderManagerCoreView@@A` -> 00bad2e0 and
    `?g_pEngineSubPrimitiveRenderer@@3PAVCEngineSubPrimitiveRenderer@@A` -> 00bbddd0. Each witness's own grade_src at HEAD is
    RELOCATION_MATCH with that pair (callee/rewitness_grades.txt).
  - apply_table --dry: replace 4, delete 2, misses 0, multi-target 21 -> 21; HAND rewitness 2, misses 0, 21 -> 21.
- **old- and new-spelling census** (census/old_new_spellings.txt: type-scoped text census plus llvm-nm of the emitters' HEAD objects compiled
  at cce341f68e; census/old_spellings_src.txt is the first, broader source grep).
  - The five stand-in callee spellings and `g_pOcclusionRenderer` / `CEngineOcclusionRenderer` occur only in 0x00B33010 (and its
    self-contained test). The other RenderOcclusion files name RenderOcclusionBox, and no other ClearList file names
    CEngineSubPrimitiveRenderer.
  - The plain `RenderList` hits outside the row declare RenderList(CSubList&, int) / (CRetailEntryVector*, void*): other spellings. The HEAD
    0x00B849F0 object has no `?RenderList@CEngineSubPrimitiveRenderer@@QAEXJ_N@Z`.
  - The two datum spellings are still emitted (UND, llvm-nm of the HEAD objects): `g_pRenderStateManager` by 0x00BAD2E0 and 0x00BCB800,
    and `g_pEngineSubPrimitiveRenderer` by 0x00B9A4A0, 0x00BABF70, 0x00BB6AB0, 0x00BBA340, 0x00BBBF70, 0x00BBDDD0, 0x00BCC700 and 0x00BE0CD0.
    So they are rewitnessed, not deleted.
  - New spellings (R508-2): ClearType is declared by no other landed file. RenderSceneShadowBuffer, GPShadowRenderer, GPSubPrimitiveRenderer,
    PeekSceneData and RenderType are already used by other landed rows (file counts in the census).
  - **Gained pick-any copies v landed selves:** `??0` / `??1CRenderStateScopedCaptureBlock`, `StartCaptureBlock` and
    `PeekRenderingTechnique` appear in 0 landed `// Leaf:` lines, 0 self_symbols lines, 0 table lines and 0 base-rec `self_leaf` values. So
    no gained copy is another row's self (RHP38-1 / NF532-4 do not apply).
  - The params port drops no emitted spelling.
- **includers** (includers/<Header>.h.txt; hclosure): CEngineComponentRenderParams.h 9 rows, CEngineShadowRenderer.h 45,
  CEngineSubPrimitiveRenderer.h 25 and CEngineScene.h 60, so 103 distinct (clos_all). 0x00B33010 reaches the headers only in its new source.
- **equiv_check** (equiv/; gcc cpp, repo tree v overlay).
  - Real tree: 0 / 103 rows differ.
  - Token tree (a token planted in each of the four headers): 70 rows flag.
  - The other 33 are all CEngineScene.h closure rows where the header is NOT_INCLUDED under their own defines (equiv/noflag_why.txt,
    66 / 66 files). Every CEngineComponentRenderParams.h, CEngineShadowRenderer.h and CEngineSubPrimitiveRenderer.h includer flags.
- **includer objeq sample** (includers/sample_objeq.txt; HEAD tree v overlay, objeq.sh): 21 / 21 SYMS_EQUAL SECTIONS_EQUAL.
  - All 9 CEngineComponentRenderParams.h includers: 0x00B484B0, 0x00B4A700, 0x00B4D2C0, 0x00B53F60, 0x00B665E0 (the header's own
    chunk-2008 row), 0x00B6B0B0, 0x00B783F0, 0x00B8C830 (LOADSCENE_PASS30) and 0x00BEA110 (INTERPOLATIONINFO).
  - Plus the held unit's stratified 12 (sibling opt-in definers first): 0x00B38890, 0x00B9A4A0, 0x00B33B50, 0x00B84470, 0x00B847D0,
    0x00B328C0, 0x00B94BF0, 0x00B947E0, 0x00BA6240, 0x00B4FC10, 0x00BB3E80 and 0x00B26360.
- **definer link** (link/; EXPECT.txt written before the run).
  - The five callee rows (HEAD sources) + HEAD v new 0x00B33010: duplicates 0 -> 0, added 0.
  - Control (the new set + a planted second copy of the new object): added exactly 1,
    `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z`, as stated beforehand.
- **name_gate** (ng/): FAIL(26) -> FAIL(6), better than the held unit's FAIL(8). The 6 left:
  - the kept PreRenderLayer(long) pair (0x00B32AD0);
  - three RELOC_NAME catalog labels (0x01436E60, 0x00B847B0, 0x01436EA0);
  - SHARED_HEADER CEnginePrimitiveRenderer and LOCAL_CLASS CEngineRendererBase (the kept self model; F-WH1D-1).
- **hash-keyed lists** (hashlists.txt): 0 lines for 00b33010 in datum_witnesses / einit_anchors / einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv; evidence/t3_grep.txt = grep of 0x00B33010 and every relocation target, any column, case-blind,
  plus a bare-hex grep).
  - Six lines.
  - **close** (answered by this unit): nf303 671 / 673 / 677 (0x00B94060 / 0x00B38890 / 0x00B842B0).
  - **pull_and_restore:** nf297 412 (0x00B32AD0; column 3 names binder 0x00B33010, so the lander holds the row unless it is pulled), nf301 476
    (0x00A05840) and nf300 498 (0x00B84990).
  - nf297 412's stated obstacle, the long-typed params Layer, is removed by this unit. What is left is the kept PreRenderLayer(long)
    (RULINGS_NEEDED RWH2F-1).
- **tracker** (trkdiff.txt; EXPECT.txt and EXPECTED_MOVES.tsv written first; naming_status run as a patched sandbox copy whose git() never
  runs git).
  - Base v lwh1/post_trk: 0 changes (trk_base_v_lwh1.txt). agree_pdb 32,730 -> 32,734; 0 NEW_SPLIT.
  - Moves = EXPECTED_MOVES.tsv, all as EXPECTED: 0x00B38890 / 0x00B842B0 / 0x00B94060 / 0x01436E60 split_fixable -> agree_pdb;
    0x00B847B0 split_unknown -> split_fixable (2 = 2 spellings, stand-in -> PDB: a narrowing, R513-2, accepted as RWH1D-4).
  - Spelling-only: 0x00B849F0 3 -> 2. 0x00B32AD0 is unchanged.
- **land_check pre** (land_check_pre_rundir.txt): screen OK (no oracle.tsv, binaries, files over 400 KB or hex dumps). It stops at holds
  because the wfh2 claim is still `claimed`.
  - Not run further: its stale stage calls git. The stale check was done by cmp instead (stale_cmp.txt: orig/ and the four header bases
    equal the repo).
  - head/payload.json is equal to the held unit's HEAD payload, and recheck.py rebuilt it at cce341f68e.

## Not done (follow-up)
- **0x00B32AD0 PreRenderLayer.** The binder keeps `?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXJ@Z` on the kept row-local self model
  (R522-7). It closes with F-WH1D-1 (self onto engine/CEnginePrimitiveRenderer.h), or under ruling RWH2F-1. The params side of nf297 412
  is done.

## Locks / landing
- Lock 00b33010 (WH2F) was taken at HEAD with the marker absent, and released at hand-back.
- **Lands:** rows/00b33010.cpp, HEADERS_wh2f_f568_4.diff (four headers), TABLE_CHANGES.tsv (4 replace + 2 delete), HAND_TABLE_CHANGES.tsv
  (2 rewitness), SELF_SYMBOLS.tsv (unchanged self) and T3 closes (3).
