# runs/ie4 (DEF39 scopes 1-2): 0x0057832D's CBase vftable (F38-3 first half) and 0x005792BF list<CSliderAnimator> ctor -- READY (0x0057832D narrow, R37-2 / R38-1 form)

- The row-local one-slot `NHeroInformationScreens::CBase` becomes the shared engine/NHeroInformationScreens_CBase.h
  (`FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22`: both PDBs' four virtuals, CBase() out of line at 0x0066E734), and the
  row-local CTCInventoryExperience declares the three other CBase overrides (GetPlayerMode 0x0056E593, GetScreenType 0x0056E597,
  IsInventoryScreen 0x0057A260: Ego_r + FableWin, each the target's landed self). The emitted `??_7CTCInventoryExperience@@6BCBase@NHeroInformationScreens@@@`
  now has retail's four slots: vtmi OK (HEAD: 1 slot, RETAIL_LONGER BAD). evidence/VTMI_HEAD.txt / VTMI_NEW.txt.
- Leaf bytes and relocations unchanged: strict leaf RELOCATION_MATCH PASS; strict headers fail exactly as at HEAD (the same two
  SHARED_HEADER_AVAILABLE warnings, CEnginePrimitiveHandle / CTCInventoryExperience): no new failure. The shared CBase header is not flagged at
  either side.
- **0x005792BF** (28 bytes, DEF38's two DIFFERing attempts in HELD): self `?CircularListInitialize_005792bf@@YIPAPAXPAPAXPAX1@Z` (made up) ->
  `??0?$list@VCSliderAnimator@@V?$allocator@VCSliderAnimator@@@std@@@std@@QAE@ABV?$allocator@VCSliderAnimator@@@1@@Z` (std::, by template
  structure; in no PDB name set). Explicit instantiation on stlport/fable_containers.h with a new add-only per-TU opt-in
  `FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE` (the default _List_base(a) body, FABLE_FORCEINLINE: retail expands it into list(a) in a size
  TU). Strict RELOCATION_MATCH PASS (HEAD: strict-leaf LEAF_MISMATCH). relabel.tsv: `std::list<CSliderAnimator> list`.
- **0x0057832D Animators / AnimIt** are now their Ego_r.pdb types `std::list<CSliderAnimator>` / its iterator, the list ctor an explicit-
  specialization declaration: the made-up CAnimatorList / CAnimatorIterator models and the `??0CAnimatorList@@QAE@ABU?$CAllocator@VCSliderAnimator@@@@@Z`
  binder go. Leaf bytes and relocations otherwise unchanged.
- **Header (HEADERS/stlport/fable_containers.h + fable_containers.h.diff, 26 diff lines):** add-only: a new `#if defined(FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE)`
  branch wraps the existing `_List_base(const _Alloc&)` chain (its `#else` keeps the old text unchanged). In my set (fable_containers.h only
  inside new #ifdefs); not in BRIEF_BEH47's set. hdrcheck2 (evidence/HDRCHECK2.txt): default=same and all 255 pre-existing macros =same, the
  new macro DIFF. No landed file defines the macro (grep); preprocess compare of all 3,659 direct includers (rows and tests, evidence/PPINCLUDERS_all_counts.txt, the file list in PPINCLUDERS_all_files.txt):
  same x3659. The overlay base equals the repo's header.
- **TABLE_CHANGES.tsv:** three CBase slot adds (slots 1..3 of 0x0124F108, = the targets' selves), the CAnimatorList delete and the list-ctor add
  (= 0x005792BF's new self).
- Still open (F38-3 second half, HELD.tsv): the primary table keeps the narrow one-slot model and the made-up undefined `?v00@CTCInventoryExperience@@UAEXXZ`
  (relsym's one problem, HEAD too). Replacing it by a virtual dtor makes slot 0 `??_E` (vtmi slot OK) but emits a `??_G` COMDAT with a frame
  (`push ebp`, the TU's `optimize("y", off)` for the ctor's frame), NEQ against retail's frameless 0x0057A28B even with a trailing
  `#pragma optimize("", on)` (probe x/ie3): needs the full primary port (CTCInventoryExperience.h + NInventory_CTCInventoryBase.h `_VTABLE`).
- Gates: relsym 2 objects, 1 problem (the `v00`, HEAD too); pk_all no NEQ (0x0057832D gains EQ / NOADDR pick-any copies of the STLport list
  helpers, 0x005792BF likewise); ppcheck same x2; land_check pre PASS after the claim check.
- **EXPECTED_MOVES (trkrun):** 0x005792BF split_unknown -> agree_std.
