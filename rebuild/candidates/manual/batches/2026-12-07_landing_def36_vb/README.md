# Landing DEF36 (2026-12-07): vb (`_Vector_base<long>` and vector<long>(n)), rt (six STL tree / map ctors), hc (NHeroInformationScreens::CBase ctor)

| record | rows | kind |
|---|---|---|
| this (vb) | 0x0050FA40 respelt `??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z` (R35-1 (a); a port: explicit instantiation on stlport/fable_containers.h, "(ICF)" comment corrected); 0x00D38F30 onto the same header with the decl-only opt-in `FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY`, self FableWin's `??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z`; deletes the row-local one-argument template spelling at 0x0050FA40 | port |
| `..._def36_rt` | 0x005F895F / 0x005F8FBC / 0x005F9452 (EUISpellCategory) and 0x0057937C / 0x005795EC / 0x00579842 (EHeroAbility) `_Rb_tree_base` / `_Rb_tree` / `map` ctors as explicit instantiations on stlport/fable_map.h (no header change); deletes the two made-up `?ListNode_AllocateNode_*` lines | port |
| `..._def36_hc` | 0x0066E734 `??0CBase@@QAE@XZ` -> `??0CBase@NHeroInformationScreens@@QAE@XZ` (Ego_r + FableWin) on the existing ORIGINAL_MEMBERS_PASS22 opt-in | port |

## Rulings
1. **R36-1:** T3 nf303's 0x0066E734 line was about that ctor's two made-up binder spellings, which hc does not touch. The coordinator
   re-keyed it onto the two binders that emit them (the CTCInventoryClothing ctor 0x004E7CC3 and the CTCInventoryMap ctor 0x00606D20; old
   line in `..._hc/T3_REKEYED_from.tsv`), so it stays open where the work is and hc lands.
2. **R36-2:** rt lands without 0x005F3BCF. The two map rows stay split_fixable while the made-up `??0CSpellCategoryComponentMap` /
   `??0CAbilityComponentMap` binder lines remain, the same accepted split state as BEH41 uBK / BEH42 uBL. 0x005F3BCF and 0x0057832D come next.
3. **vb DEBT.tsv accepted** (R35-1): the 0x00525D90 row-local copy and the 0x00F3E6B0 /Os scaffolding copy read NEQ at 0x0050FA40 only
   after the rename. Neither is referenced by its row's leaf or reachable from it. A census of 6,433 + 969 rows found 35 carriers, 33 of
   them identical to the new copy.

## Coordinator checks
Header base unchanged since the agent's worktree (1a7b94f6aa). land_check pre PASS x3; land 2 + 6 + 1, 0 held. pk 0 NEQ on all 9.
- **Relabels:** the agent's relabel.tsv files carried a header line that relabel_tab.py rejects. They were re-applied without it, after the
  land, and did not change the tracker.
- **Witness:** vb and rt each derived self bindings for their new selves' callers (1 + 4 `add` lines, applied:
  `DERIVED_TABLE_CHANGES_applied.tsv`). hc's control failed at first because the table's only hc-witnessed line,
  `??_7CBase@@6B@ -> 0x0123A3E0`, was a made-up vftable spelling the port no longer emits. 0x0123A3E0 already carries
  `??_7CBase@NHeroInformationScreens@@6B@` (witness 0x005B7049), so the coordinator deleted the line (`..._hc/HAND_TABLE_CHANGES_applied.tsv`).
  hc's witness then passed, ran alone.
- **Tracker:** exactly the 9 expected moves:
  - 0x0050FA40, 0x0057937C, 0x005795EC, 0x005F895F and 0x005F8FBC to agree_std;
  - 0x00579842 and 0x005F9452 to split_fixable;
  - 0x00D38F30 to agree_pdb;
  - 0x0123A3E0 split_fixable to agree_pdb, from the deleted vftable line.

  agree_pdb is now 33,748.

## Open (`PRIORITY def37`)
- 0x005F3BCF (DEF36's HELD plan) and 0x0057832D, retiring the made-up map / vector binder lines.
- 0x00525D90 onto the shared header.
- The 0x004CD9D0 "folded" comment.
- The two nf303 binders 0x004E7CC3 / 0x00606D20.
- Campaign runs 4-5.
- The CWorld rows wait for the BEH lane.
