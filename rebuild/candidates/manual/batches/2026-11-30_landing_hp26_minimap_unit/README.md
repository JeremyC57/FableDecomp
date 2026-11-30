# HP26 landing (2026-11-30): the MiniMap overrides and ctor; the witness501 slot reader adopted

The hand-back is in `pending/2026-11-30_hp26_handback/`, and rulings RHP26-1..4 are in BRIEF_NF_BATCH.md.
- 3 rows plus three add-only opt-ins. agree_pdb 31,985 -> 31,988.
- HP26's item 3 (the Damage / HTC drawers) was probed but not ported. It goes to HP27.
- `EXCLUDED.md` lists the large work files kept out of the repo copy.

## The unit (3 rows, each its own UNITS.tsv row)
- **0x0064E83F**, the CDrawMiniMap ctor, in NF517 K1's form. Its self, the stand-in `??0CDrawMiniMap@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z`,
  becomes the PDB ctor (vector-of-drawers form). It emits `??_7CDrawMiniMap@NPlayerGui@@6B@` with retail 0x0125A634's two slots.
- **0x00643DE5:** the stand-in `?ClearPrimitivesIfNecessary@CDrawMiniMap_Methods@@QAEXXZ` (F519-1) becomes
  `?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ`.
- **0x00644660** leaves its row-local model; its self was already the PDB name.
- Each row has a full Leaf line, and all three reach RELOCATION_MATCH on the first spelling, with the leaf raw-equal HEAD v new.
- **Headers:** add-only, 22 inserted lines and 0 removed (the coordinator checked the landed diff). Every name is in both Ego_r and
  FableWin.
  - engine/CDrawMiniMap.h `_HP26_VIRTUALS`: both overrides, inside `_TYPED_PASS26`.
  - engine/CMiniMapDisplay.h `_HP26_DECLS`: the ctor 0x0082A460 and ClearPrimitiveHandles 0x0082A1D0.
  - engine/CFadeInFadeOutBase.h `_HP26_CTOR`: the ctor 0x00436560.
- **HP26's gates:**
  - strict 2 HEADER_POLICY + 1 PASS -> 3 PASS; pk_all `--leaf` 0 NEQ in all three objects;
  - the `??_7` check with plants;
  - definer link 1 = 1 (the pre-existing `??0CFadeInFadeOutBase@@QAE@XZ` duplicate, now a HOLDS line), the control adds +1;
  - equiv_check over the 344-row closure: 0 differ on a per-entry HEAD mirror; with the token tree, every row that opens one of the
    headers flags.
- **Table:**
  - TABLE_CHANGES: replace `?Clear@MiniMapPrimitiveStorage@@QAEXXZ` with `?ClearPrimitiveHandles@CMiniMapDisplay@@QAEXXZ` at
    0x0082A1D0 (its only emitter is 0x00643DE5, in this unit); delete the `?v00@CDrawMiniMap` hand line.
  - HAND_TABLE_CHANGES: slot 0 -> 0x00643DE5 and slot 1 -> 0x00644660, both witnessed by 0x0064E83F.
- **T3:**
  - nf378 / 0x00643DE5 was pulled for the lander and closed after the tracker confirmed the move.
  - nf303 / 0x0082A1D0 is closed by hand (T3_CLOSED.tsv).

## The coordinator's checks
- **Holds cleared first:** HP26's claim set to done, its three locks released, and T3 nf378 pulled. No T3 line names 0x0064E83F or
  0x00644660 in columns 2 / 3.
- **Staleness:** orig/ (6 files) equals HEAD, and head/payload.json equals a fresh recheck.py payload.
- **0x00CBFB7D** (the includer HP26 explained by `__FILE__`): compiled at the real path before and after the headers landed. objeq
  SYMS_EQUAL / SECTIONS_EQUAL.
- **`??_7CDrawMiniMap@NPlayerGui@@6B@`:** only 0x0064E83F's object defines it, both in this unit's landed objects and in HP24's census.
  The table has one line for it.
- **Lander:** 3 landed, 0 held. Multi-target lines: 21 -> 21.
- **Tracker** against the post-NF519 base (31,985): 0x00643DE5 (split_unknown), 0x0064E83F and 0x0082A1D0 (split_fixable) move to
  agree_pdb, giving 31,988. 0x00644660 stays agree_pdb.
- **The slot reader (RHP26 adoption):**
  - the coordinator's own control on 0x0064DA8A / 0x008C74F0 / 0x004439C0 gives identical leaf pairs: 3 slot lines NOT_REPRODUCED with
    the old tool, REPRODUCED_SLOT with the new;
  - a planted wrong slot line (`?ClearPrimitives@CDrawBase` -> 0x00646567) reads NOT_REPRODUCED.
- **Re-witness with the slot reader** (the 3 rows plus 0x0082A1D0 and 0x0043B570):
  - the control reproduces 86 of 86, with both new slot lines REPRODUCED_SLOT;
  - the derive found 2 missing slot pairs, both from 0x0043B570's other vftables and older than this landing (R495_2_SLOTS.tsv):
    - `??_E?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` -> 0x0043CB60. Its self `??_GCTBaseSingletonNoDefaultAlloc@@UAEPAXI@Z`
      lacks the template argument.
    - `??_ECPlayerGui@@UAEPAXI@Z` -> 0x00444F20. Its self `?ScalarDeletingDestructor@CPlayerGui@@QAEPAXI@Z` is made up.
  - Stated before applying, and as observed: agree_pdb unchanged at 31,988; 0x0043CB60 agree_std -> split_fixable; 0x00444F20
    rtti_identified -> split_fixable. Both self respells are a new HOLDS line for the naming lane.
