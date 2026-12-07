# runs/tc: the 0x005BF9E3 and 0x005C29CE TUs (F40-1 / F41-1 / F41-2; R41-1's precondition for runs/vg)

Two rows; selves unchanged. Both are full ports onto shared headers, graded strict headers + strict leaf, RELOCATION_MATCH PASS. No header
change and no table change.

| row | was | now | pick-any copies (pk_all, new v HEAD) |
|---|---|---|---|
| 0x005BF9E3 `NInventory::CTCInventoryBase::InitialActivate` (Ego_r + FableWin) | narrow: row-local CCharString / CDefinitionManager / NInventory::CItem / CTCInventoryBase stand-ins; strict headers failed (HEADER_POLICY: CDefinitionManager, CGameDefinitionManager, CItem) | engine/NInventory_CTCInventoryBase.h PASS22 complete methods + SERIALISED_PASS27 (the OnSerialise 0x005BFD5E form), fable_string.h CCharString, CGameDefinitionManager.h; `~vector<NInventory::CItem>` / `~vector<CCharString>` explicit-specialization declarations | 4 EQ / 5 NOADDR (HEAD 2 EQ / 4 NEQ / 22 NOADDR). Both DeleteData copies are EQ at 0x005C281C / 0x005C1981, and no `~vector` copy is defined any more. The `??_G` of `vector<NInventory::CItem>` is symeq-identical to vg's leaf (11 instructions; HEAD 16) |
| 0x005C29CE `CCountedPointer<vector<NInventory::CItem> >::Reset` (FableWin) | row-local `std::allocator` / `std::vector` stand-ins (no dtor) | the shared NInventory::CItem + STLport vector (the vb DeleteData 0x005C281C form), `~vector` explicit specialization, `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` (retail's ReleaseData: Data zeroed before Info); `// Leaf:` now the full spelling (HEAD's prefix read LEAF_MISMATCH under strict leaf) | 2 EQ / 2 NOADDR (HEAD 2 NEQ / 1 NOADDR): ReleaseData EQ at 0x005C0511, DeleteData EQ at 0x005C281C. Gained: the `??_G` of `vector<NInventory::CItem>`, symeq-identical to vg's leaf |

- Leaf bytes are unchanged:
  - 0x005BF9E3: normalized against retail, 40 / 40 instructions.
  - 0x005C29CE: symeq-identical to the HEAD object's leaf.
- Tests are unchanged (standalone models), and the pass patterns are the registered ones.
- Gates (`evidence/`):
  - relsym: 0 problems.
  - pk: no new NEQ (`pk_new_*.tsv`).
  - No vftables.
  - ppcheck: same x2.
  - Tracker: 0 moves.
  - `land_check pre`: stops at the claim stage only. `lcrest`: PASS. No T3 line, lock or claim names either row.
