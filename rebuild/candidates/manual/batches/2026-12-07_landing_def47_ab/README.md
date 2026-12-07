# Landing DEF47 (2026-12-07): R46-2's CVectorMap operator=, the map<unsigned long,long> ctor chain, the CTCInventoryStats ctor and Alloc

Six runs land (12 rows). All are ports or respells of landed rows: no new source file.

| record | rows | kind |
|---|---|---|
| this (ab) | 0x005F9BB2 respelt to `??4?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEAAV0@ABV0@@Z` (the shared header's implicit operator=, retail's 27 bytes). CTCInventoryAbilities::Copy 0x005F3DC6 is fully ported. 5 deletes (both R46-2 made-up binders and the last stale `?Copy@CTCInventoryBase@@` line at 0x005BFB96), 3 adds. T3 nf374 0x005F9BB2 / 0x005F9074 retired | respell + port |
| `..._mc` | 0x00A96E40 (map copy ctor). It gets one row-local optimize("s") specialization so its pick-any `_Rb_tree_base` ctor copy stays EQ once mp respells 0x0045106F (R41-1; the R46-1 form). Its leaf and every other COMDAT are unchanged. It still fails strict exactly as at HEAD | port |
| `..._mp` | 0x004533C5 → `map()` (FableWin, one PDB); 0x004518B7 / 0x0045106F → the STLport `_Rb_tree` / `_Rb_tree_base` ctors. All three were made-up or placeholder selves and move together. T3 nf303 line 0x004533C5 is re-keyed onto 0x00454629 | respell |
| `..._ct` | The CTCInventoryStats ctor 0x005CD2A6 and Alloc 0x004D2FDC are fully ported (Ego_r + FableWin selves). Add-only opt-in `FABLE_RETAIL_CTCINVENTORYSTATS_CTOR` in engine/CTCInventoryStats.h (7 lines; hdrcheck2 `=same`; 74 includers preprocess the same). Ends 0x01254ADC's split | port |
| `..._rl` | Relabel only: the manifest placeholders vfunc_86 / vfunc_89 at 0x005CE0E6 / 0x005D1F0C become ConstructPersonalityList / ConstructPersonalityListPC (FableWin 0x021AFD99 / 0x021C16A4) | relabel |
| `..._tr` | 0x004507A1 `_M_erase` and 0x00451046 `clear` respelt from made-up selves to the STLport spellings the table already binds there. T3 flatten2 0x00451046 retired | respell |

## Rulings
1. **R47-1, confirmed:** the R46-2 spelling is in FableWin.pdb (0x01EB6AD2, tc_inventory_abilities.obj).
   - Under the one-PDB rule (owner, 2026-11-30) it lands as proven, with no descriptive_names line.
   - R46-2's premise is corrected. `DESCRIPTIVE_NAMES_IF_RULED.tsv` is kept for the record only and is not applied.
2. **R47-2, accepted:** T3 nf303 0x00A96E40 was pulled for the land and restored, byte-identical, at its old position in the same commit.
   - The line is about four other rows' made-up binders TO 0x00A96E40, which mc does not touch.
   - mc only keeps that row's pick-any copy EQ (R41-1) when mp lands.
   - The line stays open.
3. **R47-3, accepted:** nf303 0x004533C5 is re-keyed onto 0x00454629, not retired. Three made-up or misplaced binders of map() remain (queued
   `PRIORITY def48`).
4. **R47-4, accepted:** map() is 0x004533C5's self.
   - `??0CSpecialEffectsStringMap@@QAE@XZ` is a real FableWin name, but of 0x00453888, the wrapper ctor that calls map() (`push esi ; mov esi,ecx ;
     call 0x004533C5 ; mov eax,esi ; pop esi ; ret`).
   - The CTCInventoryStats ctor calls 0x004533C5 directly for a bare map member.
   - 0x004533C5 moves split_fixable → split_pdb_multi. That is not a new split; it ends when 0x00453888 is respelt and 0x0045C8D3 is ported.
5. **F47-1 (noted):** ab, mp and tr keep HEAD's standalone tests, whose local fixtures carry HEAD's made-up names. Renaming a test needs its
   manifest PassPattern changed with it; that is left to the queue.
6. **F47-2 (noted):** the agent's witness simulation used a root-path copy of the stock tool. The stock post witness stage ran at this landing (below).

## Coordinator checks
- engine/CTCInventoryStats.h is unchanged since the agent's worktree; the change is add-only.
- T3 edits: 3 lines retired by exact content, 1 re-keyed, 1 pulled and restored.
- land_check pre PASS on all six; land 2 / 1 / 3 / 2 / 2 / 2, 0 held.
- pk OK on all six. rl lists 22 NEQ debt lines, each also NEQ in HEAD's object.
- Witness OK: control 3 + 0 + 2 + 4 + 23 + 0 reproduced, 0 missing pairs.
- Stock vtmi on the landed 0x005CD2A6 object: GATE2 OK (0x01254ADC 90 slots, 0x01254AC4 4) (`..._ct/evidence/vtmi_landed_coordinator.txt`).

Derived slot lines: 5, none applied (`DERIVED_skipped.tsv`). All are `??_E` lines.
- 4 conflict with landed spellings: the CActionParam family's `??_GCActionParam@@` (no NUISystem scope) and nf334's made-up
  `CTCInventoryStats_ScalarDeletingDestructor` at 0x005D88FA.
- Both are queued.

Tracker: exactly the 12 expected moves (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 11 to agree_pdb / agree_std.
- 0x004533C5 split_fixable → split_pdb_multi (ruling 4).

agree_pdb is now 34,043 and agree_std 5,539. Multi-target symbols: 1,168 before and after.

## Open (`PRIORITY def48`)
- The three map() binders and 0x00453888's respell.
- nf334 0x005D88FA.
- The CActionParam `??_G` scope.
- 0x005BF77D (nf303 851).
- The 0x00AD94F0 full port.
- DEF45's NAME_FIXES.
- The CTCInventoryStats FrameUpdate / ConstructScreen ports.
- F42-1 / F42-2.
- nf308, campaign runs 4-5, the CWorld rows and 0x0057A28B.
