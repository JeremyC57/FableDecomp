# Landing def70_ora2 (2026-12-09, account A, agent DEF70)

The PeekWorldMap unit (DEF68's debt 0x0093D720 widened to the whole T3 nf290 line, plus nf308), 4 rows: 0x0093D720 0x0091D930 0x008FCFF0 0x0093D580.

- 0x008FCFF0 -> `?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ`; 0x0091D930 -> `?IsInRangeOfHiddenPosition@CAIStateGroup_EnemyCreatureBase@@IBE_NAAVC3DVector@@_N@Z`;
  0x0093D580 -> `?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ` (each Ego_r + FableWin). 0x0093D720 keeps its self and is fully ported
  onto the shared headers.
- Table: 3 deletes, 1 add. No header, catalog or descriptive change.
- T3: nf290 0x008FCFF0 and nf308 0x0074A5D0 are resolved and removed. nf290's doubt about the GetRegion overload is settled by the tables:
  non-const at 0x004FB490, const at 0x004FC180, and the row calls 0x004FC180.

Left open: 0x0091D930 / 0x0093D580 stay HEADER_POLICY under strict (the shared header lacks an IsInRangeOfHiddenPosition declaration); tests
unchanged. Flag: 0x004FB150's self is the stand-in `?DrawGetEnvironment@@YIHPBE@Z` while every binder uses `?GetLoadedRegion@CWorldMap@@QBEJXZ`.
Inferred: the source expression of 0x008FCFF0 (the form of landed 0x008FD000; byte-equal).

## Correction (coordinator, 2026-12-09, after the landing)
The run deleted the stand-in line `?GetValidPositions@@YIXAAUCPositionVector@@...` -> 0x0074A5D0 as "its only binder". Landed row 0x0080F270
(CTCNymph::PickNewTargetPos) binds the same spelling; the table keeps one witness per symbol, so the line alone did not show it, and no landing
gate rechecks other rows' bindings after a delete. Fixed forward: the line is back with witness 0080f270, the T3 nf308 line is restored with a
note, and 0x0074A5D0 is split again (the agree_pdb move of this run for that address is withdrawn). Rule from now on: a census of landed
sources before every table delete (the agent's `evidence/CENSUS_only_binder.txt` form).
