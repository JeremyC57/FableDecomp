# run sdata (agent DEF67, 2026-12-09): the NScript master-data OnPersist / Init pairs at 0x00CD4640 .. 0x00CD4710 (PRIORITY beh62 lines 0x00CD4640 / 0x00CD4650 and 0x00CD4680 / 0x00CD4690)

HAND_TABLE_CHANGES is empty. No header change, no test change, no table line. 8 rows, all ACCEPT. Independent of every other run.
The queue line names CEmptyData only; the two sister classes of the same retail unit (same made-up stand-in, same evidence) are done with it.

| row | old self | new self | what |
|---|---|---|---|
| 0x00CD4640 | (unchanged) `?OnPersist@CalextestData@NScript@@UAEXAAVCPersistContext@@@Z` | same | relabel only (source unchanged) |
| 0x00CD4650 | (unchanged) `?Init@CalextestData@NScript@@UAEXXZ` | same | relabel only (source unchanged) |
| 0x00CD4680 | `?Hook@T@@QAEXH@Z` | `?OnPersist@CEmptyData@NScript@@UAEXAAVCPersistContext@@@Z` | respell + re-port + relabel |
| 0x00CD4690 | `?Hook@T@@QAEXXZ` | `?Init@CEmptyData@NScript@@UAEXXZ` | respell + re-port + relabel |
| 0x00CD46C0 | `?Hook@T@@QAEXH@Z` | `?OnPersist@Cjoss_test_scriptsData@NScript@@UAEXAAVCPersistContext@@@Z` | respell + re-port + relabel |
| 0x00CD46D0 | `?Hook@T@@QAEXXZ` | `?Init@Cjoss_test_scriptsData@NScript@@UAEXXZ` | respell + re-port + relabel |
| 0x00CD4700 | `?Hook@T@@QAEXH@Z` | `?OnPersist@CDanyalTestScriptsData@NScript@@UAEXAAVCPersistContext@@@Z` | respell + re-port + relabel |
| 0x00CD4710 | `?Hook@T@@QAEXXZ` | `?Init@CDanyalTestScriptsData@NScript@@UAEXXZ` | respell + re-port + relabel |

## Names (each: one PDB, used as proven and noted, plus the vftable slot)
- FableWin.pdb lists `?OnPersist@<C>@NScript@@UAEXAAVCPersistContext@@@Z` and `?Init@<C>@NScript@@UAEXXZ` for CEmptyData (0x03AE34C0 / 0x03AE34D0),
  Cjoss_test_scriptsData (0x03AF7930 / 0x03AF7940) and CDanyalTestScriptsData (0x03AFBBD0 / 0x03AFBBE0). Ego_r.pdb names only the Allocs of these classes;
  Ego_d has no line. So the six names are **one-PDB** names.
- Second source, read from the retail image: vftable 0x012C2724 (CEmptyData, stored by the landed ctor 0x00CD4660) = {0x00CD4AF0 ??_G, 0x00CD4680, 0x00CD4690};
  0x012C2730 (Cjoss_test_scriptsData, ctor 0x00CD46A0) = {0x00CD4B50, 0x00CD46C0, 0x00CD46D0}; 0x012C273C (CDanyalTestScriptsData, ctor 0x00CD46E0) =
  {0x00CD4BB0, 0x00CD4700, 0x00CD4710}. Slots 1 / 2 are CScriptDataBase's pure OnPersist / Init (engine/CScriptDataBase.h); `ret 4` / `ret` bodies.
- The rows now include the shared engine/CEmptyData.h, engine/Cjoss_test_scriptsData.h, engine/CDanyalTestScriptsData.h (unchanged headers), the form BEH61 rC1 landed
  for CalextestData.

## Tables
- SELF_SYMBOLS: 6 respells (leaf_given = the full symbol). relabel.tsv: 8 lines (module `NScript::<C>`, name OnPersist / Init); the catalog and manifest still said
  `_gapscan` / `sub_<addr>` for all eight, the two CalextestData rows included.
- TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: none. No reloc_bindings line deleted or respelt (no line names a `?Hook@T@@` spelling at these six targets).
- Not done here: the source files keep their `gapscan_sub<addr>_<addr>.cpp` names (a file rename is the lander's).

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 8 MATCH PASS. Strict: 6 LEAF_MISMATCH at HEAD (the six stand-ins) -> 8 MATCH PASS new and after.
- relsym 0 problems at HEAD, new, after. pk_all: no pick-any copies at all (single-function objects). Post simulation 0 holds.
- ppcheck 8 same. purity genuine / genuine. passchk 0 bad. vtgate2 / vtmi OK. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: 0 table lines, 0 rows with a missing pair.
- Tracker against main (fresh before): 00cd4640 / 00cd4650 catalog_standin -> agree_pdb; the six others standin -> agree_pdb (EXPECTED_MOVES.tsv).
