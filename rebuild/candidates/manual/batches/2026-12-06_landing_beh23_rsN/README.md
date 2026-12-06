# Landing BEH23 (2026-12-06): the CThingNoise part of the 0x004C9030 unit (rsN); the rest held

| record | rows | kind |
|---|---|---|
| this (rsN) | 0x00838530 CThingNoise ctor onto engine/CThingNoise.h (new add-only `FABLE_RETAIL_CTHINGNOISE_OVERRIDES`, slots 8 / 19 / 36); 0x00838740 thin `??_GCThingNoise@@UAEPAXI@Z` of the ctor row; 0x00838560 made-up QAE self -> `?DrawPreparePrimitivesForRendering@CThingNoise@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` (Ego_r + FableWin); TABLE_CHANGES deletes the made-up `??0CThing@N_004c9030@@QAE@J@Z` and adds `??1CThing@@MAE@XZ` at 0x004C8310 (witness 0x00838740) | port x3 |

Coordinator checks: CThingNoise.h base unchanged since the agent's worktree (46ec71e054); 9 added lines inside a new `#ifdef` nothing
defines; BEH23's includer proof 12, 0 DIFF. land_check pre PASS; land 3, 0 held. pk 0 NEQ; witness OK; 9 vftable slot lines applied (the
`??_7CThingNoise` slots, incl. first bindings of CThing slots 37-39 at 0x004CD240 / 250 / 260 from FableWin, one PDB set; each target's
manifest name checked, `??_E` skipped). Tracker exactly the 5 expected moves (agree_pdb 33,552). 0x004C9030 now carries no made-up spelling.

## Rulings on RULINGS_NEEDED.tsv
1. **0x00836A50 waits for the CThingSoundEmitter vftable work.** Its GATE2 BAD equals HEAD's, but the unit needs the CThingSoundEmitter
   port anyway (the unlisted QAE caller 0x008367B0), and that port cures the slot binding; ruling 9 is not waived.
2. **0x006A5D50 may go under R-LINKORDER-1** (81-byte `??_GCThingPhysical` v retail's 28), once its four-condition record and DEBT line
   are written, as BEH22 did for ~CThingVillage.
3. **rsC may include the operator delete row 0x004C73B0 as a second Option S owner** (retail's `??_GCThing` inlines `operator delete[]`),
   on one condition: a symeq census of every landed object that emits `??_GCThing` shows each copy identical to retail's or listed
   under R-LINKORDER-1.
- HEADER_REQUESTS 1 granted: engine/CTCNoise.h add-only non-HEARING opt-in (SetDistanceCanBeHeardFrom 0x00749800) for 0x008385B0.

Held (agentBEH23/stage/u4C9030, graded RELOCATION_MATCH at 46ec71e054): rsC 0x004C9030, rsPC 0x005296B0 / 0x005297D0, held_dtor 0x004C8310,
thin `??_GCThing` 0x004CD3E0, 0x00836A50 (+ CThing.h `_DTOR`), 0x006A5D50. Open: 0x008385B0 Create; 0x008367B0 CThingSoundEmitter ctor
(binds the public QAE spelling; needs CThingSoundEmitter overrides for slots 8 / 19 / 21 / 27 and a thin row at 0x00836C10). T3: nf310 line
1016 (0x00838740 fixed; three callers held), 1030 (ruling 1); nf437 open.

Worktree HEAD at hand-back 46ec71e054; landed on e43d3eaaab.
