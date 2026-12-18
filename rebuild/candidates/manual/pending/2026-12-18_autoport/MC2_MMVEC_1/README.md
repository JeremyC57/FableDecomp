# Missing-code kit MC2_MMVEC_1: the vector<CMinimapData::MinimapTheme> fill-insert unit, 5 new manifest rows

This kit is staged and gated; nothing is landed. Gated on origin/FullDecomp 9346d5ce05 (`logs/GATED_AT.txt`): `KIT_MC2_MMVEC_1_GATES_PASS`.

0x006436C0 `_M_fill_insert` is a missing109 address: the landed resize 0x00643890 calls it. Its four helpers had no manifest row either:
- `_M_insert_overflow` 0x006435A0;
- `fill` 0x006431E0;
- `uninitialized_fill_n` 0x00643430;
- `__uninitialized_copy` 0x006433D0.

0x006436C0 is the only caller of all four. They are one retail unit, so they land together. 0x00643430 is 34 B, in MC1's size share; main approved the claim.

## Rows (all `/Gr`)
| address | symbol | bytes | grade |
|---|---|---:|---|
| 0x006436C0 | `?_M_fill_insert@?$vector@W4MinimapTheme@CMinimapData@@...@@QAEXPAW4MinimapTheme@CMinimapData@@IABW434@@Z` | 272 | RELOCATION_MATCH, test PASS |
| 0x006435A0 | `?_M_insert_overflow@?$vector@W4MinimapTheme@CMinimapData@@...@@IAEXPAW4MinimapTheme@CMinimapData@@ABW434@ABU__false_type@2@I_N@Z` | 227 | RELOCATION_MATCH, test PASS |
| 0x006431E0 | `??$fill@PAW4MinimapTheme@CMinimapData@@W412@@std@@YIXPAW4MinimapTheme@CMinimapData@@0ABW412@@Z` | 31 | MATCH, test PASS |
| 0x00643430 | `??$uninitialized_fill_n@PAW4MinimapTheme@CMinimapData@@IW412@@std@@YIPAW4MinimapTheme@CMinimapData@@PAW412@IABW412@@Z` | 34 | MATCH, test PASS |
| 0x006433D0 | `??$__uninitialized_copy@PAW4MinimapTheme@CMinimapData@@PAW412@@std@@YIPAW4MinimapTheme@CMinimapData@@PAW412@00ABU__false_type@0@@Z` | 38 | MATCH, test PASS |

## Evidence and model
- **Element type.**
  - The landed resize 0x00643890 already binds the `_M_fill_insert` spelling.
  - FableWin.pdb names that vector's resize, `?resize@?$vector@W4MinimapTheme@CMinimapData@@...@@QAEXI@Z`.
  - Ego_r.pdb CMinimapData::MinimapThemeList is the class's only vector<MinimapTheme>.
  - Every helper is called only from 0x006436C0, and retail has no ICF.
- **Names.** These are the STLport 4.6 instantiation names, tracker `agree_std`. They take no descriptive line, as in the landed
  CThingMapCell unit.
- **Model.** The shared `stlport/fable_containers.h` with the opt-ins of the landed /Gr vector<NThingMap::CThingMapCell> unit
  (0x0085E6C0, 0x0085D6C0, 0x0085DC30, 0x0085DBD0), over `engine/CMinimapData.h`'s MinimapTheme. The PASS31 view uses the prerequisite
  opt-ins of the landed 0x00642AA0 PopulateMinimapThemeList.
  - Without /Gr, `_M_fill_insert` is 253 v 272, because `__copy_backward_ptrs` stays out of line. The CThingMapCell unit showed the same.
  - The overflow row uses FABLE_RETAIL_STLP_VECTOR alone, so its loops expand inline, as retail's do.
- **Tests.** Self-contained models of each helper, over the theme enum.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| new rows | catalog 5, manifest 5, oracle 5, bounds 5 |
| regrade | 5 / 5 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| pk_all | EQ 8, NEQ 0 |
| 6b | 0 clashes. 25 no-home pick-any copies are listed, unbooked and unreached (STLport inline helpers, as in the CThingMapCell unit) |
| row link | 0 LNK2005 |
| tracker | 4 moves == EXPECTED_MOVES (`-` -> agree_std for 0x006435A0 / 0x006431E0 / 0x00643430 / 0x006433D0). 0x006436C0 was already agree_std |

## Landing
- Queue subject: `land: MC2_MMVEC_1, the vector<CMinimapData::MinimapTheme> fill-insert unit gets its five missing retail bodies, 5 rows (missing-code kit MC2_MMVEC_1)`
- Body: `_M_fill_insert 0x006436C0 (called by the landed resize 0x00643890) and its four helpers (_M_insert_overflow 0x006435A0, fill 0x006431E0, uninitialized_fill_n 0x00643430, __uninitialized_copy 0x006433D0) had no manifest rows. They are now /Gr rows on the shared STLport vector with the landed CThingMapCell unit's opt-ins, each MATCH or RELOCATION_MATCH with test PASS. There are 5 new manifest and boundary lines and 4 tracker moves to agree_std.`
