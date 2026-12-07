# Landing DEF48 (2026-12-07): CSpecialEffectsStringMap's ctor and Transfer, the CTCInventoryStats ??_G as an Option S thin row

Two runs land (3 rows). The CSpecialEffectsDef `??_G` (sm_b) and the CActionParam `??_G` family (ap) are held.

| record | rows | kind |
|---|---|---|
| this (sa) | 0x00453888's self is respelt from the made-up `??0CStringOwner_00453888@@` to `??0CSpecialEffectsStringMap@@QAE@XZ` (FableWin, one PDB), the implicit ctor of the CSpecialEffectsDef.h class. 0x0045C8D3 `Transfer<CSpecialEffectsStringMap>` is ported onto CSpecialEffectsDef.h / CPersistContext.h / CPersistTraits.h; its `optimize("y", off)` pragma now covers only the Transfer body. 5 deletes: two of map()'s three binders, `??1CULongLongMap@@` and both `GFSerialiseMap*_ULongLong` binders. Each replacement spelling is already bound by another landed row | respell + port |
| `..._st` | 0x005D88FA (nf334): self `??_GCTCInventoryStats@@UAEPAXI@Z` (FableWin 0x021A895D, one PDB), as an Option S thin row that includes the ctor 0x005CD2A6 (ruling 1). T3 nf334 retired | respell |

## Rulings
1. **R48-1, accepted (the Option S convention, R53-1).**
   - A `??_G` is a COMDAT of the compiland that emits the vftable, the ctor's here. It is not a separate retail object.
   - So a thin row that includes its owner and fails a link with it is the Option S form, not an R52-1 failure. R52-1 is about distinct objects.
   - Against every other definer it links clean (`..._st/evidence/LINK_R52*.txt`).
   - The derived `??_ECTCInventoryStats@@UAEPAXI@Z` hand line is not landed, by `??_E` practice (`..._st/HAND_TABLE_CHANGES_skipped.tsv`).
2. **R48-2, not accepted as debt (yet).** Retail's `??_GCSpecialEffectsDef` at 0x00454647 is /Os with the implicit dtor expanded inline.
   - Owner R1 asks for the retail way where possible, so DEF49 tries further plain-C++ forms: declaration order, which members have
     non-trivial dtors, a declared vs implicit dtor, and inline_depth / auto_inline scopes.
   - It holds with a written model if none reproduces retail.
   - 0x00454629 / 0x00454647 / 0x0045C8C3 and the last map() binder wait on this (T3 nf303, keyed 0x00454629).
3. **R48-3, refused.** Binding the four CActionParam `??_G` PDB spellings would make 113 copies in 69 landed objects newly NEQ (R41-1).
   - Those objects are ported onto the shared headers first, in batches that keep every copy EQ, and only then are the spellings bound.
   - DEF48's census is kept in `held_ap/`.
4. **DESCRIPTIVE_NAMES, applied.** 0x0045C8D3's unchanged one-argument `??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@QAEXAAV..@Z`
   self is in no PDB set (the PDBs name only the named-argument form). It is listed in `rebuild/oracles/descriptive_names.tsv` with basis
   `style`, and now tracks as agree_descriptive.

## Coordinator checks
- No header change; T3 nf334 retired by exact content.
- land: 2 + 1, 0 held.
- pk: OK on both (0 NEQ).
- Witness: OK (sa: no table line has these rows as witness after the deletes; st: 1 of 1).
- Tracker: exactly 4 moves (`EXPECTED_MOVES_ALL_coordinator.tsv`).
  - 0x00453888 → agree_pdb.
  - 0x0045C95A → agree_pdb.
  - 0x005D88FA → agree_pdb.
  - 0x004533C5 split_pdb_multi → split_fixable: one made-up binder is left, witness 0x00454629.
  - 0x0045C8D3's descriptive line was written before the baseline, so the baseline already reads it as agree_descriptive.
- agree_pdb is now 34,051.

## Open (`PRIORITY def49`)
- R48-2 (0x00454629 / 0x00454647 / 0x0045C8C3).
- R48-3 (the CActionParam emitters).
- 0x0045C91D's made-up self (F48-3).
- 0x005BF77D.
- 0x00AD94F0.
- DEF45's NAME_FIXES.
- The CTCInventoryStats FrameUpdate / ConstructScreen ports.
- F42-1 / F42-2.
- nf308, campaign runs 4-5, the CWorld rows and 0x0057A28B.
