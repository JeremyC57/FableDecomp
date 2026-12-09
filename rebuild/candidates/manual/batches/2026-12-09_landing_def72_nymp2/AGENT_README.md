# run nymp2 (agent DEF72, 2026-12-09): full header port of 0x0080F270 CTCNymph::PickNewTargetPos (brief scope 3)

One row, one header (HEADERS/engine/CTCNymph.h, add-only). No table, self, test, catalog or descriptive change, no tracker move, no T3 pull,
relabel.tsv empty. Base wt_T1B2 at 0f5fed3ff6. Independent of every other DEF72 run.
Row (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 0080f270. The row goes from 331 lines to 91.

## What changed
- Row: every row-local model is gone (the `#define CTCBase CTCBaseLayout` subclass hack, CCharString, CDefClassBase / CDefPointer, CThing,
  CBaseIntelligentPointer / CIntelligentPointer / CIntelligentPointerConstThing, CWorld, CWorldMap, CPositionVector, CCardinalSpline, CNymphDef, CTCNymph,
  and the unused CSpecialEffectsDef / CInterfaceMap / CTCGraphicAppearance / CTCDParticleEmitter / CTCTargeting / CPhysicsBody stand-ins with their
  same-TU noinline bodies). It now includes engine/CTCNymph.h, CCardinalSpline.h (via CTCNymph.h; `FABLE_RETAIL_CCARDINALSPLINE_CONTROLPOINT`), CThing.h,
  CThingCreatureBase.h, CTCBase.h, CWorld.h, CWorldMap.h (`_HEIGHTZ`), ThingAlive.h, GFRandom.h, NCreatureHiding.h.
- Body text: row-local `IsAlive()` -> `IS_THING_ALIVE(ptr)` (ThingAlive.h); `WorldRandomRange(*seed, n)` -> `GFRandom(n, seed)` (GFRandom.h, Ego_r
  `?GFRandom@@YIKKPAK@Z`, inline); `FlightSpline.ControlPoints[i]` -> `GetControlPoint(i)` / `SetControlPoint(i, p)` (FableWin inlines);
  `*GetWorld().PThingSearchTools` -> `GetWorld().PeekThingSearchTools()` (FableWin inline); `PDef` -> `PDef.Get()` (CDefPointer<const CNymphDef>);
  PTarget is the Ego_r CIntelligentPointer<CThingCreatureBase> (was a made-up CIntelligentPointerConstThing).
  Self `?PickNewTargetPos@CTCNymph@@IAEXXZ` unchanged (Ego_r + FableWin).
- Header: new default-off macro **FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS**: `protected: float GetRandomFlightHeight(); void PickNewTargetPos();`
  (declarations only, non-virtual, no layout change; the spellings the table already binds / the row's self; the size assert below is already `_AT`).
- logs/ppid.txt: 5 landed includers same, 0 DIFF; control: the run row DIFF.

## Evidence / inference
- Nothing new is inferred. The helpers the row now expands inline are the shared headers' PDB-named ones; the byte match is the check that they are
  what retail expanded (878 bytes, RELOCATION_MATCH first try).
- Bound callee `?GetFrame@CWorld@@SIJXZ` (0x0049D870) is engine/CWorld.h's descriptive static (no PDB symbol; landed name), unchanged here.
- Test unchanged (not shipped in the run).

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS at head, new and after. Strict: head fails (13 x SHARED_HEADER_AVAILABLE); new and after RELOCATION_MATCH PASS.
- relsym: HEAD 2 problems (the row's stand-in callees), new and after 0. pk: new 4 EQ 31 NOADDR (head 1 EQ 25 NOADDR), 0 NEQ, same against main; the
  gained NOADDR are header inlines (IS_THING_ALIVE<>, operator!= / operator-> / Get of the two CIntelligentPointer types, CArray operator[],
  GFRandom, CDefPointer::Get, Get/SetControlPoint, CThing::IsDead, CWorld::PeekThingSearchTools), all inlined in retail.
- postsim 0 holds; purity genuine; passchk 0 bad; ppcheck same; vtgate2 / vtmi OK; witness: 1 table line + leaf reproduced, 0 missing pairs.
- land_check pre PASS, rest PASS (after the claim check). Tracker: no move.
