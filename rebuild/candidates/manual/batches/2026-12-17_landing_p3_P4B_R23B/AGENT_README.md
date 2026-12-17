# Kit P4B_R23B (respell_batch.py): three `CIntelligentPointer<T>::operator=` rows take their PDB spelling; two stand-in binders move onto the shared header

Agent B, PLAN5 round 23, unit `group:CIntelligentPointer<>` (first kit of the unit). Kit input `logs/K.tsv` + `logs/HAND.tsv`; binder
edits in `logs/binders.patch`; self body shape `logs/probe_body_example.cpp`; respell_batch prep / build.

## Rows and evidence
- **Self ports (B6c, 3):** 0x0050F3D0 / 0x00655180 / 0x007B82C0 each defined a row-local `CIntelligentPointer` stand-in operator=
  (`??4CIntelligentPointer_CThingCreatureBase@@...` / `??4CIntelligentPointer@@QAEPAV0@PAV0@@Z`, the second shared by two addresses).
  Each is now `CIntelligentPointer<T>::operator=` of the shared `engine/CIntelligentPointer.h` (retail branch, `_ASSIGN` +
  `_ASSIGN_DIRECT`: `SetPItem(other.GetPItem()); return *this;`) by explicit instantiation, T = the type its retail binder names:
  CThingBuilding (0x00949AB0), CThingPhysical (0x006463FF), CThingObject (0x008D5300). Proof: objeq on the whole object (26-byte leaf,
  GetPItem / SetPItem relocations unchanged). The probes predicted each build.
- **Binder ports (2 landed agree_pdb rows, 0 moves of their own):**
  - 0x00967650 `CAIStateGroup_TavernServer::IsRunnable`: the local `N_0065e133::N_007b82c0::CIntelligentPointerConstThing` (placeholder
    namespaces) is retired. The row defines the header's `_CTOR_OUTOFLINE` / `_ASSIGN_OUTOFLINE` opt-ins and writes
    `PJug = (CThingObject*)0` on `CIntelligentPointer<CThingObject>` (PJug's type in the shared CAIStateGroup_TavernServer.h and the PDB).
    Its references to 0x0065E133 / 0x007B82C0 now take the PDB spellings; the temporary's inline dtor copy is renamed (HAND, map only).
  - 0x0065EE66 `CVillageTaskPatrol::CVillageTaskPatrol`: the local `CIntelligentPointerTrackNode` is retired; PatrolStart is
    `CIntelligentPointer<const CThingTrackNode>` (Ego_r layout `CIntelligentPointer<CThingTrackNode const>` +0x08; shared
    CVillageTaskPatrol.h agrees) with the out-of-line ctor opt-in, so the call to 0x0065E0F8 takes its PDB spelling. The inline dtor copy is
    renamed (HAND, map only).
- **Catalog relabel (MANIFEST_RELABEL.tsv):** 0x0050F3D0 / 0x00655180 carried the catalog name `_global::CIntelligentPointer_Assign_<addr>`,
  which keeps the record at catalog_standin. They take `CIntelligentPointer<CThingBuilding>::operator=` /
  `CIntelligentPointer<CThingPhysical>::operator=`, the same form as 0x007B82C0's catalog entry. No source file is renamed.
- **DECISIONS.tsv (5, PDB):** decisions_check `--pending --rows` passes all 5.
- No row is RESERVED, SHARED, or in a pending kit / plan5 decision; 0x0065EE66 / 0x00967650 are in no lane's assign folder.

## Tracker moves: EXPECTED_MOVES.tsv
5 split_fixable -> agree_pdb: 0x0050F3D0, 0x00655180, 0x007B82C0 (selves), 0x0065E133, 0x0065E0F8 (last stand-in binder respelt). The build's
tracker run, without the relabel, gave 0x0050F3D0 / 0x00655180 catalog_standin; the gate runs with it.

## Gate
Gated at dd635761c3: `KIT_P4B_R23B_GATES_PASS` (411 s, `logs/gate.log`).
- Relabel 2 rows. pk_all NEQ 0 (2 no-home inline dtor copies listed, unreached). vtgate2: 2 objects, 2 OK.
- 6b: 3 new selves; 46 landed objects define an identical pick-any copy; 0 debt.
- Owner link: new owners LNK2005 0. HEAD owners had 2 LNK2005 lines (the shared stand-in self `??4CIntelligentPointer@@QAEPAV0@PAV0@@Z`), which the kit removes.
- Moves 5 = expected 5; 0 spellings gained.

## LEFT (rest of the unit)
- B3 copy-ctor records 0x00654D58 / 0x0065D795 / 0x0065D7D6 / 0x0065D83E / 0x0065E65F: their stand-in binders are `CRetailList_node0x10`
  Buynode rows assigned to Codex (C11); not touched.
- 0x004A96F0 / 0x0050F380 (B4), 0x00655145 (B5): binders are larger landed rows with several local pointer stand-ins; not probed this round.
- 22 B7 vftable data records and A2 0x01237F1C: a data route, not started.

## Landing
- **Queue subject:** `land: three CIntelligentPointer<T>::operator= rows take their PDB spelling on the shared header and two binders retire their local pointer stand-ins, 5 tracker moves (PLAN5 kit P4B_R23B)`
- Body: `The operator= rows 0x0050F3D0 / 0x00655180 / 0x007B82C0 become explicit instantiations of the shared CIntelligentPointer.h ASSIGN_DIRECT body on the T their retail binders name (objeq, 26 bytes); their catalog names follow. CAIStateGroup_TavernServer::IsRunnable and the CVillageTaskPatrol constructor drop their local CIntelligentPointer stand-ins for the header's out-of-line ctor / assign opt-ins, so the constructors 0x0065E133 / 0x0065E0F8 lose their last stand-in binder.`
