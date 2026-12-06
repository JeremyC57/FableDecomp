# Landing BEH24 (2026-12-06): the 0x004C9030 CThing ctor unit (u4C9030)

| record | rows | kind |
|---|---|---|
| this (u4C9030) | 0x004C9030 `??0CThing@@IAE@K@Z` (rsC) with NoThings 0x013B8A20; 0x005296B0 / 0x005297D0 CThingPhysical ctor and thin `??_G` (rsPC); 0x004C8310 `??1CThing@@MAE@XZ` (+ operator delete row 0x004C73B0 as an Option S owner); 0x004CD3E0 thin `??_GCThing`; 0x00836A50 ~CThingSoundEmitter; 0x006A5D50 ~CThingPhysical under R-LINKORDER-1; 0x008367B0 CThingSoundEmitter ctor + thin `??_G` 0x00836C10; 0x00836780 WorldUpdate; 0x00836BD0 DrawIsDrawable (FableWin, one PDB set); 0x008385B0 CThingNoise::Create on CThing.h GetTC; 0x00749800 `?SetDistanceCanBeHeardFrom@CTCNoise@@QAEXM@Z`. TABLE_CHANGES: add NoThings, SetDistanceCanBeHeardFrom, `??1CThingSoundEmitter`; delete `?g_thingCount`, the public `??0CThing@@QAE@K@Z` binder, `??1CThing@@UAE@XZ`, `?FreeSelf@CThingPhysical`, the NFactory008385b0 `Set` / `global` lines | port x13 |

Coordinator checks: the five header bases (CThing.h `_NOTHINGS`, fable_containers.h `_BITSET_CTOR`, CThingNoise.h `_CONSTRUCTFROMPARAMS`,
CTCNoise.h `_SETDISTANCECANBEHEARDFROM`, CThingSoundEmitter.h `_OVERRIDES`) unchanged since the agent's worktree (5359bb8e05); every diff
add-only (logs/*.diff); hdrcheck2 default and every existing macro `=same`; BEH24's includer proof 4,471 files, 2 DIFF only in a `__FILE__`
string inside an `if (0)` assert of 0x0076CCE0. Hand steps: T3 nf310 lines 0x004C8310 / 0x00836A50 closed before pre (this run is their
port; `T3_CLOSED.tsv`); the 0x013B8A20 descriptive_names line (`?g_thingCount@@3JA`) deleted after land (the address now carries the PDB
`?NoThings@CThing@@2JA`). land_check pre PASS; land 13, 0 held. pk: one finding, the R-LINKORDER-1 copy recorded in DEBT.tsv (0x006A5D50's
81-byte `??_GCThingPhysical@@UAEPAXI@Z` v retail 0x005297D0's 28), as BEH22's ~CThingVillage landing; the two other NEQs (`~list<CTCBase*>`
on 0x004C8310, `??1CTCParamsPhysicsBase` on 0x008385B0) are also NEQ in HEAD's objects; no `??3CThing@@KIXPAX@Z` copy is NEQ. Witness OK
(16 of 16 control lines reproduced). Slot lines: the agent's 3 (`??_7CThingSoundEmitter` slots 8 / 21 / 36) plus 2 the witness pass derived
for this run's own selves (0x00836780, 0x00836BD0); four `??_E` lines skipped. Tracker exactly the 9 expected moves (agree_pdb 33,587).
Retail disassembly in evidence/ is stripped to address + mnemonic.

## Rulings on RULINGS_NEEDED.tsv
1. **0x004C8310 may be the third Option S owner of `??3CThing@@KIXPAX@Z`.** All three owners include the same 0x004C73B0 source and pk_all
   finds no NEQ copy of it; without it the dtor TU's `??_GCThing` calls the global `??3@YAXPAX@Z`, which is not retail's form.
2. **0x00838580 CThingNoise::ConstructFromParams lands as a new thin row of 0x008385B0** (Ego_r + FableWin, EQ 42 in the Create object),
   with a new manifest row: `PRIORITY beh25`.

## Closed / open
Closed: the 0x004C9030 unit (`PRIORITY beh22` / `beh24`), T3 nf310 lines for 0x004C8310 and 0x00836A50. Still open: T3 nf437's six other
rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30); the landed callers 0x00529B00 / 0x007031C0 / 0x00837C70 that
call 0x005296B0 as `??0CThing@@QAE@J@Z` (NAME_FIXES.tsv; already so at HEAD, not in the table); both `PRIORITY beh25`.

Worktree HEAD at hand-back 5359bb8e05; landed on 3b0b513016.
