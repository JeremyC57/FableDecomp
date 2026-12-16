# PLAN4 kit P4A_R11B1: R11b's base-anchored letters-only rows, 31 selves take their two-source PDB virtual / access / const spellings (31 tracker moves)

Staged and gated; nothing is landed. This is PLAN4 agent A, round 12, and the first kit of the R11b family. The rows are C7 / F1 tier-C PDB-hint rows,
with no object-order placement. Each one is the sole owner of an RTTI vftable slot whose meaning a base class's agree_pdb body fixes. Rulings:
R11b (bee34836b9), R11c (34559f751c) and R11d.

- Gated on origin tip 0d90d0cb08 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B1_GATES_PASS` (run 2).
- **Queue subject:** `land: R11b base-anchored letters-only name corrections, 31 selves take their two-source PDB virtual / access / const spellings, 31 tracker moves (PLAN4 kit P4A_R11B1)`
- **Body:** `31 selves respelt in place (row-local models only: virtual / access / const on the declaration, the vptr data word replaced by the compiler's vptr, six rows on the existing FABLE_RETAIL_CTCBASE opt-in), no binder, no table line, no shared header changed; 31 tracker moves agree_unverified -> agree_pdb. Placement is R11b: two-PDB name + sole RTTI slot owner + a base agree_pdb anchor at the slot (R11B_PROOF.tsv). Each move is also a name correction onto the exact PDB spelling.`

**Tracker moves: 31**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker at step 8; the dry run is in `logs/TRACKER_DRY.txt`.
No address gains a spelling.

| tracker moves | count |
|---|---:|
| agree_unverified -> agree_pdb, R11b with a base anchor and an exact signature | 28 |
| agree_unverified -> agree_pdb, R11b with a base anchor that differs only in the access letter (R11c allows this; listed apart) | 3 (0x00729CF0, 0x00736AD0, 0x007AD880) |
| per kit (P4A_R11B1) | 31 |

## Placement (R11b, all four tests; proof table `R11B_PROOF.tsv`)
The proof table has these columns: address, class, vftable, slot, anchor kind, anchor address, anchor symbol, access letter, the RTTI bases' slot
bodies and the hint's PDB sets. It is made from `p4a/tv/rtti.tsv`, the RTTI vftable slot table, and `ghidra_out/rtti_bases.tsv`.
1. The address sits in exactly one slot, and only in vftables of the hint class or of classes whose RTTI hierarchy contains it. Each row is in its
   own class's vftable, one vftable per class, col_offset 0.
2. Every RTTI base at offset 0 either has a different body in that slot or ends before it (column "RTTI bases at the slot" below).
3. The slot's meaning rests on a BASE's body at the same slot, outside the unit. That body was agree_pdb before this kit, with the same method,
   parameters, `this` qualifier and return type.
   - Every anchor is a landed row or retail function start (R11d item 2).
   - Every anchor name is virtual in both PDBs (R11d item 3).
4. The r11 proof tables (`c7_proof_r11.tsv`, `f1_proof_r11.tsv`) list every row as tier C: no conflict, one line per address.
   The hint spelling is in both name sets (Ego_r.pdb, FableWin.pdb).

Calibration, under R11c: 1,006 slot families hold two or more agree_pdb bodies. They contain no unexplained disagreement that touches these rows.
The CTCBase slot 2 OnRemove / FinalCleanup case and the CDrawAbilityButtonsPC swap are handled outside this kit.

## Rows (31 owners in place, all respelt selves; no binder, no source renamed, no shared header changed)
Every change is to the row-local class model, or to the row's opt-in of the existing retail CTCBase branch. The function bytes are unchanged: the
lane probe `cmpall` gives BYTES EQ 31 / 31 against HEAD, and the symbol diff is the respelt self only, with no new `??_7` / RTTI symbol. Adding
`virtual` gives a model a vptr, so the vptr data word goes, or a pad-only local base becomes polymorphic. For that base, this kit declares the
retail slot-0 virtual destructor (`virtual ~Base();`) rather than a placeholder slot name.

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | RTTI bases at the slot | anchor (agree_pdb before the kit) | model change |
|---|---|---|---|---|---|---|
| 0x00541120 | `?RemoveChild@CDynamicList@NUISystem@@UAEXK@Z` | `?RemoveChild@CDynamicList@NUISystem@@QAEXK@Z` | NUISystem::CDynamicList 0x01246E44 slot 64 | NUISystem::CChangingStateComponent:00533bc0 agree_pdb NUISystem::CComponent:00533bc0 agree_pdb ; no slot: NUISystem::CUIInterface | base 0x00533BC0 `?RemoveChild@CComponent@NUISystem@@UAEXK@Z` | `void* VTable` word removed; the slot-142 ResetPositions read goes through `*reinterpret_cast<ResetMethod**>(this)` |
| 0x005B5CF8 | `?GetItemDescription@CTCInventoryClothing@@UBEXAAVCWideString@@J_N@Z` | `?GetItemDescription@CTCInventoryClothing@@QAEXAAVCWideString@@J_N@Z` | CTCInventoryClothing 0x0124356C slot 78 | NInventory::CTCInventoryBase:005bc6b3 agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x005BC6B3 `?GetItemDescription@CTCInventoryBase@NInventory@@UBEXAAVCWideString@@J_N@Z` | `virtual` / access / const on the declaration only |
| 0x005CB742 | `?ReturnAllConfiscatedItems@CTCInventoryWeapons@@UAEXXZ` | `?ReturnAllConfiscatedItems@CTCInventoryWeapons@@QAEXXZ` | CTCInventoryWeapons 0x01253FF4 slot 73 | NInventory::CTCInventoryBase:005bf91a agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x005BF91A `?ReturnAllConfiscatedItems@CTCInventoryBase@NInventory@@UAEXXZ` | `virtual` / access / const on the declaration only |
| 0x00646010 | `?DrawStatBarOnLeft@CCrimeStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | `?DrawStatBarOnLeft@CCrimeStatBar@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | NPlayerGui::CCrimeStatBar 0x0125A748 slot 0 | NPlayerGui::CStatBar:00646762 agree_pdb NPlayerGui::CStatBase:00bfea08 agree_std | base 0x00646762 `?DrawStatBarOnLeft@CStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVC` | `virtual` / access / const on the declaration only |
| 0x00646C44 | `?DrawStatBarOnLeft@CMultiStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | `?DrawStatBarOnLeft@CMultiStatBar@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | NPlayerGui::CMultiStatBar 0x0125A758 slot 0 | NPlayerGui::CStatBar:00646762 agree_pdb NPlayerGui::CStatBase:00bfea08 agree_std | base 0x00646762 `?DrawStatBarOnLeft@CStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVC` | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x0066B040 | `?OnInitialActivate@CTCSoundPlayer@@UAEXXZ` | `?OnInitialActivate@CTCSoundPlayer@@QAEXXZ` | CTCSoundPlayer 0x0125B1C4 slot 6 | CTCBase:00686870 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686870 `?OnInitialActivate@CTCBase@@UAEXXZ` | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x0066BBF0 | `?FrameUpdate@CTCSoundPlayer@@UAEXXZ` | `?FrameUpdate@CTCSoundPlayer@@QAEXXZ` | CTCSoundPlayer 0x0125B1C4 slot 9 | CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x006CEFE0 | `?OnCreate@CTCWife@@UAEXXZ` | `?OnCreate@CTCWife@@QAEXXZ` | CTCWife 0x0125ED5C slot 4 | CTCBase:00686850 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686850 `?OnCreate@CTCBase@@UAEXXZ` | own `void* __vftable` word removed; the empty local CTCBase model made polymorphic (`virtual ~CTCBase();`, retail slot 0) |
| 0x006E0FA0 | `?OnDie@CTCDParticleEmitter@@UAEXXZ` | `?OnDie@CTCDParticleEmitter@@QAEXXZ` | CTCDParticleEmitter 0x0125FEEC slot 13 | CTCDriverBase:006868e0 agree_pdb CTCBase:006868e0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868E0 `?OnDie@CTCBase@@UAEXXZ` | lead `int m0` (the vptr word) removed |
| 0x00725060 | `?ApplyControlledAcceleration@CTCPhysicsControlled@@UAEXABVC3DVector@@M@Z` | `?ApplyControlledAcceleration@CTCPhysicsControlled@@QAEXABVC3DVector@@M@Z` | CTCPhysicsControlled 0x0126616C slot 82 | CTCPhysicsStandard:006b1310 agree_pdb CTCPhysicsBase:006b1310 agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x006B1310 `?ApplyControlledAcceleration@CTCPhysicsBase@@UAEXABVC3DVector@@M@Z` | local CTCPhysicsBase: `void* __vftable` -> `virtual ~CTCPhysicsBase();` (retail slot 0) |
| 0x00729CF0 | `?OnSerialise@CTCActionUseScriptedHook@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCActionUseScriptedHook@@QAEXAAVCPersistContext@@_N@Z` | CTCActionUseScriptedHook 0x0126664C slot 1 | CTCBase:00686960 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686960 `?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z` (access letter differs: R11c allows) | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x0072C370 | `?FrameUpdate@CTCSpecialAbilities@@UAEXXZ` | `?FrameUpdate@CTCSpecialAbilities@@QAEXXZ` | CTCSpecialAbilities 0x0126683C slot 9 | CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x00736AD0 | `?OnInitialActivate@CTCCombat@@EAEXXZ` | `?OnInitialActivate@CTCCombat@@UAEXXZ` | CTCCombat 0x0126724C slot 6 | CTCBase:00686870 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686870 `?OnInitialActivate@CTCBase@@UAEXXZ` (access letter differs: R11c allows) | `virtual` / access / const on the declaration only |
| 0x0074F080 | `?OnDie@CTCContainerRewardHero@@UAEXXZ` | `?OnDie@CTCContainerRewardHero@@QAEXXZ` | CTCContainerRewardHero 0x01269424 slot 13 | CTCContainer:006868e0 agree_pdb CTCBase:006868e0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868E0 `?OnDie@CTCBase@@UAEXXZ` | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x0075CAD0 | `?UpdateActiveCameraPosition@CTCCameraPointTrack@@MAEXXZ` | `?UpdateActiveCameraPosition@CTCCameraPointTrack@@QAEXXZ` | CTCCameraPointTrack 0x0123B0E4 slot 34 | CTCCameraPointShapeActivationBase:004d3a32 agree_pdb CTCCameraPointDefinitionBase:004d3a32 agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x004D3A32 `?UpdateActiveCameraPosition@CTCCameraPointDefinitionBase@@MAEXXZ` | own `void* __vftable` word removed; the empty local CTCBase model made polymorphic (`virtual ~CTCBase();`, retail slot 0) |
| 0x0075D320 | `?OnSerialseLeaf@CTCCameraPointScripted@@UAEXAAVCPersistContext@@@Z` | `?OnSerialseLeaf@CTCCameraPointScripted@@QAEXAAVCPersistContext@@@Z` | CTCCameraPointScripted 0x01269C84 slot 33 | CTCCameraPointDefinitionBase:004d3a2f agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x004D3A2F `?OnSerialseLeaf@CTCCameraPointDefinitionBase@@UAEXAAVCPersistContext@@@Z` | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x0075DC60 | `?GetActiveCameraPosition@CTCCameraPointTrack@@MBE?AVC3DVector@@XZ` | `?GetActiveCameraPosition@CTCCameraPointTrack@@QBE?AVC3DVector@@XZ` | CTCCameraPointTrack 0x0123B0E4 slot 35 | CTCCameraPointShapeActivationBase:0075c1e0 agree_pdb CTCCameraPointDefinitionBase:0075c1e0 agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x0075C1E0 `?GetActiveCameraPosition@CTCCameraPointDefinitionBase@@MBE?AVC3DVector@@XZ` | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x00775B20 | `?OnInitialActivate@CTCShop@@UAEXXZ` | `?OnInitialActivate@CTCShop@@QAEXXZ` | CTCShop 0x0126A94C slot 6 | CTCBase:00686870 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686870 `?OnInitialActivate@CTCBase@@UAEXXZ` | lead pad 0x50 -> 0x4C (the vptr) |
| 0x007828E0 | `?FrameUpdate@CTCBoastingArea@@UAEXXZ` | `?FrameUpdate@CTCBoastingArea@@QAEXXZ` | CTCBoastingArea 0x0126B314 slot 9 | CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | own `void* __vftable` word removed; the empty local CTCBase model made polymorphic (`virtual ~CTCBase();`, retail slot 0) |
| 0x00782A90 | `?OnKill@CTCBoastingArea@@UAEXXZ` | `?OnKill@CTCBoastingArea@@QAEXXZ` | CTCBoastingArea 0x0126B314 slot 14 | CTCBase:006868f0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868F0 `?OnKill@CTCBase@@UAEXXZ` | own `void* __vftable` word removed; the empty local CTCBase model made polymorphic (`virtual ~CTCBase();`, retail slot 0) |
| 0x007AD880 | `?OnCreate@CTCAIScratchpad@@EAEXXZ` | `?OnCreate@CTCAIScratchpad@@QAEXXZ` | CTCAIScratchpad 0x0126D07C slot 4 | CTCBase:00686850 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686850 `?OnCreate@CTCBase@@UAEXXZ` (access letter differs: R11c allows) | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x007BDB66 | `?OnCollision@CTCShotDefinitionNymphFun@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z` | `?OnCollision@CTCShotDefinitionNymphFun@NThingShot@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z` | NThingShot::CTCShotDefinitionNymphFun 0x01240E3C slot 28 | NThingShot::CTCShotDefinitionProjectile:007bf510 agree_pdb NThingShot::CTCShotDefinitionBase:007bf510 agree_pdb CTCBase:00646e45  ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x007BF510 `?OnCollision@CTCShotDefinitionBase@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@` | `virtual` / access / const on the declaration only |
| 0x007DA360 | `?FrameUpdate@CTCTavernGameCardBlackjack@@UAEXXZ` | `?FrameUpdate@CTCTavernGameCardBlackjack@@QAEXXZ` | CTCTavernGameCardBlackjack 0x0126F8F4 slot 9 | CTCTavernGameCardBase:008f1d40 split_fixable CTCTavernGame:005eb9e0 split_fixable CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | `virtual` / access / const on the declaration only |
| 0x007E0750 | `?FrameUpdate@CTCHeroSpecialMovement@@UAEXXZ` | `?FrameUpdate@CTCHeroSpecialMovement@@QAEXXZ` | CTCHeroSpecialMovement 0x0126FE3C slot 9 | CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x007E1DF0 | `?OnCreate@CTCCarriedActionUseRead@@UAEXXZ` | `?OnCreate@CTCCarriedActionUseRead@@QAEXXZ` | CTCCarriedActionUseRead 0x01240834 slot 4 | CTCCarriedActionUseBase:007eac10 agree_pdb CTCActionUseBase:007eac10 agree_pdb CTCBase:00686850 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x007EAC10 `?OnCreate@CTCActionUseBase@@UAEXXZ` | lead `_pad0[0x4]` (the vptr) removed |
| 0x007E2F00 | `?FrameUpdate@CTCWobble@@UAEXXZ` | `?FrameUpdate@CTCWobble@@QAEXXZ` | CTCWobble 0x0123DF34 slot 9 | CTCBase:006868a0 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x006868A0 `?FrameUpdate@CTCBase@@UAEXXZ` | `virtual` / access / const on the declaration only |
| 0x007F8540 | `?LeafUpdate@CTCCreatureItemLevitationHero@@MAEXXZ` | `?LeafUpdate@CTCCreatureItemLevitationHero@@UAEXXZ` | CTCCreatureItemLevitationHero 0x0124167C slot 31 | CTCCreatureItemLevitationBase:004de6ec agree_pdb ; no slot: CTCBase, CBaseClassNonCopyable, CBaseClass | base 0x004DE6EC `?LeafUpdate@CTCCreatureItemLevitationBase@@MAEXXZ` | `virtual` / access / const on the declaration only |
| 0x00800A60 | `?OnSerialise@CTCPreCalculatedNavigationRoute@@MAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCPreCalculatedNavigationRoute@@QAEXAAVCPersistContext@@_N@Z` | CTCPreCalculatedNavigationRoute 0x01242444 slot 1 | CTCBase:00686960 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686960 `?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z` | `#define FABLE_RETAIL_CTCBASE` before engine/CTCBase.h (existing opt-in: the polymorphic retail CTCBase replaces the flat branch's vptr word) |
| 0x008026A0 | `?OnInitialActivate@CTCTargetingPlayer@@UAEXXZ` | `?OnInitialActivate@CTCTargetingPlayer@@QAEXXZ` | CTCTargetingPlayer 0x0124280C slot 6 | CTCTargetingBase:007f59c0 split_unknown CTCBase:00686870 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686870 `?OnInitialActivate@CTCBase@@UAEXXZ` | local CTCTargetingAI: `void* __vftable` -> `virtual ~CTCTargetingAI();` (retail slot 0) |
| 0x0080C3C0 | `?OnInitialActivate@CTCDExplosion@@UAEXXZ` | `?OnInitialActivate@CTCDExplosion@@QAEXXZ` | CTCDExplosion 0x01242A54 slot 6 | CTCDriverBase:00686870 agree_pdb CTCBase:00686870 agree_pdb ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x00686870 `?OnInitialActivate@CTCBase@@UAEXXZ` | own `void* __vftable` data word removed (the compiler places the vptr) |
| 0x00AF15B0 | `?Close@CParticleDataBank@NParticleEngine@@UAEXXZ` | `?Close@CParticleDataBank@NParticleEngine@@QAEXXZ` | NParticleEngine::CParticleDataBank 0x0129F38C slot 5 | CBankFileAsync:009d58a0 agree_pdb CBankFile:009ce360 split_fixable ; no slot: CBaseClassNonCopyable, CBaseClass | base 0x009D58A0 `?Close@CBankFileAsync@@UAEXXZ` | local CBankFile made polymorphic (`virtual ~CBankFile();`, pad 0x164 -> 0x160) |

## Dropped after gate run 1 (one build round, then T3)
- 0x007E9410 `?OnKill@CTCAvoidRegionExit@@UAEXXZ` (vftable 0x0123EFAC slot 14, base CTCBase 0x006868F0). To make the row-local CTCBase_Calls model
  polymorphic, the row's same-TU stand-in bodies must change. Run 1 shows pk_all NEQ gained 3 (0x007E9250, 0x007E99F0, 0x007E9AE0). The row is
  already in nf299's stay-off set. One T3_ADD line (port: the nf299 stand-ins first).
- Not opened (R11b PASS, other kits): 19 + 1 base-anchored signature rows (P4A_R11B2), 37 sibling / derived-anchored rows (P4A_R11B3, R11c / R11d).

## Tables
- reloc_bindings: no line. No table line names an old or new spelling, and the census lists no binder of the 31 old spellings.
- self_symbols: 25 lines respelt in place, 6 added (rows with no line; their grade comes from reloc_audit). Step 3c: 1,021 -> 1,021, widened or new 0.
- descriptive_names: none (every placement is two-source). RESIDUAL_OK: none (step 3b: residual binders 0).

## Gates (`logs/land_check.log`, run 2)
- **1:** include_gate 31 paths, 0 includer lines, 0 not carried.
- **1e:** 0 gained warnings, 5 notes (`logs/HDR_GATE.txt`): the `virtual ~CTCBase();` / `virtual ~CBankFile();` lines in the row-local models
  of 0x006CEFE0, 0x0075CAD0, 0x007828E0, 0x00782A90 and 0x00AF15B0. HDR_AS_HEAD lists the 31 rows, whose row-local models HEAD already has, as in
  P4A_F1A.
- **3:** 0 table lines; multi-target unchanged.
- **3c:** 1,021 -> 1,021, widened or new 0; 31 respelt selves, 0 descriptive lines on an old spelling.
- **3d:** 25 symbols leave the tables; 0 are still a live self. **3b:** residual binders 0.
- **4:** 31 / 31 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf). 4b: no header staged.
- **5:** pk_all EQ 18, NOADDR 127, **NEQ 0**; debt copies changed 0; 6 owner NEQ copies that their HEAD objects also have, unchanged.
  - No-home copies gained: 0 stopping, 2 listed (unbooked, unreached; `logs/NOHOME_gained.txt`): pick-any `CThing::GetTC<CTCInterface29>`
    (0x0072C370) and `CThing::PeekTC<const CTCRewardsHandled>` (0x0074F080).
- **6:** vtgate2: 0 objects with a vftable; 0 VT_ACCEPT lines.
- **6b:** strong-definition 0 clashes, 2 HEAD debt (judged by the link).
  - New-self definers (N4_TOOLS3): 0 outside objects define any of the 31 new selves.
  - S2_CST-2: 930 candidate objects read, 0 define a new self, outside copies listed 0.
- **7 / 7b:** in-place kit; owner link of 31 new objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 31 / 31.
- **8:** moves 31 == expected 31; 0 addresses gain a spelling. **8b:** 1 T3 line added (0x007E9410).
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 2 (above); outside copies listed 0; 3d uncleared 0.
- Multi-target unchanged; step 3c 1,021 -> 1,021. LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## Passed / failed / unopened per kind
| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11b base-anchored letters-only (this kit) | 32 | 31 | 1 (0x007E9410, T3) | 0 |
| R11b base-anchored signature / split (P4A_R11B2) | 20 | - | - | 20 |
| R11b sibling / derived-anchored (P4A_R11B3) | 37 | - | - | 37 |

## T3
- Added: 1, 0x007E9410 (above). Fixed: none.
- T3 lines that name a kit address as a binder of another address are left untouched: nf289 (0x005CB742), nf396 (0x00646C44), nf357 (0x0066B040),
  nf306 (0x007AD880), nf311 (0x007BDB66, 0x0080C3C0), nf288 (0x007DA360), nf294 (0x00AF15B0). Each concerns another row.

EXPECTED_MOVES.tsv: 31 lines (`agree_unverified -> agree_pdb`). RENAME.tsv is empty (no rename map).
