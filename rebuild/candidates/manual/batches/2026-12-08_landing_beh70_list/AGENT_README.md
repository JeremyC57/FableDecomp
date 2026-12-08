# BEH70 run list (land_scripted, PRIORITY beh70): BEH69's NAME_FIXES 0x00792240 / 0x00668B60, two binder ports
| row | change | self |
|---|---|---|
| 0x0094CB40 CAIStateGroup_GameMaster::GetSeat | the row-local `CStlList<CThing*>` / `CListNode<T>` model and its `auto_inline(off)` destructor body removed; the local list is `std::list<CThingObject*>` from stlport/fable_containers.h with `FABLE_RETAIL_STLP_LIST` (size / front / pop_front) and `FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE` (`~_List_base` visible but out of line, as retail calls 0x00792240; `~list() { }` inlines to that call) | unchanged |
| 0x0080FAD0 CTCNymph::FrameUpdate | binder-only port (R-NFB11-3): the made-up local pointer class for `PTarget` is now a declaration-only specialization `CIntelligentPointer<CThingCreatureBase>` of the row's local template (ctor 0x00668B60 / operator= 0x00668B80 out of line); the targeting result is cast to `CThingCreatureBase*`; the `// Leaf:` line respelt from `FrameUpdate` to the mangled self `?FrameUpdate@CTCNymph@@UAEXXZ` (HEAD grades LEAF_MISMATCH under strict leaf; now RELOCATION_MATCH) | unchanged |

## Sources
- 0x00792240 (`??1?$_List_base@PAVCThingObject@@...`, its landed self since uBN): FableWin.pdb GetSeat 0x02BCE4A0 calls `??0` (1) / `??1` (4)
  `?$list@PAVCThingObject@@`, push_back / front / pop_front / size (2) of list<CThingObject*> (evidence/FW_GameMaster_GetSeat_calls.txt; Dinkumware,
  so the element type, not the STLport class split); the STLport `_List_base` spelling is EXTRA_RULES 2026-11-20 and already bound here by 0x0091B010.
- 0x00668B60 / 0x00668B80: Ego_r.pdb CTCNymph `PTarget` is `CIntelligentPointer<CThingCreatureBase>` (struct_layouts_egor.tsv); FableWin.pdb
  CTCNymph::FrameUpdate 0x02792840 calls `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z` and
  `??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z` (evidence/FW_CTCNymph_FrameUpdate_calls.txt), the selves of 0x00668B60 / 0x00668B80.

## Gates
- vland --recheck-landed, strict leaf, non-strict headers: both RELOCATION_MATCH + PASS, first try (logs/vland_new_nonstrict.log).
  Strict headers: both HEADER_POLICY **exactly as at HEAD** (identical SHARED_HEADER_AVAILABLE lists; logs/vland_{head,new}_strict.log): older local-model
  debt (DEBT.tsv). 0x0094CB40 moved onto a shared header but keeps its other local models; 0x0080FAD0 is binder-only. R-NFB11-3 for both.
- pk_all (leaf = self, --merge-anon --fold-eg; logs/pk.txt, evidence/pk_new_*.tsv):
  - 0x0094CB40: EQ 13 / NEQ 1 / NOADDR 45 (HEAD EQ 8 / NEQ 2 / NOADDR 22). The pick-any `~_List_base<CThingObject*>` reads **EQ at 0x00792240** (62 bytes),
    `list<CThingObject*>(const allocator&)` EQ at 0x007926C0. No new NEQ: the one NEQ (`??_G` of the local CIntelligentPointer<CThingObject> model at
    0x0065D7BA) is HEAD's. Gained copies are the STLport list members (EQ or NOADDR, none reachable NEQ); lost: the six CStlList members.
  - 0x0080FAD0: EQ 4 / NEQ 0 / NOADDR 11, as HEAD; gained the specialization's dtor / IsAlive (NOADDR), lost the made-up class's.
- vtgate2: GATE2 BAD, **byte-identical to HEAD's output** (evidence/vtgate2_head.txt v logs/vtgate2.txt): the rows' local CIntelligentPointer<CThing> /
  <CThingObject> vtable models (v00 / v01 slots), inherited debt (DEBT.tsv).
- land_check pre (no claim, against the worktree): PASS. Witness (witsim, compile-only): 0 rows with a missing pair, 0 add lines. The slot stage derives
  3 HP26 lines (`?v00@...` local-model spellings -> 0x004A9710 / 0x0065D7BA): **not proposed** (made-up slot names of the inherited vtable models, the same
  vtables HEAD's objects emit; evidence/SLOT_TABLE_CHANGES_derived_NOT_PROPOSED.tsv).
- Tracker (trksim2 with TABLE_CHANGES): 1 move, 0x00792240 split_unknown -> agree_std (EXPECTED_MOVES.tsv).
- Tests: HEAD's (unchanged; standalone).

## Tables (reloc_bindings lines deleted / respelt, for account B)
- TABLE_CHANGES: **1 delete** `??1?$CStlList@PAVCThing@@@@QAE@XZ 00792240` (witness 0094cb40); its pair under the PDB-layout spelling is already bound
  (witness 0091b010). No add.
- HAND_TABLE_CHANGES: **1 rewitness** `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z 00668b60` 0080fad0 -> 0078e820. The line cannot be deleted:
  four other landed rows (0x0078E820, 0x00793D20, 0x0096C2E0, 0x0091EB60) still call 0x00668B60 through that made-up global-scope spelling
  (NAME_FIXES.tsv). (0x0080F270 declares it but never calls it.) No line binds the made-up `??4` spelling 0x0080FAD0 emitted at HEAD.
- relabel / CATALOG_CHANGES / T3_PULL: none. T3 nf303's 0x00668B60 line stays open (the four rows above).
- Main-checkout drift at hand-back: both row sources, stlport/fable_containers.h, engine/CIntelligentPointer.h and the 00792240 / 00668b60 / 00668b80
  reloc_bindings lines are identical between the worktree and /home/user/FableDecomp.

## Not in this run
- RN69-4 (0x00743250 / 0x00743B10, the CHoverAnim ~_List_base / ~list pair): HELD, no second source (HELD.tsv, evidence in $A/held/hover/).
