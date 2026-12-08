# Landing DEF56 (2026-12-08): 0x00593AC7's STLport tree destructor and the 20 made-up callers of 0x004292C0

Four records land 21 rows in two passes, with 2 tracker moves. One run, tb (0x00589C55), is held (ruling 1).

| record | rows | kind |
|---|---|---|
| this (ta) | 0x00593AC7: the made-up self `?OnReadFinished_13@@YIXPAUCActiveFile@@@Z` becomes the STLport `map<long,NUISystem::CComponent*>` tree destructor `??1?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...@std@@QAE@XZ`. Evidence: 0x00589C55 compiled on the shared stlport/fable_map.h map calls this spelling at both retail call sites and emits a copy that pk_all reports EQ at 0x00593AC7; its implicit `~map` is `jmp ~_Rb_tree`, which is retail's unreferenced stub at 0x00593EE9 (the same pair as 0x00451B07 / 0x0045358B). The made-up `?helper13@@` table line at 0x00593235 is deleted. A new test with pass pattern `00593ac7_TEST PASS`. Strict HEADER_POLICY → RELOCATION_MATCH PASS | respell |
| `..._ib` + `..._ib2` | 14 made-up callers of 0x004292C0 (11 in pass 1, the 3 held ones in ib2) now call `std::_Rb_global<bool>::_M_increment` through fable_map.h with the existing declaration-only opt-in `FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29`; 14 table lines deleted. Three tests rewritten because they link the row object (F56-4) | respell x14 |
| `..._ic` | The other 6 callers, the same way; 6 table lines deleted. 0x0065A1FD also drops its row-local `std::bitset` / `std::pair` stand-ins for the shared `bitset<274>` (`FABLE_RETAIL_STLP_BITSET_TEST_DECL`) and one padding member: layout, bytes and relocations unchanged (F56-5) | respell x6 |

The STLport name at 0x00593AC7 is in no PDB set: one descriptive_names line (basis in `DESCRIPTIVE_NAMES.tsv`).

## Rulings
1. **Q56-1 (coordinator): no, tb waits.** tb ports 0x00589C55's two row-local map members onto the shared `std::map`, but T3 nf334's
   0x00589C55 line (the class port of its destructor family) stays unanswered, and land_check holds the row on it. A T3 line is released
   only when the run answers it (R47-2 / R58-2 set-asides keep the line's remaining work). tb is saved in
   `pending/2026-12-06_alloc_factories/held_def56_tb/` and queued as `PRIORITY def57`. Until it lands, 0x00593AC7 stays split_unknown
   (the made-up `??1CComponentByLongMap` binder line) and 0x004DD56C keeps the old made-up spelling.

## Coordinator checks
- No header and no `// Flags:` line changes. Every row file equalled HEAD before the land, after BEH66 landed.
- **Pass 1 (ta, ib, ic):**
  - pre PASS on all three.
  - The lander landed ic 6 / 6 and ib 11 / 14, and held ta and three ib rows (0x005B1876, 0x005B1890, 0x005BA51F) on a recheck FAIL. Those four
    rows' new tests print a new `// Pass:` pattern, and land_check does not copy it into the catalog's PassPattern
    (`coordinator/pass1_ta_recheck.log`; GOTCHAS). The lander deleted only the landed rows' table lines.
  - Tracker: 0 moves, as expected while 0x00593235's and 0x004292C0's last made-up binders stood.
  - pk OK on ib and ic: ic's 4 NEQ copies are NEQ in HEAD's object too (3 reach-only; 0x0040F020 `CVectorMap::LowerBound` is the RN564-2
    leaf-referenced case). Witness OK.
- **Pass 2 (ta, ib2):**
  - The coordinator set the four PassPatterns in `rebuild/build_candidates.ps1` by hand. Each run's `head/payload.json` was refreshed from
    land_check's fresh copy; it differed only in pass_pattern, and for 0x00593AC7 in pass 1's catalog relabel (module, name).
  - pre PASS; land 1 / 3, 0 held; multi-target 21 → 21.
  - Tracker, against the pass-2 base: exactly 2 moves, 0x00593235 and 0x004292C0 split_unknown → agree_descriptive.
  - pk OK and witness OK on both.
- Object gate for the one new spelling: DEF56's census of 126 sources finds no other landed object that defines or references
  `~_Rb_tree` or `~map` of this map (positive control: the 3 known `clear` definers are found).
- agree_pdb stays 34,130 (both moves are descriptive).

## Open (`PRIORITY def57`, in NAME_FIXES_QUEUE.tsv)
- tb (0x00589C55, behind nf334's class port).
- The map default ctor 0x00593ED0 (binder 0x00590D32), the unlanded `~map` stub 0x00593EE9, and 0x004DD56C's made-up self.
- The made-up selves of the ib iterator rows and the two `distance` rows (0x0042A8BD, 0x004753B1).
- 0x00589C55's made-up callers of 0x005931F5 and 0x00440C40.
- D55-1, and the scope 1 / 3 list DEF56 did not reach: 0x0054DF50, the CTCFishing.h port, the four Q50-1 re-ports, the 53 flattened
  sources, F49-5, the C-pragma probe, and the DEF51 / DEF50 scope-4 list.
