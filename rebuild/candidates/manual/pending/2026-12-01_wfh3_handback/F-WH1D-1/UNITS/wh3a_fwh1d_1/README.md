# Unit wh3a_fwh1d_1 = F-WH1D-1 (WH3A, workflow wfh3; HEAD 3cbf82b96b; tracker base = own sandbox base at HEAD, 0 differences from lwh2/post_trk)

One row, one unit, one probe. 0x00B33010 CEnginePrimitiveRenderer::Render (self unchanged, agree_pdb). It closes 0x00B32AD0
(CEnginePrimitiveRenderer::PreRenderLayer) and T3 nf297 line 412.

This is R520-2's header port, as RWH2F-1 ruled. It is not a row-local parameter retype. The row-local CEnginePrimitiveRenderer and
CEngineRendererBase models are deleted, and the row includes engine/CEnginePrimitiveRenderer.h.

## Row
**0x00B33010** `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z` (unchanged; rows/00b33010.cpp).

**Macros.** The row now defines these macros and includes engine/CEnginePrimitiveRenderer.h:
- `FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS` (existing opt-in);
- `FABLE_RETAIL_CENGINEPRIMITIVERENDERER` (existing);
- `_MEMBERS` (existing, as the item text names it);
- `_PRERENDERLAYER` (existing, NF68);
- `_RENDER` (new; see Headers).

The defines sit after the earlier engine includes. The preprocessed TU was checked before the probe (evidence/census/preprocessed_model.txt;
gcc cpp, overlay first): one
CEnginePrimitiveRenderer class with base CEnginePrimitiveRendererSharedData, `CArray<CEngineScene*> SceneList`,
`PreRenderLayer(EEngineRenderLayer)` and `virtual void Render(const CEngineComponentRenderParams&)`. Its SharedData has
CurrentOcclusionLayer, OcclusionEnable and OcclusionHierarchyEnable. No earlier header had fixed either model.

**Member respells.** All are Ego_r.pdb names (struct_layouts_egor):
- `Scenes` becomes `SceneList` (+0x338).
- `LightIndexMode` becomes `CurrentOcclusionLayer` (+0x78, EEngineOcclusionLayer). The `(EEngineOcclusionLayer)` cast is gone.
- `ShadowsActive` becomes `OcclusionEnable` (+0xBD).
- `SelfShadowing` becomes `OcclusionHierarchyEnable` (+0xBE).

**PreRenderLayer.** `PreRenderLayer(params.RenderLayer)` now binds the header's `PreRenderLayer(EEngineRenderLayer)`, with no cast.
That emits `?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXW4EEngineRenderLayer@@@Z`, which is 0x00B32AD0's landed self.

**Test.** HEAD's test is kept. It is self-contained and not edited, so the run has no tests/ dir.

**Records.**
- SELF_SYMBOLS.tsv has a header only: the self is unchanged.
- The catalog is unchanged. CATALOG.tsv is header-only and there is no relabel.tsv: 0x00B32AD0's catalog label is already
  CEnginePrimitiveRenderer::PreRenderLayer.

**Names** (evidence/census/pdb_names.txt). All four declarations are in two PDB sets: Ego_r.pdb and FableWin.pdb (egor_pdb_names.tsv / fablewin_pdb_names.tsv). None of
them is in egod_carved_names.tsv.

| Symbol | Ego_r.pdb | FableWin.pdb |
|---|---|---|
| Render | 0x009D3980 | 0x02DA80D0 |
| RenderNonsortedPrimitives | 0x009D2A60 | 0x02DA8050 |
| PostRenderLayer | 0x009D31A0 | 0x02DA94A0 |
| PreRenderLayer(W4EEngineRenderLayer) | 0x009D35F0 | 0x02DA92D0 |

## Headers (HEADERS/, HEADERS_wh3a_fwh1d_1.diff against the CURRENT repo copy)
- **Base.** evidence/stale_cmp.txt shows the base cmp-equal to the repo at HEAD 3cbf82b96b, and the same for orig/ and the HEAD test.
  It was re-checked at hand-back, together with CEnginePrimitiveRendererSharedData.h, and everything was still equal. The rv/p1/new
  payload's source_cpp equals rows/00b33010.cpp.
- **engine/CEnginePrimitiveRenderer.h, new opt-in `FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER`.** The hunk is add-only: 10 added
  lines, 0 removed.
  - It sits inside the retail class, after the NF68 `_PRERENDERLAYER` block, in a public section.
  - It declares three PDB members, declarations only, with no layout change:
    - the CEngineComponent override `virtual void Render(const CEngineComponentRenderParams&)`;
    - `RenderNonsortedPrimitives()` (0x00B32610);
    - `PostRenderLayer()` (0x00B32230).
  - These were the only members the row needed that the header lacked. SceneList, PreRenderLayer and the SharedData fields come from
    existing opt-ins.
- **Macro name** (evidence/census/macro_name.txt). `FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER` occurs nowhere in rebuild/ or tools/
  outside candidates/manual.
- **Applies cleanly** (evidence/patch_dryrun.txt). `patch -p1 --dry-run` of HEADERS_wh3a_fwh1d_1.diff on a scratch copy of the current repo
  header gives rc 0. The `a/` / `b/` path labels match wfh2's diff.
- **pin_asserts** (evidence/pin_asserts.txt; repo tree v a copy of the overlay): pinned 0. The overlay is unchanged by the tool.
  Every assert in the header is already `_AT`.
- **No new header.** The RHP37-3 same-named-class census does not apply. No other header is edited; CEnginePrimitiveRendererSharedData.h
  is used through its existing `_RENDERSETTINGS` opt-in.

## Gates (evidence/)
**vland** (vland/; repo vland.py --recheck-landed on rv/p1; overlay on the new side only). This was probe 1 of 2, and it passed.
- Non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS. The test behaviour passes.
- Strict: HEAD HEADER_POLICY (SHARED_HEADER_AVAILABLE CEnginePrimitiveRenderer), new RELOCATION_MATCH PASS. The strict result is
  better, not just not worse; the last SHARED_HEADER warning is gone.

**objects** (objcmp/00b33010.txt, syms/nm_{head,new}.txt; the vland objects).
- Graded symbol: the same on both sides. The `// Leaf:` symbol is defined (T) in the new object.
- Leaf: raw-equal and masked-equal, 892 / 892.
- No DEF difference and no differing function body.
- UND: exactly one rename, `?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXJ@Z` -> `...QAEXW4EEngineRenderLayer@@@Z`. The llvm-nm
  tables differ in that one line only.
- No `??_7` / `??_G` / `??_E` / `??_R` symbol in either object (`vftables: []` in both grade_src JSONs), so no slot probe is needed.

**.drectve** (drectve.txt): EQUAL.

**pk_all** (pk/; repo pk_all `--leaf=<self> --tsv --merge-anon --fold-eg`, HEAD and new).
- The `# leaf` line names the self.
- The HEAD and new outputs are byte-identical: 7 pick-any copies, all NOADDR, leafref n, reach n.
- No NEQ, no copy gained, no reach-y copy, so no `--addrs` run.

**layout** (layout/; committed laymove.py r3, `--new-inc` = the overlay; spec.tsv; LAYMOVE.tsv; laymove.log). LAYMOVE.tsv has 9 lines
for the 9 spec lines. Every line has numeric offsets; there is no NO_FIELD and no NO_RECORD. Both dumps used the tool's
`fallback plain+force` mode (clang crashes on `-complete`).
- **CEnginePrimitiveRenderer:**
  - Scenes -> SceneList 824 = 824, SAME_OFFSET;
  - LightIndexMode -> CurrentOcclusionLayer 120 = 120, SAME_OFFSET;
  - ShadowsActive -> OcclusionEnable 189 = 189, SAME_OFFSET;
  - SelfShadowing -> OcclusionHierarchyEnable 190 = 190, SAME_OFFSET.
- **CEngineRendererBase -> CEnginePrimitiveRendererSharedData:** sizeof 616 = 616, SAME_OFFSET; the three members match at 120 / 189 / 190.
- **One sizeof DIFF:** row-local CEnginePrimitiveRenderer 0x344 (836) v engine 0x350 (848). This is a truncated view growing into the
  header class. NF531-2's three conditions, as written:
  - **"the header's size is asserted or retail-proven": met.** The header asserts 0x350 (`FABLE_STATIC_ASSERT_AT(65, ...)`). It is
    retail-proven twice:
    - CEngine::Initialise 0x00B26360 `new`s 0x350 bytes before the constructor call (the header's own comment; landed row).
    - The landed ctor 0x00B33B50 compiles on this same `_MEMBERS` model.
  - **"no touched member changes offset": met.** Every member line above is SAME_OFFSET.
  - **"no row depends on sizeof (new, copy, arrays)": met.** The class is reached only through `this`, the +0x268 component the override
    receives. The row has no object, array, `new`, copy or `sizeof` of it.
  - The leaf is raw-equal, and the object is byte-identical apart from the one respelled UND symbol.
- **Not met as RWH2F-2 had it: the PDB size does not equal the assert.** Ego_r's struct_layouts_egor record is 856 (0x358), not 848.
  - The 8 bytes are the two CArray members, 16 bytes each in Ego_r against retail STLport's 12: PrimitiveManagers (Ego_r 628..644 v
    retail 0x274..0x280) and SceneList (Ego_r 828 = 0x33C v retail 0x338).
  - Ego_r's +0x268 CEngineComponent and its PrimitiveManagers start (628 = 0x274) agree with retail.
  - So the retail size rests on the assert and the `new` operand, not on the PDB record. This matches the header's existing
    `_MEMBERS` model, which already lands with 0x00B33B50.
  - DEBT line; RULINGS_NEEDED RWH3A-1 asks for confirmation only (non-blocking) and states this difference.

**callee pairs** (callee/pairs.txt, grade_head.json, grade_new.json; witness501s grade_src, data references included).
- HEAD RELOCATION_MATCH 892 v new RELOCATION_MATCH 892, at the same 63 offsets.
- Differential: exactly 1 lost and 1 gained, the PreRenderLayer pair (target 0x00B32AD0). It matches EXPECT.
- Absolute: the gained pair is SELF_EQ (0x00B32AD0's self).
- The other callee pairs are unchanged, including PostRenderLayer -> 0x00B32230. Its self is still the HEAD stand-in
  `CEnginePrimitiveRenderer_Methods` (split_fixable, T3 nf378 context); that is not this unit's change.

**table** (table/derive.txt; TABLE_CHANGES.tsv; HAND_TABLE_CHANGES.tsv; apply_table_dry.txt).
- Of 15 lines witnessed by 00b33010, 14 reproduce. 1 does not: the J line.
- That line gets one `replace` to the W4 spelling, same target 00b32ad0, same witness 00b33010. The W4 pair had no table line
  before ("missing"), so this is not an NF517 duplicate.
- HAND is empty: the old spelling has no other emitter.
- apply_table --dry: replace 1, misses 0, multi-target 21 -> 21. HAND: 0 lines, misses 0, 21 -> 21.

**old- and new-spelling census** (census/old_new_spellings.txt).
- Text census over rebuild/src, rebuild/tests and rebuild/include: PreRenderLayer(long) is declared only by the 0x00B33010 row-local
  model. The 0x00B32AD0 test's `PreRenderLayer(long)` is on its own `struct Renderer`, which is another spelling.
- llvm-nm of the 21 HEAD-tree sample objects plus HEAD / new 0x00B33010: only HEAD 0x00B33010 emits the J form. 0x00B32AD0 defines
  (T) the W4 form.
- So the J table line is replaced, not rewitnessed (R522-6). No landed object emits CEngineRendererBase.
- New spelling (R508-2): the W4 form is already 0x00B32AD0's self and is declared by the NF68 opt-in. No header inline body binds it.

**includers** (includers/CEnginePrimitiveRenderer.h.txt, clos_all.txt; hclosure): 57 rows. 0x00B33010 reaches the header only in its new
source.

**equiv_check** (equiv/; gcc cpp, repo tree v overlay tree).
- Real tree: 0 / 57 rows differ.
- Token tree (`int HP31_TOKEN_1;` planted in the one edited header): 57 / 57 rows flag (60 lines with tests). There is no non-flagging
  row to explain.

**includer objeq sample** (includers/sample_objeq.txt; HEAD tree v overlay, objeq.sh): 21 / 21 SYMS_EQUAL SECTIONS_EQUAL.
- Sibling opt-in definers come first:
  - 0x00B32AD0 and 0x00B32300 (`_PRERENDERLAYER`);
  - 0x00B33B50 (`_MEMBERS`);
  - 0x00B328C0 (`_LOADNEWSCENE`);
  - 0x00B482A0 (`_SCENELIST`);
  - 0x00B32010 (`_PASS22_DRAWDISTANCE`);
  - 0x00B32F20 (`_ADDSTATICMESH` / `_STATICMESHMANAGER`);
  - 0x00B32E90 (`_ADDPRIMITIVE`);
  - 0x00B31EF0 and 0x00B23BC0 (non-retail branch opt-ins);
  - 0x00BF12A0.
- Then the retail-branch rows 0x00B26360, 0x00B38CB0, 0x00B9A4A0, 0x00BB3E80, 0x00BD71B0 and 0x00B9E950.
- Then the generated-default rows 0x00B32230, 0x00B32100, 0x00BFABA0 and 0x00B38D10 (indirect).

**definer link** (link/; EXPECT.txt written before the run).
- HEAD sources of 0x00B32AD0, 0x00B32610 and 0x00B32230, plus HEAD v new 0x00B33010: duplicates 0 -> 0, added 0.
- In the HEAD set, 0x00B33010's J reference is unresolved. In the new set it resolves to 0x00B32AD0's definition.
- Control (the new set + a planted second copy of the new object): added exactly 1,
  `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z`, as stated beforehand.

**name_gate** (ng/): FAIL(6) -> FAIL(3). These three items are gone:
- the PreRenderLayer pair (0x00B32AD0);
- SHARED_HEADER_AVAILABLE CEnginePrimitiveRenderer;
- LOCAL_CLASS CEngineRendererBase.

The 3 left are pre-existing RELOC_NAME catalog labels (0x01436E60, 0x00B847B0, 0x01436EA0), unchanged.

**hash-keyed lists** (hashlists.txt): 0 lines for 00b33010 in datum_witnesses / einit_anchors / einit_thunks.

**T3** (T3_PULL.tsv, T3_CLOSED.tsv; evidence/t3_grep.txt). The grep covers 0x00B33010 and all 23 relocation targets of the HEAD and new
objects (grade_src pairs), 0x-form and bare-hex, any column, case-blind.
- **close: nf297 412 (0x00B32AD0).** Answered: the binder now emits 0x00B32AD0's PDB self with no cast. The params side was done by wfh2.
- **pull_and_restore** (not answered by this unit):
  - nf301 476 (0x00A05840);
  - nf300 498 (column 2 0x00B84990; names 0x00B849F0);
  - nf378 3044 (column 2 0x00B32100; names 00b32230 bare).

**tracker** (trkdiff.txt; EXPECT.txt and EXPECTED_MOVES.tsv written first). naming_status runs as a patched sandbox copy whose git()
never runs git.
- Sandbox base v lwh2/post_trk: 0 changes (trk_base_v_lwh2.txt).
- Unit: exactly 1 MOVE, 0x00B32AD0 split_fixable -> agree_pdb (spellings 2 -> 1), as EXPECTED. 0 spelling-only changes. 0 NEW_SPLIT.
- agree_pdb 32,738 -> 32,739; split_fixable 3,720 -> 3,719.

**land_check** was not run: its stale stage calls git. The stale check was done by cmp instead (stale_cmp.txt). Hand-back screen by
hand: no oracle.tsv, no binaries, no file over 300 KB in evidence/ (236 KB in all), no byte dumps.

**head/payload.json** is recheck.py's HEAD payload at 3cbf82b96b. Its source_cpp / test_cpp equal orig/.

## Discharged (the lander may retire these lines)
- wfh2 wh2f_f568_4 DEBT.tsv, 0x00B33010:
  - "kept row-local views";
  - "kept stand-in spelling" (PreRenderLayer J);
  - "kept cast on a kept self-model member" ((EEngineOcclusionLayer)LightIndexMode).
- wfh2 "Not done (follow-up)": 0x00B32AD0 PreRenderLayer, and HEADER_QUEUE F-WH1D-1.
- T3 nf297 line 412.
- HOLDS: no HOLDS line names 0x00B33010 or 0x00B32AD0 (grep of the naming HOLDS / DEBT lists: none).

## Locks / landing
- Lock 00b33010 (WH3A) was taken at HEAD with the marker absent, and released at hand-back. 0x00B32AD0 is not edited and takes no lock.
- **Lands:**
  - rows/00b33010.cpp;
  - HEADERS_wh3a_fwh1d_1.diff (one header, add-only);
  - TABLE_CHANGES.tsv (1 replace);
  - T3 close nf297 412, plus pull_and_restore for 476 / 498 / 3044.
