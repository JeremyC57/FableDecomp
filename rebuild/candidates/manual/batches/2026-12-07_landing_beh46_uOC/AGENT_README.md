# runs/uOC (agent BEH46, 2026-12-07): four AddAction -> PushAction callers onto the shared CCombatSequence / action headers, with the two out-of-line action ctors they call -- READY

6 rows, ACCEPT 6/6 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS). Independent of every other run (grades on HEAD alone).
Landing beh45 ruling 1 (the uLC2 binders); 0x00908C80, the fifth caller, is run uOC2.

| address | change | grade |
|---|---|---|
| 0x00906150 ?OnCreate@CCombatSequence_GenericLeader@@UAEXXZ | port (self unchanged): row-local CCountedPointer / CCombatAction_008bfb80 / CCombatSequenceBase_008b0650 -> CCombatSequence_GenericLeader.h + CCombatSequenceBase.h (_ACCESSORS: GetCreature / GetTarget / PushAction) + CCombatAction.h + CCreatureAction_GenericLeaderCommand.h (new declaration-only `_CTOR`) | RELOCATION_MATCH PASS |
| 0x00906380 ?OnCreate@CCombatSequence_BanditUnblockableAttack@@UAEXXZ | port (self unchanged): + CCreatureAction_UnblockableMidAttack.h (new `_CTOR`), LeapBack.h (`_INLINE_CTOR`), CombatIdle.h (`_MAZE`) | RELOCATION_MATCH PASS |
| 0x009092C0 ?OnCreate@CCombatSequence_WillPhysicalShield@@UAEXXZ | port + self respell QAEXXZ -> UAEXXZ (FableWin; the header's slot 1): existing PlayCombatAnimation (`+ JACK_STAGE2_UPDATE`) / CastPhysicalShieldSpell (`_CTOR`) opt-ins, CMainGameComponent.h GetConstantFPS | RELOCATION_MATCH PASS |
| 0x009093F0 ?OnCreate@CCombatSequence_WillPhysicalShieldNonMelee@@UAEXXZ | port (self unchanged), as 0x009092C0 | RELOCATION_MATCH PASS |
| 0x008BFB80 ??0CCreatureAction_GenericLeaderCommand@@QAE@AAVCThingCreatureBase@@0@Z | port + respell from the pointer form (Ego_r 0x008F7DD0 + FableWin 0x02A029D0), the uCT form | RELOCATION_MATCH PASS |
| 0x008BFBE0 ??0CCreatureAction_UnblockableMidAttack@@QAE@AAVCThingCreatureBase@@0@Z | port + respell from the pointer form (Ego_r 0x008F7E30 + FableWin 0x02A03130) | RELOCATION_MATCH PASS |

- **Headers** (`HEADERS/`, add-only, hdrcheck2 default and every macro `=same`, includer proof 12/12 SAME): CCreatureAction_GenericLeaderCommand.h,
  CCreatureAction_UnblockableMidAttack.h, CCreatureAction_VillagerBackOff.h (each a new declaration-only `_CTOR` inside the VIRTUAL_MODEL class; the one
  plain FABLE_STATIC_ASSERT after it pinned at its old line). VillagerBackOff's `_CTOR` is used by uOC2 (byte-identical copy there). None is in BRIEF_DEF37's set.
- **TABLE_CHANGES** (9): 2 replace (the made-up ctor binders -> the PDB reference forms the respelt ctor rows now carry: one spelling per address) and 7 delete
  (NativeView AddAction, `OnCreate@CCombatSequenceBase@@QAEXXZ`, the non-template `Reset@CCountedPointer@@...CCreatureActionBase`, WillPhysicalShield(NonMelee)
  AddAction / OnCreateBase x4): each emitted only by its witness (source survey of every retail caller of the target).
- **HAND_TABLE_CHANGES** (4 rewitness, witnesses outside the run): the 0x008B0650-family stand-ins `?AddAction@CCombatSequenceBase_008b0650@@...`,
  `?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ` and `?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z` (24 landed rows still emit them) move to 009062a0;
  `?Reset@?$CCountedPointer@VCCreatureActionBase@@@@...` (Ego_r spelling, COMDAT-folded with 0x00905FD0) moves to 009061e0. logs/wsweep.txt: only these 4 MISS.
- pk_all NEQ=0 on all 6; vtgate2 GATE2 OK 6/6; relocation symbols logs/relocs.txt (every `??` is new/delete, a bound PDB ctor, ConstantFPS, or a vtable);
  land_check pre (no-claim) PASS (logs/land_check_pre_noclaim.log). EXPECTED_MOVES (trksim2): 4 (0x008BFBE0 stays split: 0x00908E00's made-up
  `??0CCombatAction_008bfbe0@@...` line, not in this run).
- No T3 line retired (nf303 stays open: see NOTES.md). No DESCRIPTIVE_NAMES, no R522-7 (all ports).
