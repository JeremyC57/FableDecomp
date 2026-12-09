# Landing def72_nymp2 (2026-12-09, account A, agent DEF72)

Full header port of one row, 0x0080F270 `?PickNewTargetPos@CTCNymph@@IAEXXZ` (331 lines -> 91): every row-local model and same-TU stand-in body
is dropped for engine/CTCNymph.h, CCardinalSpline.h, CWorld.h, CWorldMap.h, CThing.h, ThingAlive.h, GFRandom.h and NCreatureHiding.h. Self and
bytes unchanged; no table, catalog or T3 change; no tracker move. The two relsym problems HEAD had (stand-in callees) are gone.
- Header: engine/CTCNymph.h, add-only `FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS` (protected declarations of GetRandomFlightHeight and
  PickNewTargetPos; no layout change); PPID.txt.
