# P4A_F1C: F1B's T3 units and the F1-H1 vptr rows

PLAN4 agent A, round 11. This kit closes three of P4A_F1B's T3 units and folds in rows 1 to 3 of ruling F1-H1 (option a).
- The F1B units are the 0x008BFA60 trio with binder 0x00906050, the CTCPhysics ConstructFromParams pair, and 0x007327B0.
- Each row or unit was independently droppable. All of them passed.
- Result: 9 selves take their two-source PDB spellings, and one owner rides unchanged. There are four table replaces and one guarded
  header opt-in.

## Rows and evidence
| self | old self | new self (PDB, both name sets) | placement (R11) | binders / owners / model |
|---|---|---|---|---|
| 0x007E8460 | `?OnSerialise@CTCOwnedEntity@@QAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCOwnedEntity@@MAEXAAVCPersistContext@@_N@Z` | tier B + VSLOT CTCOwnedEntity slot 1 | row port onto engine/CTCOwnedEntity.h, which already declares it, and CTCBase's retail branch. Existing opt-ins only; no CThing.h edit. |
| 0x007D8140 | `?QuitMidGame@CTCTavernGameSpotTheAddition@@QAEXXZ` | `?QuitMidGame@CTCTavernGameSpotTheAddition@@UAEXXZ` | tier B + VSLOT slot 34 | row port onto engine/CTCTavernGameSpotTheAddition.h, which already declares it, with the opt-in set of the landed sibling 0x007D7C40 |
| 0x0077B0D0 | `?OnSerialise@CTCActivationTrigger@@QAEXAAVCPersistContext@@_N@Z` (Leaf) | `?OnSerialise@CTCActivationTrigger@@MAEXAAVCPersistContext@@_N@Z` | tier A | row port onto engine/CTCActivationTrigger.h PASS32 plus the new guarded opt-in (below). Owner 0x004D43B9 carried unchanged. |
| 0x007327B0 | `?Copy@CTCClock@@QAEXPBV1@@Z` | `?Copy@CTCClock@@UAEXABVCTCBase@@@Z` | tier B + VSLOT CTCClock slot 12 | the row's pre-existing CTCClock model now derives from CTCBase's polymorphic retail branch (F1B measured NEQ on the default branch, which has no vptr). `static_cast<const CTCClock&>(other)` has no adjustment. |
| 0x008BFA60 / 0x008BFAC0 / 0x008BFB20 | `??0CCreatureAction_Generic{Fire,Load,Aim}ProjectileWeapon@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `...@@QAE@AAVCThingCreatureBase@@0@Z` | tier B + CALLMATCH 0x00906050 (pos 1, 2 and 0 of 5) | Binder 0x00906050 passes `*GetCreature(), *(CThingCreatureBase*)GetTarget()`. The base call binds the existing A-form table line `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` (0x00857F30, witness 0x00906380), so the base self is not respelt (T3 below). |
| 0x00723570 | `?ConstructFromParams@CTCPhysicsStandard@@UAEXPAVCTCParamsBase@@@Z` | `...@@UAEXABVCTCParamsBase@@@Z` | tier B + VSLOT CTCPhysicsStandard slot 3 | qualified base call through the respelt base line (below) |
| 0x00759900 | `?ConstructFromParams@CTCPhysicsRigidBody@@UAEXPAVCTCParamsBase@@@Z` | `...@@UAEXABVCTCParamsBase@@@Z` | **tier C** (neither object order places it; f1_proof_r11) + RTTI vftable 0x0126996C (CTCPhysicsRigidBody) slot 3 = 0x00759900 (rtti-vtables.tsv), the CTCBase slot-3 ConstructFromParams | the second binder of the base line. It must follow the base respell or it would orphan. Placement basis flagged to the coordinator. |

- **Row 3 under F1-H1's four conditions:**
  1. The declaration overrides an existing base slot. Retail vtable 0x0123BBAC (RTTI CTCActivationTrigger) slot 1 is 0x0077B0D0.
     CTCBase's slot 1 is `OnSerialise(CPersistContext&, bool)` (engine/CTCBase.h retail branch). Both PDBs spell it `M` (protected
     virtual). No new slot.
  2. The vftable emitter is in the kit as an owner. Compiling the landed CTCActivationTrigger rows, the only object that defines
     `??_7CTCActivationTrigger@@6B@` is 0x004D43B9 (the ctor). 0x004D8655 and 0x004D8638 define none, and the orphan cache lists no
     other definer. 0x004D43B9 is an owner here, unchanged.
  3. vtgate2: 0x004D43B9 reads GATE2 OK (owner: HEAD verdict unchanged). VT_ACCEPT is empty.
  4. Step 4b followed the transitive includers: 4 includers via 2 headers (CTCActivationTrigger.h, CIsTriggerActivated.h). These are
     the kit row plus 0x007F7870 / 0x007F7E70 / 0x007F7EF0. 1 differs, the kit row only.
- 0x007F77C0 (CTCActivationReceptorBase.h), which F1-H1 lets ride under the same test, was not opened this round. Its C7-H1 T3 line
  (P4A_C7H) stands.
- Lane probes of the four virtual selves: their objects emit no vftable, and the undefined-symbol sets are unchanged from HEAD.
- **Vftable emitters not in the kit:** the landed `??_7` emitters of the VSLOT classes compile at HEAD. They are 0x004D7E46
  (CTCOwnedEntity), 0x00732780 (CTCClock), 0x00723F90 / 0x00723FD0 / 0x00724DE0 (CTCPhysicsStandard) and 0x0075A480 / 0x0075AA80
  (CTCPhysicsRigidBody), from the orphan-cache census. Step 3d shows 0 landed objects outside the kit reference any old spelling, so
  none of their slots names an old self and none changes.

## Shared header (guarded add-only opt-in, declaration only)
- `engine/CTCActivationTrigger.h` (claimed under F1-H1, b5fc6d240b): `FABLE_RETAIL_CTCACTIVATIONTRIGGER_ONSERIALISE`, inside the PASS32
  branch, declares the protected `virtual void OnSerialise(class CPersistContext& context, bool);` (0x0077B0D0).

## Table changes (reloc_bindings.tsv)
- replace the three trio ctor lines `...@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` -> `...@@QAE@AAVCThingCreatureBase@@0@Z` (targets
  0x008BFB20 / 0x008BFA60 / 0x008BFAC0, witness 0x00906050).
- replace `?ConstructFromParams@CTCPhysicsBase@@UAEXPAVCTCParamsBase@@@Z` -> `...@@UAEXABVCTCParamsBase@@@Z` (target 0x006AF700, witness
  0x00723570; 0x00759900 binds the same).

## Gates (run 3 at 44cc653b39: KIT_P4A_F1C_GATES_PASS)
- Run 1 stopped at 3b: 4 residual text hits. Each is in RESIDUAL_OK: the trio's default-ctor overloads (0x008BFA40 / 0x008BFAA0 /
  0x008BFB00), comments in seven CTCD*_Construct rows, and 0x006AF700's stand-in class. Run 2 passed every step to 8; EXPECTED_MOVES
  was then filled from its step-8 tracker output. Run 3: PASS.
- Step 1: include_gate clean. Step 1e: 0 gained warnings, 0 notes.
- Step 3: 4 replace lines, 0 misses. Multi-target 44 -> 44. self_symbols: 1 added, 8 replaced. Step 3c 1021 -> 1021.
- Step 3d: 9 symbols leave the tables; 0 landed objects outside the kit define or reference any.
- Step 4: regrade 11 / 11 strict (headers and leaf); HDR_AS_HEAD lists every row. `// Leaf:` lines completed on 7 files.
- Step 4b: 4 includers via 2 headers, 1 differs (the kit row only).
- Step 5: pk_all EQ 2, NEQ 0. No-home copies 0. Bookings 0.
- Step 6: vtgate2 4 objects (0x004D43B9 and the trio's ctors), all GATE2 OK (HEAD verdict unchanged). VT_ACCEPT empty.
- Step 6b: new-self definers (N4_TOOLS3) 0 of 9. Strong-definition pre-check: 0 clashes, 0 HEAD debt.
- Step 7d: LEAFEQ PASS for all 11 (0x00906050 with its three callee maps). Step 7b: owner link LNK2005 / LNK1169 lines 0 v HEAD 0, 0 gained.
- Step 8: moves 10, expected 10. 0 addresses gain a spelling outside EXPECTED_MOVES.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 0.

## Tracker moves (EXPECTED_MOVES = tracker step 8, measured)
10 moves:
- 9 agree_unverified -> agree_pdb: 0x007E8460, 0x007D8140, 0x0077B0D0, 0x007327B0, 0x008BFA60, 0x008BFAC0, 0x008BFB20, 0x00723570,
  0x00759900.
- 0x006AF700 split_unknown -> split_fixable. The table now binds the PDB name at the address while its self is still the stand-in
  (T3 below).

Per kind:
- F1-H1 rows: 3 passed (rows 1 to 3), 2 T3 (rows 4 and 5).
- F1B units: 3 passed (trio, ConstructFromParams pair, 0x007327B0).
- 0 failed. 0x007F77C0 unopened.

## T3 lines
- Fixed: F1B's lines for 0x008BFA60, 0x008BFAC0, 0x008BFB20, 0x00723570 and 0x007327B0 (T3_PORT_QUEUE lines 3223, 3224, 3225, 3234,
  3231) are closed by this kit. Strikes were asked of the coordinator; the kit does not edit the queue. Every row address was grepped;
  no other line names a row self.
- Added (T3_ADD.tsv, 4):
  - 0x0075D8F0 (F1-H1 row 4, unit / identity: the header puts slot 29 on CTCCameraPointGeneralCase, the PDBs on
    CTCCameraPointShapeActivationBase).
  - 0x00661FC0 (F1-H1 row 5: CThingCreatureBase.h with 1796 includers, plus a retail-chain port).
  - 0x00857F30 (residue: the base ctor self is still P-spelt; needs binder 0x0066A690).
  - 0x006AF700 (residue: the stand-in self under the respelt base line; needs a CTCPhysicsBase.h opt-in, 1371 includers).

## Landing
- **Queue subject:** `land: P4A_F1C nine F1 rows take their two-source PDB signatures (virtual overrides, references, const) with binder 0x00906050 and one guarded CTCActivationTrigger.h opt-in (10 moves)`
- **Body:** `Rows 1 to 3 of ruling F1-H1 (0x007E8460, 0x007D8140 and 0x0077B0D0, the last under the override-only test with its vftable emitter 0x004D43B9 as an owner), 0x007327B0 on CTCBase's retail branch, the 0x008BFA60 / 0x008BFAC0 / 0x008BFB20 ctor trio with binder 0x00906050, and the CTCPhysics ConstructFromParams pair 0x00723570 / 0x00759900 with the respelt base line respell to their Ego_r + FableWin names; four table lines are replaced, and F1-H1 rows 4 and 5 plus two unit residues go to T3. Gated at 44cc653b39, 10 tracker moves.`
