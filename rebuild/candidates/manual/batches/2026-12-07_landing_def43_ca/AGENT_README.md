# runs/ca: the ??1CItemVector emitter chain, bottom up (0x005C2996, 0x005BF9B5, 0x005BFA69, 0x005BFC90)

Four full ports, strict headers + strict leaf, RELOCATION_MATCH PASS (evidence/GRADES.txt). One header: `HEADERS/engine/CCategory.h` gains the
add-only opt-in `FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE` (one public const declaration; hdrcheck2 `default=same` + 25 `=same`; includer compare
582 / 582 same, 0 DIFF). Tests unchanged (standalone models, registered pass patterns).

| row | was (stand-in self) | now (Ego_r + FableWin) | model |
|---|---|---|---|
| 0x005C2996 | `?PushBack_CElement20_005c08e6_005c2996@CRetailVector_CElement20_005c08e6@@...` | `?push_back@?$vector@VCItem@NInventory@@...@std@@QAEXABVCItem@NInventory@@@Z` | fable_containers.h vector + CONFISCATED CItem, explicit instantiation (the 0x0049417D form); `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY` so the TU defines no `_M_insert_overflow` / `_M_clear` / `??_GCItem` copy (without it: 3 new NEQ pick-any copies) |
| 0x005BF9B5 | `?GetAllInventoryItemsOfTypeInCategory@CCategory_Methods@@QAEXJPAUCItemVectorCalls@@@Z` | `?GetAllInventoryItemsOfTypeInCategory@CCategory@NInventory@@QBEXJAAV?$vector@...@Z` | CCategory.h PASS22 class + the new opt-in; push_back declaration-only (`FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE`) |
| 0x005BFA69 | `?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@QAEXJAAUCItemVector@@@Z` | `?GetAllInventoryItemsOfType@CTCInventoryBase@NInventory@@IBEXJAAV?$vector@...@Z` (protected const) | complete methods PASS22 (the 0x005BFA8E form) |
| 0x005BFC90 | `?GetBestFishWeight@CTCInventoryBase_Retail@@QAEMJ@Z` | `?GetBestFishWeight@CTCInventoryBase@NInventory@@QBEMJ@Z` | complete methods PASS22 + PERITEMDATA, `~vector<CItem>` explicit specialization |

Gates (evidence/):
- relsym against HEAD's table: one finding, the `_M_insert_overflow` call of 0x005C2996 (the target's landed STLport self, not in a PDB set);
  TABLE_CHANGES adds it. `RELSYM_after_tables.txt` (relsym on the post-landing table from mkafter): 0 problems.
- pk_all new v HEAD (GATES.txt): no NEQ in any new object (005C2996 1 EQ / 2 NOADDR; 005BF9B5 1 EQ / 2 NOADDR; 005BFA69 2 NOADDR; 005BFC90
  12 NOADDR). No vftables.
- ppcheck: same x4. WITNESS.txt: every post-landing table line witnessed by a run row is a relocation of its new object.
- R41-1 census: the only new self that can be a pick-any copy elsewhere is push_back<CItem>. 204 landed rows (DEF42's 1,703-row CItem census
  list narrowed to sources naming push_back / back_inserter / PushBack) compiled with VC7.1 + catalog flags: 0 carriers, 0 CLFAIL. The other
  three selves are out-of-line members defined only in their own rows.
- Tracker (TRACKER_MOVES.txt): 5 moves, EXPECTED_MOVES.tsv.
- land_check pre: stops only at the claim line (the coordinator's DEF43 claim); lcrest PASS (no T3 line, lock or claim names a row).

Table: 3 deletes (two generated-shape binders of 0x005C2996, the CCategory_Retail binder of 0x005BFA69; each witness is the only emitter), 4
adds (the four PDB / STLport spellings the new objects call). Binders outside the run that stay: NAME_FIXES.tsv.
Land before runs/cb.
