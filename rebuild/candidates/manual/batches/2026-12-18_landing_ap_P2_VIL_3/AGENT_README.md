# Kit P2_VIL_3: five CTCVillage GetBest<Kind>TaskForThing forwarders take their PDB names, 7 rows, 10 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CTCVillage (symbol-map unit 004). Built at 89c90e5202 with `respell_batch.py prep` /
`build --headers` (7 rows proven, 12 renames, 5 leafeq, 5 self respells, 16 table lines, 0 left).

- **The five forwarders.** 0x006590C4 / 0x006590D4 / 0x006590E4 / 0x006590F4 / 0x00658E90 were the tiny-body stand-ins
  `CClass_<addr>::ApplyToMember_<addr>`. Each is 16 bytes, `lea eax,[ecx+list] ; push eax ; push [esp+8] ; call ; ret 4`: the one
  call of the landed private const template CTCVillage::GetBestTaskForThing<T> (0x00660034 Torch, 0x00660062 Horn, 0x00660090 PickCrops,
  0x006600BE SecuritySweep, 0x0065F856 Patrol; Ego_r.pdb name set) over the retail 4-byte task list (TorchTasks +0x4C, HornTasks +0x50,
  CropTasks +0x58, SecuritySweepTasks +0x5C, PatrolTasks +0x54; Ego_r.pdb member order). Ego_r.pdb / FableWin.pdb name them
  `?GetBest{Torch,Horn,Crop,SecuritySweep,Patrol}TaskForThing@CTCVillage@@QAEPAV<Task>@@ABVCThing@@@Z`, all Ego_r tc_village.obj members with
  no other retail home; the symbol map places them by position (P1 ref). The rows now model `this` with engine/CTCVillage.h. Leaf EQ.
- **Header `engine/CTCVillage.h`.** New declaration-only opt-in FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS: the four GetBest forwarders
  (Patrol is already under PATROLTASK) and the private const member template `GetBestTaskForThing<T>(const CThing&, std::list<CCountedPointer<T> >&)`.
  No layout change.
- **Binders.** CAIStateGroup_VillageTaskPatrol::IsRunnable 0x0093EDF0 (stand-in `HasPatroller(CThing*)`, long) and
  CAIStateGroup_VillageTaskTorch::IsRunnable 0x0093E8C0 (stand-in `GetTorchTask(CThingAICreature*)`) call the PDB members with
  `*creature`. Object-equal under the rename map. In 0x0093E8C0 the local model forward-declares CThingAICreature, so the reference is
  formed through `(CThing*)`; CThing is its base at +0.
- **Catalog.** ORACLE_EDITS gives the five rows their catalog names (were `_unattributed::ApplyToMember_<addr>`).

**Left.** The binders 0x00940820 (Horn, `GetHornForCreature(CThing*)`), 0x00940180 (PickCrops, `GetCropField(CThing*)`) and 0x0093FBC0
(SecuritySweep, `GetSecuritySweepThing(CThing*)`) store the result in a local `CIntelligentPointer<CThing>` model. Ego_r.pdb types
those members `CIntelligentPointer<CVillageTask<Kind>>` PTask, so each needs a member type port, not a respell. So 0x006590D4 / E4 / F4
move to split_fixable (tier T1, target known), not to agree. EXPECTED_MOVES lists those three tracker moves, measured by the build's
tracker check (the census prediction had them as no move).

**Addresses taken.** 006590c4, 006590d4, 006590e4, 006590f4, 00658e90 (lane C / P2).

**Moves (10).** 00658e90 split_fixable -> agree_pdb; 006590c4 split_unknown -> agree_pdb; 0065f856, 00660034, 00660062, 00660090, 006600be
split_fixable -> agree_pdb (their stand-in `Apply` binders are gone); 006590d4, 006590e4, 006590f4 split_unknown -> split_fixable.

## Landing
- Queue subject: `land: P2_VIL_3, the five CTCVillage GetBest<Kind>TaskForThing forwarders take their PDB names, with the Torch and Patrol IsRunnable callers, 7 rows, 10 tracker moves (PLAN6 kit P2_VIL_3)`
- Body: `Five 16-byte ApplyToMember stand-ins are CTCVillage's GetBestTorch, GetBestHorn, GetBestCrop, GetBestSecuritySweep and GetBestPatrol TaskForThing forwarders, each one call of the landed GetBestTaskForThing<T> over its task list. They now model this with engine/CTCVillage.h through a new declaration-only opt-in. The Torch and Patrol IsRunnable callers bind the PDB members. Built at 89c90e5202: 7 moves to agree_pdb, 3 to split_fixable.`
