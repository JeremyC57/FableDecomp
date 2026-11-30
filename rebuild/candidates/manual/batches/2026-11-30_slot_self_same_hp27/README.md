# HP27 SLOT_SELF_SAME (2026-11-30, RHP27-3): 1,842 vftable-slot binding lines whose symbol is already the target's self

- **Source:** HP27's bulk slot derive over 2,400 of the 3,551 rows that emit a `??_7` (witness501s, the adopted slot reader).
  - The file is SLOT_SELF_SAME.tsv. It is 453 KB, so it is not copied here; it is in the coordinator scratch
    (`pending/2026-11-30_hp27_handback/EXCLUDED.md`).
  - Each line binds a slot symbol to its retail target, witnessed by the emitting row.
- **Applied to `rebuild/oracles/reloc_bindings.tsv`:** 1,842 adds, misses 0; multi-target lines 21 -> 21.
- **The coordinator's checks, each stated before the run:**
  - **No compile:** every symbol equals its target's self_leaf in a fresh rec dump, 1,350 exactly and 492 through the `??_E` ->
    `??_G` fold. 0 others.
  - Target statuses: agree_pdb 1,770, agree_std 45, split_fixable 12, agree_descriptive 7, rtti_conflict 4, rtti_identified 3,
    agree_unverified 1.
  - 12 lines add the target's own self at a target that already has other spellings, which is not a new split.
  - **Tracker:** expected 0 status moves; observed 0, agree_pdb 31,996.
  - **One-set note** (`naming/status/ONE_PDB.tsv`): one-set agree_pdb rows without a binding witnessed by another row. Expected
    4,855 -> 4,499, because 356 targets gain an other-row witness. Observed 4,499.
  - **Control on ten emitters** (CONTROL_EMITTERS.txt, compiled compile-only with the slot reader): 123 of 123 table lines reproduce.
    100 come through a slot, exactly the 100 new lines these emitters witness, and 0 are NOT_REPRODUCED.
- **Not applied:** SLOT_OTHER (4,642 pairs, RHP25-5). In the sandbox, applying it would take agree_pdb 31,996 -> 30,477.
