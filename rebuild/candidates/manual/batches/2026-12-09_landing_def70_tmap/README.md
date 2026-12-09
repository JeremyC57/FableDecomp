# Landing def70_tmap (2026-12-09, account A, agent DEF70)

The NThingMap::CThingMapManager game-map unit (RN69D-2), 7 rows: 0x006381A0 0x00638340 0x00638310 0x006387F0 0x0085D370 0x004FEDE0 0x004FEEC0.

- Selves to their Ego_r + FableWin names: 0x006381A0 `AddGameMapWithArea`, 0x00638340 `RemoveGameMap`, 0x00638310 `AddGameMap` (all in
  `NThingMap::CThingMapManager`), 0x0085D370 the `NThingMap::CThingMap` constructor (reference parameter). 0x006387F0 is the STLport `__find`
  instance over `CThingMapInfo*`. Binders 0x004FEDE0 / 0x004FEEC0 keep their selves.
- Header: engine/CThingMapManager.h, add-only opt-in `FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS` (PPID.txt). Table: 5 deletes, 5 adds.
- T3: the nf378 line for 0x00638310 is resolved and removed. The nf374 line for 0x004FEDE0 is about another row's binder (0x004FF390, RN67-1):
  set aside for the landing and restored byte-identically.

Left open (agent's flags): tests still model the old bodies (F-DEF69-5); 0x00638300 is byte-equal to SetGameMapInactive as a same-TU body of
0x00638340 (no row added); 0x00638540's self differs from both PDBs (`AAVCWorld@@J`), not touched; the second retail call site of the `__find`
copy (0x00638B1A) was not examined.
