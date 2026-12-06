# Landing BEH26 (2026-12-06): uSW (CThingSwitch ctor unit) and uOBs (two CThingObject slot respells)

| record | rows | kind |
|---|---|---|
| this (uSW) | 0x00529B00 CThingSwitch ctor onto the shared headers (calls 0x005296B0 as `??0CThingPhysical@@QAE@K@Z`); 0x00529BA0 thin `??_GCThingSwitch@@UAEPAXI@Z` of the ctor row (52 bytes, retail's implicit-dtor form: both PDBs mark ~CThingSwitch compiler-generated, so no Option S); 0x0083C230 SerialiseGameState (MAE), 0x0083CD70 WorldUpdate, 0x0083BE40 DrawGetEditDrawInfo, 0x0083BE30 DrawPreparePrimitivesForRendering, 0x00529B60 ModifyHealth (FableWin, one PDB set) from made-up non-virtual spellings to the PDB virtuals; add-only `_CTOR` / `_TRIGGERS` / `_OVERRIDES` in engine/CThingSwitch.h; ESwitchTriggerType enumerators from the Ego_r LF_ENUM (HEAD's names for 3-5 were made up; bytes unchanged); TABLE_CHANGES deletes the made-up binders `?SerialiseGameState@CThingPhysical@@QAE_NPAV...` (0x006A5AF0) and `??3CThingGameObject@@SIXPAX@Z` (0x004C73B0) | port x7 |
| `..._beh26_uOBs` | 0x00702D00 `vfunc_40` -> `?GetFloorMaterial@CThingObject@@UBEJXZ`, 0x00703470 `vfunc_22` -> `?IsEntitySerialisable@CThingObject@@UBE_NXZ`; add-only `_OVERRIDES` in engine/CThingObject.h | respell x2 |

Coordinator checks: both header bases unchanged since the agent's worktree (6c95006ba3); diffs add-only inside new `#ifdef`s (hdrcheck2 every
existing macro `=same`; includer proofs 18 and 180 files, 0 differ). land_check pre PASS x2; land 7 + 2, 0 held. pk: uOBs 0 NEQ; uSW two
findings on 0x00529BA0, both `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` EQ_AMBIG at equal length (18 v 18 at 0x004B6830 / 0x006C4CE0),
which R-WFB1-AMBIG counts as EQ (REPORT_post_pk_uSW.md); HEAD's seven uSW objects had 2 NEQ, now cured. Witness OK (11 of 11 control lines).
Table lines: the agent's 9 `??_7CThingSwitch` slots, plus 5 slot lines the witness pass derived for the run's own selves and 6 NF501 adds
for WorldUpdate's CThingSwitch callees (0x0083BE90, 0x0083C1E0, 0x0083C690, 0x0083C800, 0x0083C990, 0x0083CA90; each manifest name
checked); `??_E` skipped. Hand step: uOBs carried no relabel.tsv, so 0x00702D00 / 0x00703470 still read `vfunc_40` / `vfunc_22` in the
manifest; relabelled by the coordinator (GOTCHAS line). Tracker exactly the 8 expected moves before and after (agree_pdb 33,602). T3 nf310
line 0x006A5AF0 stays open: 0x0083C230 was a binder; 0x0083D940 (CThingPhysicalSwitch) remains.

## Ruling on RULINGS_NEEDED.tsv
1. **uOBs may land ahead of the 0x007031C0 ctor unit.** Beh25 ruling 2 keeps a ctor from landing while its `??_7` relocates to made-up
   names; it does not stop respelling those slot owners first. Neither uOBs object emits a vftable, and landing them removes two made-up
   names. The ctor unit still lands only with every slot in its PDB spelling (OnCreate 0x007032F0, IsCover 0x00703780 left).

## Name fixes (queued `PRIORITY beh27`)
0x0087C420 `?IsOfType@CTCSinglePersonOccupiable@@QAE_NK@Z` -> `...@@QBE_NW4EOccupyType@@@Z` (IsCover's callee); the CThingObject unit's
0x007042A0 `??1CThingObject@@UAE@XZ` and 0x00704280 `??_GCThingObject@@UAEPAXI@Z` (FableWin, one PDB set).

Worktree HEAD at hand-back 6c95006ba3; landed on 6c95006ba3.
