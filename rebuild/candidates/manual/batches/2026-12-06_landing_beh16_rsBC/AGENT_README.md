# runs/rsBC (agent BEH16): 0x004CC000's PDB name (slot-41 prerequisite) with its binder 0x004C8DA0
One unit (UNITS.tsv). Brief item 3 asked to search the three PDB sets for callee 0x004CC000's name first; the name is settled here so
the later slot-41 unit (0x004C8DA0 self -> UAE ECollideType) carries no made-up callee.
- 0x004CC000 ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z (FableWin 0x01CF94A0, one PDB set: used as proven; was the
  made-up ?AssignTarget_004cc000@CClass_004cc000@@QAEXPAVCBaseObject@@@Z, bound by its caller as the made-up
  ?OnThingCollision@CTCCollisionHandler_0xA8@@QAEXPAVCThing@@@Z). Three independent checks: the caller 0x004C8DA0 calls it on the
  interface-0xA8 component = TCI_BATTLE_CHARGE 168 (and calls ?SetThingCollisionPtr@CTCAssassinRush@@ on 0xA9 = TCI_ASSASSIN_RUSH);
  retail 0x004CC000 directly follows that AssassinRush function 0x004CBFB0 (same body without the StartTrailDelay test), as FableWin
  0x01CF94A0 follows 0x01CF9410; Ego_r.pdb CTCBattleCharge +0x24 = `CIntelligentPointer<CThing> CollidedThing`, the store target.
  Port (R522-7): the local CBaseIntelligentPointer / CIntelligentPointer stand-ins are replaced by engine/CIntelligentPointer.h
  (`CollidedThing = thing;` = converting ctor + _ASSIGN_DIRECT operator=), so the temporary's vftable is now
  ??_7?$CIntelligentPointer@VCThing@@@@6B@ (0x01238C6C, already bound there) instead of the multi-target ??_7CIntelligentPointer@@6B@
  (vtgate2: HEAD GATE2 BAD "retail vftable not found", new GATE2 OK). CTCBattleCharge stays a local model: engine/CTCBattleCharge.h
  is outside the BEH header set and declares no SetThingCollisionPtr (HEADER_REQUESTS line 2), so strict headers still warn here.
  The landed file name (CTCCollisionHandler0xA8_OnThingCollision_004cc000.cpp) should become CTCBattleCharge_SetThingCollisionPtr_.
- 0x004C8DA0 CThing::OnCollision (binder; self unchanged ?OnCollision@CThing@@QAEXJJJPAV1@@Z): the local stand-in struct
  CTCCollisionHandler_0xA8 { OnThingCollision } becomes `class CTCBattleCharge { SetThingCollisionPtr }`, name only. HEAD v new
  objects MAP_EQUAL (tools/objmap.py) under {OnThingCollision -> SetThingCollisionPtr, the row's GetInterface<T> helper COMDAT
  ??$GetInterface@UCTCCollisionHandler_0xA8@@... -> ??$GetInterface@VCTCBattleCharge@@...} (the helper is a defined local COMDAT, so
  no RENAME_MAP.tsv: the rename stage would reject a defined `new`; treat as a port). `// Leaf:` now the exact self.
- Grades (logs/vland_new.log): both RELOCATION_MATCH PASS, strict leaf, non-strict headers (both rows keep HEAD's local models:
  HEADER_POLICY under strict, as HEAD). HEAD tests are self-contained and unchanged.
- Gates: pk_all 0 NEQ (004cc000 EQ 2 NOADDR 3: CIntelligentPointer<CThing> dtor / SetPointer / ??_G COMDATs; 004c8da0 EQ 1 NOADDR 5 as
  HEAD); vtgate2 GATE2 OK x2; xcheck: every relocation symbol PDB-spelt and bound except PCurrentThingManager (unchanged) and the
  CVectorMap LowerBound helper (unchanged). TABLE_CHANGES: replace OnThingCollision -> SetThingCollisionPtr (target 004cc000, witness
  004c8da0); trksim: exactly EXPECTED_MOVES (004cc000 split_unknown -> agree_pdb), multi-target 22 -> 22.
- land_check pre: claim-only FAIL (logs/land_check_pre.log); the no-claim copy PASSes every stage (logs/land_check_pre_noclaim.log).
- Witness lines checked: reloc_bindings lines witnessed by 0x004C8DA0 are OnThingCollision (replaced by TABLE_CHANGES) and the AssassinRush SetThingCollisionPtr (still referenced); none witnessed by 0x004CC000.
