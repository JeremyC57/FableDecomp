# Kit P2_VIL_1: CTCVillage AddCrateTasksFromAndTo takes std::vector<long> and IsCookTime's last binder its const PDB form, 2 rows, 2 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CTCVillage (symbol-map unit 004, 13 decisions; 2 taken here).
Built at da3df7f3c5 with `respell_batch.py prep` / `build --headers` (2 rows proven, 2 renames, 1 leafeq, 1 self respell, 0 left, tracker check
matches 2 moves). Gated at da3df7f3c5: `KIT_P2_VIL_1_GATES_PASS`, 67 s (`logs/gate_P2_VIL_1.log`).

- **AddCrateTasksFromAndTo (0x00659C7E).** The self row drops its local `CLongVector` model for the STLport `std::vector<long>`
  (stlport/fable_containers.h), as Ego_r.pdb / FableWin.pdb type both parameters (the caller 0x005064C0 already spells
  `?AddCrateTasksFromAndTo@CTCVillage@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@0@Z`). The `Contains` helper walks
  `begin()`..`end()`. Leaf EQ, 555 bytes. The vector's inline begin/end copies read pk_all NOADDR, with no NEQ. The `// Leaf:` line now
  carries the full mangled name.
- **IsCookTime binder (0x009462A0).** CAIStateGroup_PrepareMeal::IsTimeToPrepareMeal respells its local `IsCookTime_00658b6b()` declaration
  to the const PDB member `?IsCookTime@CTCVillage@@QBE_NXZ` (0x00658B6B; the self already spells it). Code bytes unchanged.
- **Checks.** pk_all adds no NEQ. Strict step 4 (pl_regrade.py): both rows read HEADER_POLICY, with the same SHARED_HEADER_AVAILABLE
  warnings as their HEAD text (HDR_AS_HEAD); a full header port of them is left for later kits.

**Addresses taken.** 00659c7e, 009462a0 (lane C / P2; reserved.py free).

**Tried and left.** 0x00658E09 IsThereACratePutDownTask (const, onto the retail CTCVillage): the port needs FABLE_RETAIL_BASE_OBJECT
and the full retail CThing for CVillageTaskCarryCrate's `CIntelligentPointer<const CThing>`. Stopped after two attempts. The model's
slot-4 "IsPutDownTask" is IsTaskAvailable and its +0x18 "Taken" is Pickup (Ego_r.pdb), which matters for a later kit. 0x0065B6DD is not
taken: the symbol map's RemoveVillageMember disagrees with the header's Ego_r.pdb RemoveThingAndUpdateCameraPoints.

**Moves (2).** 00658b6b, 00659c7e: split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_VIL_1, CTCVillage::AddCrateTasksFromAndTo takes its std::vector<long> parameters and IsTimeToPrepareMeal calls the const IsCookTime, 2 rows, 2 tracker moves (PLAN6 kit P2_VIL_1)`
- Body: `AddCrateTasksFromAndTo drops its local CLongVector model for the STLport std::vector<long> both PDBs give its parameters, so the self takes the name its caller already binds. CAIStateGroup_PrepareMeal::IsTimeToPrepareMeal respells its IsCookTime_00658b6b stand-in declaration to the const CTCVillage::IsCookTime. One stand-in binding is deleted. Built at da3df7f3c5: 2 moves to agree_pdb.`
