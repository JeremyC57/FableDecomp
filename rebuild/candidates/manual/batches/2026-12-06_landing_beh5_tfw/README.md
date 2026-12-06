# BEH5: runs tfw + spiritinit, batches b1-b3 (24 rows), three CCreatureAction headers (2026-12-06, Account A)

**Headers** (agent BEH5 overlay, bases unchanged at HEAD since 6b5c032344, every pre-existing line kept): CAIStateGroup_OpinionReactionRoot.h
(BEH4's `_GREETEDTHING`), CCreatureAction_GiveItemToThing.h (`_CTOR`, size 0xB8), CQ_OpeningGraveyardSecretPassageScript.h
(`_CSECRETPASSAGESKELETON_ALLOC_INCLASS`), and two **new** headers for DEF3: engine/CCreatureAction_Talk.h (0xB0) and
CCreatureAction_ThrowGameObject.h (0xB4) (sizes from retail Clone's `push`, members and access from Ego_r, names in Ego_r + FableWin;
they bind the landed ctor selves 0x0062E020 / 0x0062D890). The 85 landed includers regrade MATCH 16 / RELOCATION_MATCH 69, all PASS.

**Runs** (land_check pre / land / relabel / tracker / pk / rename / witness, `checks/`):
- **tfw:** 0x0097DCB0 -> `?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@V?$CIntelligentPointer@$$CBVCThing@@@@_N@Z`
  (queued land1011bb), rename-only per the BEH4 ruling: the row-local stand-in renamed to the explicit specialization `CIntelligentPointer<const CThing>`,
  `v00()` kept; leaf raw-equal 674/674; strict HEADER_POLICY as at HEAD. Debt: this object's vftable COMDAT has 2 slots where retail 0x01237F1C has 1
  (port onto engine/CIntelligentPointer.h). pk: two DeleteData NEQ also NEQ in HEAD (debt).
- **spiritinit:** 0x008545F0 -> `?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ`, ported onto CCreatureAction_SpiritAttack.h (the ctorref `_CTOR` opt-in) +
  CCreatureActionBase.h `_FULL_MEMBERS`: `_SpiritHelper` -> `CCreatureActionBase::Initialise()`, `g_spiritMul` -> the literal 0.7f (`__real@3f333333`;
  FableWin names its debug twin `__real@3fe6666660000000`), `field10` -> TotalTime. HEADER_POLICY -> RELOCATION_MATCH, 0 WARN. Table: delete the two
  stand-in lines (the agent wrote `remove`; the coordinator changed the verb to `delete`, which apply_table knows). **T3_PORT_QUEUE nf319 / nf322 / nF325
  for 0x008545F0 removed** (each asked for exactly this body port). descriptive_names.tsv: `01255318 ?g_spiritMul@@3MA` removed (only this row emitted it).
  Landing note: the first `land` landed the row and then failed on the unknown verb; the coordinator restored the row's source and self_symbols line
  to HEAD and re-ran `land` clean.
- **Tracker:** the 4 expected moves (0x0097DCB0 split_fixable, 0x008545F0 rtti_identified, 0x00694D10 split_fixable -> agree_pdb; 0x01255318
  agree_descriptive -> gone). land_check reports the last one as both "not expected" and "expected, not observed" (its None column, BEH5 ruling 4):
  accepted by hand.

**Batches** (`../2026-12-06_landing_beh5_b1`): 24 rows, RELOCATION_MATCH strict, tests passing.
- b1: BEH4's 22 OpinionReactionRoot updates (17 animation updates + RespectfulGreet / FriendlyGreet / Dismiss / Cower / CheerLarge), BEST AFTER tfw.
  0x00983770's RELOC_NAME WARN accepted (BEH4 ruling 4: folded COMDAT 0x007C2930, spelling already bound by landed 0x00955C90).
- b2: PointUpdate 0x009866C0 (`C2DBOXI_RADIUS_INITIALIZERS`); 0x013BC3AC = `?POINT_CALL_FRIEND_DISTANCE@@3MB`, a const float in both PDBs
  (FableWin address-proven through its own PointUpdate): a proven name, no descriptive line.
- b3: NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Alloc 0x00DC3D70, in-class form.
- Object check: every external a PDB spelling, already bound, or the `// Leaf:` of the landed row at its address (`??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z`
  = 0x0048A4F0, SetGreetedThingReactingTo = 0x0095F830, the CSecretPassageSkeleton ctor = 0x00DC3DF0). New bindings 0x0095F7D0, 0x0095F830, 0x00DC3DF0,
  0x013BC3AC; no address gains a second spelling.

## Rulings on BEH5's questions
1. spiritinit: yes, pull the three T3 lines and drop the descriptive line (done above).
2. b2 / b3 HAND_TABLE_CHANGES: the bindings were added by vland at landing; nothing left to apply.
3. CTCWife: yes, queued as `PRIORITY beh5` (0x006CEEF0, 0x006CED50) with the Talk / ThrowGameObject deleting-dtor selves (0x0062E0B0, 0x0062D920).
4. The None-column tracker line: accepted by hand (above).
