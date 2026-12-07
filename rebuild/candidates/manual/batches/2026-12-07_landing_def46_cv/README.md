# Landing DEF46 (2026-12-07): the CVertexGroupBlock-family tree copies (cv / cw), then DEF45's held sd (`~CTCInventoryStats`, `~_Rb_tree<unsigned long,long>`)

Landing order cv, cw, sd (6 rows).

| record | rows | kind |
|---|---|---|
| this (cv) | 0x00A96DA0, 0x00ADD020, 0x00AD9F10 (narrow, strict lines as at HEAD): new add-only `FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER` in stlport/fable_map.h, three `map<unsigned long,long>` tree specializations under `optimize("s")` (the `..._ULONG_ULONG_SIZE_OWNER_PASS26` pattern); NEQ copies per object 2→0, 2→0, 8→6 | port |
| `..._def46_cw` | 0x00AD94F0 (narrow): the same fix written in the row, which keeps its own STL copy and never includes fable_map.h (R46-1); NEQ 4→2 | port |
| `..._def46_sd` | DEF45's held run, unchanged: 0x005CD2FE `~CTCInventoryStats` (full port; T3 nf303 line 709 retired) and 0x004518E1 `~_Rb_tree<unsigned long,long>` (std:: template structure); relabel | port |

Retail kept size-optimised (/Os) copies of `map<unsigned long,long>`'s tree members: `_M_erase` 0x004507A1 is 45 bytes against our 51, `clear`
0x00451046 41 against 51, `~_Rb_tree` 0x004518E1 23 against 66. With cv / cw landed, every landed object that defines `~_Rb_tree` carries a
copy identical to sd's (census of 221 rows), so R45-1 is met: sd's respell adds no NEQ copy anywhere. A VC7.1 link over the cv / cw / sd
objects plus the two other landed definers (0x00A90AE0, 0x0045C79E), in both orders, gives 0 LNK2005 (R52-1).

## Rulings
1. **R46-1, accepted:** cw writes the size-pragma specializations in the row instead of a shared header. The row is narrow, models its own
   STL and cannot include fable_map.h. Its leaf and every other copy are unchanged, and its strict lines are as at HEAD.
2. **R46-2, ruled (DEF47 lands it):** 0x005F9BB2 is `CVectorMap<long,EHeroAbility>`'s implicit operator=,
   `??4?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEAAV0@ABV0@@Z`. Its only retail caller is 0x005F3DC6 on
   AbilityButtons (+0x16C), and Ego_r types that member as this CVectorMap. The current self `??4CTavernTableDef@@` is a shape-propagated
   placeholder: it is multi-target (0x00485125 / 0x004853BD), and Ego_r's CTavernTableDef layout cannot produce this body. There is no
   identical-code fold. The spelling is in no PDB name set, so it lands with a descriptive_names line (`held_evidence/R45-3_EVIDENCE.txt`).
3. **R45-2:** nf303 line 709 retires with sd. nf334's line is re-keyed onto 0x005D88FA, the family's remaining made-up `??_G` self (the
   CTCInventoryStats `??_G`), instead of being retired. nf303 now has one line left, 851 at 0x005BF77D.
4. **R45-4, accepted:** 0x01254ADC goes split_unknown → split_fixable (the made-up `_Retail` vftable line replaced by the Ego_d name) until the
   ctor 0x005CD2A6 is ported (`PRIORITY def47`).

## Coordinator checks
fable_map.h is unchanged since the agent's worktree; the change is add-only (38 lines). The agent's hdrcheck2 was `=same` on default and every
existing macro, and its includer compare was 8,879 of 8,879 the same (15 differ only by one blank line, F46-2). land_check pre PASS x3;
land 3 + 1 + 2, 0 held. pk OK on all three: cv / cw keep 6 / 2 NEQ debt lines, each identical to HEAD's. Witness OK on all three.

Derived lines:
- sd's witness derived the leaf add of the PDB `~_Rb_tree` spelling onto 0x004518E1 (its own self now), plus 22 CTCInventoryStats slot lines
  from the vtmi-verified 0x01254ADC table.
- The `??_E` slot line was skipped; the other 21 and the leaf add were applied (`..._def46_sd/DERIVED_TABLE_CHANGES_applied.tsv`), with no new
  multi-target symbol.
- Two slot targets, 0x005CE0E6 / 0x005D1F0C, still carry the manifest placeholders `vfunc_86` / `vfunc_89`. The table now binds their PDB names,
  ConstructPersonalityList / ConstructPersonalityListPC, and their relabel is queued.

Tracker: exactly the 2 expected moves before and after the derived lines:
- 0x005C00A0 split_fixable → agree_pdb (its last made-up binder deleted).
- 0x01254ADC split_unknown → split_fixable.

agree_pdb is now 34,034.

## Open (`PRIORITY def47`)
- R46-2: 0x005F9BB2's respell, then 0x005F3DC6 and the last stale Copy line.
- The ctor 0x005CD2A6, with 0x004533C5 `map()`.
- nf334 at 0x005D88FA.
- The owner rows' made-up selves 0x004507A1 / 0x00451046.
- The relabel of 0x005CE0E6 / 0x005D1F0C.
- 0x005BF77D (nf303 line 851).
- 0x00AD94F0's full port.
- DEF45's NAME_FIXES.
- The narrow ports.
- F42-1 / F42-2.
- nf308.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B.
