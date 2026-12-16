# PLAN4 kit P4A_R11B3: R11b's sibling / derived / TPI-anchored letters-only rows, plus the CDrawAbilityButtonsPC name swap (18 tracker moves, 2 name corrections)

Staged and gated; nothing is landed. This is PLAN4 agent A, round 12, and the second kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint
row and the sole owner of an RTTI vftable slot.
- For 15 rows, the slot's meaning comes from an agree_pdb override in a SIBLING class (a common base's slot, R11c) or a DERIVED class (R11c).
- For 3 rows, the slot's meaning comes from the PDBs' own TPI introducing-virtual slot (R11d).
- Two landed PC rows trade their swapped names (R11d item 1).
Rulings: R11b (bee34836b9), R11c (34559f751c), R11d.

- Gated on origin tip 37be1ba698 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B3_GATES_PASS` (run 5).
- **Queue subject:** `land: R11b sibling / derived / TPI-anchored letters-only name corrections and the CDrawAbilityButtonsPC Button / Position swap, 20 selves, 18 tracker moves (PLAN4 kit P4A_R11B3)`
- **Body:** `18 selves respelt in place onto their two-PDB virtual / access / const spellings (row-local models only), one binder (0x008E0780) and one reloc_bindings line follow 0x008DB460; 0x006579E0 / 0x00657AC0 trade the swapped GetAbilityButtonMapping / GetAbilityPositionMapping names (both PDBs' TPI: Button slot 5, Position slot 6). 18 tracker moves agree_unverified -> agree_pdb, 2 name corrections (agree_pdb -> agree_pdb). Placement: R11b + R11c (sibling / derived anchor) or R11d (TPI), proof table R11B_PROOF.tsv.`

**Tracker moves: 18**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker at step 8; the dry run is in `logs/TRACKER_DRY.txt`.
No address gains a spelling. The two swapped PC rows stay agree_pdb, so they are 0 moves and are counted as name corrections.

| kind | rows | moves |
|---|---:|---:|
| R11b + R11c sibling anchor (agree_pdb override of a common base's slot; base at offset 0, col 0) | 13 | 13 |
| R11b + R11c derived anchor | 2 (0x006B13D0; 0x008DB460 with binder 0x008E0780) | 2 |
| R11b + R11d TPI anchor (introducing slot equal in Ego_r and FableWin, plus a zero-shift witness) | 3 (0x00541230, 0x00B05A90, 0x00B18720) | 3 |
| R11d item 1 swap (0x006579E0 <-> 0x00657AC0) | 2 | 0 (name corrections) |
| per kit (P4A_R11B3) | 20 selves + 1 binder | 18 |

## Placement evidence (`R11B_PROOF.tsv`)
The proof table has these columns: address, class, vftable, slot, anchor kind, anchor address and symbol, common base and its slot body, the RTTI
bases' slot bodies, the reality check of every address, both PDBs' TPI slots, and the TPI witness.
- R11b tests 1, 2 and 4 hold for every row. The address sits in exactly one slot, in its own class's vftable and its derivatives, col 0. Every RTTI
  base has a different body or no slot. The r11 proof tables list every row as tier C, one line, no conflict.
- R11c, for sibling and derived anchors:
  1. Slot N exists in the common base's own vftable (`_purecall` 0x00BFEA08 in 9 of them).
  2. Base at offset 0, col 0.
  3. The R11c calibration (1,006 families with two or more agree_pdb bodies) shows no unexplained disagreement in these families. 0x008DB240's
     common base body 0x0073AC50 is the split_fixable CModeBase::FrameUpdate, whose binders spell `BaseFrameUpdate`: same method, a known split.
  4. No anchor was placed by R11b, and every anchor is outside the kit.
- R11d item 2: every row, base, common-base and anchor address is a landed row or `_purecall`. The bogus CTCBase "slot 28" (0x00646E45, the
  string "End") is dropped.
- R11d item 3: every anchor name is virtual in both PDBs.
- R11d item 4, the TPI rows: the hint's method is introduced at slot N with the same N in Ego_r.pdb and FableWin.pdb. The witness is an agree_pdb
  row not placed by R11b, in the same col-0 chain at slot >= N, whose TPI slot equals its retail slot. No witness at or below N is shifted.
  The TPI slots come from `tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb/` (the extracted TPI streams), and the
  values are copied into the proof table.
- The swap: both PDBs' TPI introduce CDrawAbilityButtons::GetAbilityButtonMapping at slot 5 (offset 20) and GetAbilityPositionMapping at slot 6
  (offset 24). The retail base bodies agree: 0x0064D593 Button at slot 5, 0x0064D5E1 Position at slot 6. Both PDBs' object order is Button, then
  Position. So PC slot 5 0x006579E0 is GetAbilityButtonMapping and slot 6 0x00657AC0 is GetAbilityPositionMapping. The old names were a guess
  from the returned values.

## Rows (20 selves + 1 binder in place; no source renamed, no shared header changed)
The lane probe `cmpall` gives BYTES EQ 21 / 21 against HEAD; the symbol diff is the respelt self only. The binder 0x008E0780's only change is the
callee relocation `?FrameUpdate@CModeDragonHover@NCreatureMode@@QAEXXZ -> ...UAEXXZ` (LEAFEQ map).

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | anchor (agree_pdb before the kit, outside the unit) | common base / its slot body | bases at the slot | TPI (R11d) | model change |
|---|---|---|---|---|---|---|---|---|
| 0x00692150 | `?GetHook@CActionEventTriggerParticle@NCreatureAction@@UBE?AVCCharString@@XZ` | `?GetHook@CActionEventTriggerParticle@NCreatureAction@@QAE?AVCCharString@@XZ` | NCreatureAction::CActionEventTriggerParticle 0x0125C0D8 slot 2 | sibling 0x006922A0 `?GetHook@CActionEventAddObject@NCreatureAction@@UBE?AVCCharString@@XZ` | NCreatureAction::CActionEventBase / 0x00BFEA08 | NCreatureAction::CActionEventBase:00bfea08 agree_std | R:[2] F:[2]; TPI_ANCHOR 00870e00@4 ?SetDataFromString@CActionEventTriggerParticle@NCreatureAction@@MAE_NA | `virtual` / access / const on the declaration only |
| 0x00692190 | `?GetHook@CActionEventCameraShake@NCreatureAction@@UBE?AVCCharString@@XZ` | `?GetHook@CActionEventCameraShake@NCreatureAction@@QAE?AVCCharString@@XZ` | NCreatureAction::CActionEventCameraShake 0x0125C0FC slot 2 | sibling 0x006922A0 `?GetHook@CActionEventAddObject@NCreatureAction@@UBE?AVCCharString@@XZ` | NCreatureAction::CActionEventBase / 0x00BFEA08 | NCreatureAction::CActionEventBase:00bfea08 agree_std | R:[2] F:[2]; TPI_ANCHOR 00870fc0@4 ?SetDataFromString@CActionEventCameraShake@NCreatureAction@@MAE_NABVCC | `virtual` / access / const on the declaration only |
| 0x006921D0 | `?GetHook@CActionEventSound@NCreatureAction@@UBE?AVCCharString@@XZ` | `?GetHook@CActionEventSound@NCreatureAction@@QAE?AVCCharString@@XZ` | NCreatureAction::CActionEventSound 0x0125C11C slot 2 | sibling 0x006922A0 `?GetHook@CActionEventAddObject@NCreatureAction@@UBE?AVCCharString@@XZ` | NCreatureAction::CActionEventBase / 0x00BFEA08 | NCreatureAction::CActionEventBase:00bfea08 agree_std | R:[2] F:[2]; no_witness | `virtual` / access / const on the declaration only |
| 0x00692210 | `?GetHook@CActionEventShot@NCreatureAction@@UBE?AVCCharString@@XZ` | `?GetHook@CActionEventShot@NCreatureAction@@QAE?AVCCharString@@XZ` | NCreatureAction::CActionEventShot 0x0125C13C slot 2 | sibling 0x006922A0 `?GetHook@CActionEventAddObject@NCreatureAction@@UBE?AVCCharString@@XZ` | NCreatureAction::CActionEventBase / 0x00BFEA08 | NCreatureAction::CActionEventBase:00bfea08 agree_std | R:[2] F:[2]; no_witness | `virtual` / access / const on the declaration only |
| 0x00692250 | `?GetHook@CActionEventExplosion@NCreatureAction@@UBE?AVCCharString@@XZ` | `?GetHook@CActionEventExplosion@NCreatureAction@@QAE?AVCCharString@@XZ` | NCreatureAction::CActionEventExplosion 0x0125C154 slot 2 | sibling 0x006922A0 `?GetHook@CActionEventAddObject@NCreatureAction@@UBE?AVCCharString@@XZ` | NCreatureAction::CActionEventBase / 0x00BFEA08 | NCreatureAction::CActionEventBase:00bfea08 agree_std | R:[2] F:[2]; TPI_ANCHOR 00871290@4 ?SetDataFromString@CActionEventExplosion@NCreatureAction@@MAE_NABVCCha | `virtual` / access / const on the declaration only |
| 0x00714F60 | `?DisplayText@CActionOverheadTalkToThing@NTCScriptedControl@@MAEXXZ` | `?DisplayText@CActionOverheadTalkToThing@NTCScriptedControl@@UAEXXZ` | NTCScriptedControl::CActionOverheadTalkToThing 0x012659FC slot 6 | sibling 0x007132C0 `?DisplayText@CActionTalkToThing@NTCScriptedControl@@MAEXXZ` | NTCScriptedControl::CActionTalkBase / 0x00BFEA08 | NTCScriptedControl::CActionTalkBase:00bfea08 agree_std | R:[6] F:[6]; no_witness | `virtual` / access / const on the declaration only |
| 0x00718D90 | `?GetActionName@CActionTalkedTo@NTCScriptedControl@@UBE?AVCCharString@@XZ` | `?GetActionName@CActionTalkedTo@NTCScriptedControl@@QAE?AVCCharString@@XZ` | NTCScriptedControl::CActionTalkedTo 0x0126580C slot 4 | sibling 0x00903640 `?GetActionName@CActionWait@NTCScriptedControl@@UBE?AVCCharString@@XZ` | CTCScriptedControl::CActionBase / 0x00BFEA08 | CTCScriptedControl::CActionBase:00bfea08 agree_std | R:[4] F:[4]; TPI_ANCHOR 00712000@5 ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ | `virtual` / access / const on the declaration only |
| 0x00759B40 | `?GetRHSet@CTCPhysicsRigidBody@@UBE?AVCRightHandedSet@@M@Z` | `?GetRHSet@CTCPhysicsRigidBody@@QBE?AVCRightHandedSet@@M@Z` | CTCPhysicsRigidBody 0x0126996C slot 71 | sibling 0x00723C80 `?GetRHSet@CTCPhysicsStandard@@UBE?AVCRightHandedSet@@M@Z` | CTCPhysicsBase / 0x006B1450 | CTCPhysicsBase:006b1450 standin | R:[73, 74] F:[73, 74]; no_own_slot | lead pad 0x68 -> 0x64 (the vptr) |
| 0x00787C34 | `?ResetTrap@CTCProjectileTrap@@MAEXXZ` | `?ResetTrap@CTCProjectileTrap@@QAEXXZ` | CTCProjectileTrap 0x0126B90C slot 31 | sibling 0x007884F5 `?ResetTrap@CTCMeleeTrap@@MAEXXZ` | CTCTrapBase / 0x00BFEA08 | CTCTrapBase:00bfea08 agree_std | R:[35] F:[35]; no_own_slot | `virtual` / access / const on the declaration only |
| 0x00787E12 | `?UpdateTrap@CTCProjectileTrap@@MAEXXZ` | `?UpdateTrap@CTCProjectileTrap@@QAEXXZ` | CTCProjectileTrap 0x0126B90C slot 29 | sibling 0x00788B0A `?UpdateTrap@CTCMeleeTrap@@MAEXXZ` | CTCTrapBase / 0x00BFEA08 | CTCTrapBase:00bfea08 agree_std | R:[33] F:[33]; no_own_slot | `virtual` / access / const on the declaration only |
| 0x008DB240 | `?FrameUpdate@CModeDragonLanded@NCreatureMode@@UAEXXZ` | `?FrameUpdate@CModeDragonLanded@NCreatureMode@@QAEXXZ` | NCreatureMode::CModeDragonLanded 0x012683A8 slot 3 | sibling 0x008DFF50 `?FrameUpdate@CModeChargeForcePush@NCreatureMode@@UAEXXZ` | CModeStandBase / 0x0073AC50 | CModeStandBase:0073ac50 split_fixable CTCCreatureModeManager::CModeBase:0073ac50 split_fixable | R:[3] F:[3]; TPI_ANCHOR 00739ea0@11 ?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ | local CModeBase: `void* _vptr` -> `virtual ~CModeBase();` (retail slot 0) |
| 0x00903570 | `?GetActionName@CActionPlayAnimation@NTCScriptedControl@@UBE?AVCCharString@@XZ` | `?GetActionName@CActionPlayAnimation@NTCScriptedControl@@QAE?AVCCharString@@XZ` | NTCScriptedControl::CActionPlayAnimation 0x0128D6F4 slot 4 | sibling 0x00903640 `?GetActionName@CActionWait@NTCScriptedControl@@UBE?AVCCharString@@XZ` | CTCScriptedControl::CActionBase / 0x00BFEA08 | CTCScriptedControl::CActionBase:00bfea08 agree_std | R:[4] F:[4]; TPI_ANCHOR 00712000@5 ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ | `virtual` / access / const on the declaration only |
| 0x006B13D0 | `?GetOffsetVector@CTCPhysicsBase@@MBE?AVC2DVector@@XZ` | `?GetOffsetVector@CTCPhysicsBase@@UBE?AVC2DVector@@XZ` | CTCPhysicsBase 0x0125D2C4 slot 28 | derived 0x00724D30 `?GetOffsetVector@CTCPhysicsStandard@@MBE?AVC2DVector@@XZ` | CTCPhysicsBase / 0x006B13D0 | - | R:[30] F:[30]; no_own_slot | `virtual` / access / const on the declaration only |
| 0x008DB460 | `?FrameUpdate@CModeDragonHover@NCreatureMode@@UAEXXZ` | `?FrameUpdate@CModeDragonHover@NCreatureMode@@QAEXXZ` | NCreatureMode::CModeDragonHover 0x0126845C slot 3 | derived 0x008E0780 `?FrameUpdate@CModeDragonFireBeam@NCreatureMode@@UAEXXZ` | NCreatureMode::CModeDragonHover / 0x008DB460 | CModeStandBase:0073ac50 split_fixable CTCCreatureModeManager::CModeBase:0073ac50 split_fixable | R:[3] F:[3]; TPI_ANCHOR 00739ea0@11 ?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ | local CModeBase: `void* _vptr` -> `virtual ~CModeBase();` (retail slot 0) |
| 0x00541230 | `?DeleteChild@CDynamicList@NUISystem@@UAEXK@Z` | `?DeleteChild@CDynamicList@NUISystem@@QAEXK@Z` | NUISystem::CDynamicList 0x01246E44 slot 148 | TPI introducing slot, both PDBs | - | - | R:[148] F:[148]; TPI_ANCHOR 00540e40@149 ?GetScrollingChildren@CDynamicList@NUISystem@@UAEAAV?$vector@PAVCCompo | `void* VTable` word removed; the slot-142 ResetPositions read goes through `*reinterpret_cast<ResetMethod**>(this)` (as P4A_R11B1 0x00541120) |
| 0x00B18720 | `?GetGUIName@CPSCAttractor@NParticleEngine@@UBE?AVCCharString@@XZ` | `?GetGUIName@CPSCAttractor@NParticleEngine@@QBE?AVCCharString@@XZ` | NParticleEngine::CPSCAttractor 0x012A04AC slot 6 | TPI introducing slot, both PDBs | - | NParticleEngine::CPSCBase:00bfea08 agree_std | R:[6] F:[6]; TPI_ANCHOR 00af2ae0@31 ?GetApproximateSplineLength@CPSCBase@NParticleEngine@@UAEMXZ | `virtual` / access / const on the declaration only |
| 0x009035F0 | `?GetActionName@CActionPlayCombatAnimation@NTCScriptedControl@@UBE?AVCCharString@@XZ` | `?GetActionName@CActionPlayCombatAnimation@NTCScriptedControl@@QAE?AVCCharString@@XZ` | NTCScriptedControl::CActionPlayCombatAnimation 0x0128D728 slot 4 | sibling 0x00903640 `?GetActionName@CActionWait@NTCScriptedControl@@UBE?AVCCharString@@XZ` | CTCScriptedControl::CActionBase / 0x00BFEA08 | CTCScriptedControl::CActionBase:00bfea08 agree_std | R:[4] F:[4]; TPI_ANCHOR 00712000@5 ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ | `virtual` / access / const on the declaration only |
| 0x00B05A90 | `?GetGUIName@CPSCRenderMesh@NParticleEngine@@UBE?AVCCharString@@XZ` | `?GetGUIName@CPSCRenderMesh@NParticleEngine@@QAE?AVCCharString@@XZ` | NParticleEngine::CPSCRenderMesh 0x0129F96C slot 6 | TPI introducing slot, both PDBs | - | NParticleEngine::CPSCBase:00bfea08 agree_std | R:[6] F:[6]; TPI_ANCHOR 00af2ae0@31 ?GetApproximateSplineLength@CPSCBase@NParticleEngine@@UAEMXZ | `virtual` / access / const on the declaration only |
| 0x006579E0 | `?GetAbilityButtonMapping@CDrawAbilityButtonsPC@NPlayerGui@@MAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z` | `?GetAbilityPositionMapping@CDrawAbilityButtonsPC@NPlayerGui@@MAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z` | NPlayerGui::CDrawAbilityButtonsPC 0x0125A7D8 slot 5 | TPI introducing slot, both PDBs | NPlayerGui::CDrawAbilityButtons / 0x0064D593 | - | Ego_r + FableWin: CDrawAbilityButtons GetAbilityButtonMapping 5, GetAbilityPositionMapping 6; base bodies 0064d593@5 Button, 0064d5e1@6 Position | definition name, Leaf and identity note swapped with 0x00657AC0 (the file keeps its name) |
| 0x00657AC0 | `?GetAbilityPositionMapping@CDrawAbilityButtonsPC@NPlayerGui@@MAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z` | `?GetAbilityButtonMapping@CDrawAbilityButtonsPC@NPlayerGui@@MAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z` | NPlayerGui::CDrawAbilityButtonsPC 0x0125A7D8 slot 6 | TPI introducing slot, both PDBs | NPlayerGui::CDrawAbilityButtons / 0x0064D5E1 | - | Ego_r + FableWin: CDrawAbilityButtons GetAbilityButtonMapping 5, GetAbilityPositionMapping 6; base bodies 0064d593@5 Button, 0064d5e1@6 Position | definition name, Leaf and identity note swapped with 0x006579E0 (the file keeps its name) |

- Tests: the behaviour tests of 0x00692210, 0x00B18720 and 0x009035F0 link the row's self through their own class declaration. Each declaration
  gains `virtual` / `const` to match the new self; the three tests are staged (FILES.tsv). The other tests are standalone.
- Binder 0x008E0780: its local CModeDragonHover model declares `virtual void FrameUpdate();`. The call stays the qualified (direct) base call.
  reloc_bindings has one replace line, `?FrameUpdate@CModeDragonHover@NCreatureMode@@QAEXXZ -> ...UAEXXZ` (target 0x008DB460, witness 0x008E0780).

## The PC swap and the vftable (coordinator condition)
- No reloc_bindings line binds either `?GetAbility{Button,Position}Mapping@CDrawAbilityButtonsPC...` name, so step 3d cannot catch a stale binder.
  The other landed CDrawAbilityButtonsPC / CDrawAbilityButtons sources were checked by hand.
- The vftable emitter `??_7CDrawAbilityButtonsPC` is the ctor 0x006579B0 (NPlayerGuiCDrawAbilityButtonsPC_CDrawAbilityButtonsPC_006579b0.cpp).
  Its model declares one placeholder virtual (`v00`) on each class. Slots 5 and 6 are not modelled (placeholders), so its object references
  neither PC name, and the swap changes nothing there. It is not an owner.
- The only other sources that name these methods are base-class rows: 0x0064AE80, 0x0064DB2B and 0x00651B04 (its slot comments). They call or
  declare `CDrawAbilityButtons::GetAbility*Mapping` (the base names, unchanged), never the PC names.
- The strict regrade WARNs STANDIN_LEAF on both rows, because the catalog name comes from the unchanged source file names. Ruling NAME-R1: no
  file rename, and no T3 line. The catalog / manifest / label relabel rides in P4A_R11B4 (with the 17 OnRemove rows).

## Not built (T3)
- 0x007E9360 `?OnSetInLimbo@CTCAvoidRegionExit@@UAEX_N@Z` (sibling anchor 0x0077CDD0): the nf299 same-TU stand-in trap, as 0x007E9410 in
  P4A_R11B1. One T3_ADD line.

## Tables
- reloc_bindings: 1 replace (above).
- self_symbols: 17 replaced in place, 3 added. Step 3c 1,021 -> 1,021, widened or new 0.
- descriptive_names: none. RESIDUAL_OK: 1 line. The old CModeDragonHover spelling appears as text in the two standalone behaviour tests
  (0x008E0780, 0x008DB460); no landed object defines or references it (step 3d census).

## Gates (`logs/land_check.log`, run 5)
- **1:** include_gate 24 paths, 0 includer lines, 0 not carried. **1e:** 0 gained warnings, 0 notes. HDR_AS_HEAD lists the 21 owners.
- **3:** 1 table line; multi-target unchanged. **3c:** 1,021 -> 1,021, widened or new 0.
- **3d:** 17 symbols leave the tables; 0 are still a live self. **3b:** residual binders 0 (with the RESIDUAL_OK line).
- **4:** 21 / 21 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf).
- **5:** pk_all EQ 16, NOADDR 92, **NEQ 0**; debt copies changed 0; 9 owner NEQ copies that their HEAD objects also have, unchanged.
  No-home copies gained: 0 stopping, 0 listed.
- **6:** vtgate2: 0 objects with a vftable.
- **6b:** strong-definition 0 clashes, 2 HEAD debt (judged by the link).
  - New-self definers: 0 outside objects define any of the 20 new selves.
  - S2_CST-2: 400 candidate objects read, 0 define a new self, outside copies listed 0.
- **7 / 7b:** in-place kit; owner link of 21 objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 21 / 21.
- **8:** moves 18 == expected 18; 0 addresses gain a spelling. **8b:** 1 T3 line added (0x007E9360).
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 0; outside copies listed 0; 3d uncleared 0.
- LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## Passed / failed / unopened per kind
| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11c sibling-anchored letters-only | 14 | 13 | 0 | 1 (0x007E9360, nf299: T3) |
| R11c derived-anchored letters-only (with binder) | 2 + 1 binder | 2 + 1 | 0 | 0 |
| R11d TPI-anchored letters-only | 3 | 3 | 0 | 0 |
| R11d swap | 2 | 2 | 0 | 0 |
| R11c / R11d signature rows (next kit) | 20 + 4 | - | - | 24 |

EXPECTED_MOVES.tsv: 18 lines (`agree_unverified -> agree_pdb`). RENAME.tsv is empty (no rename map).
