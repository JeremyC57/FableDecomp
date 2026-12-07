# BEH59 run nS1 (batch form, R56-2): 3 new tier-1 CAIStateGroup Allocs (lands AFTER rS1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x009025C7 | ?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ | 0xB0 | R1 implicit: ??0CAIStateGroup_GoToPub 0x00900173 + vptr | 0x0128BFC4 |
| 0x00901DC5 | ?Alloc@CAIStateGroup_SkillPractice@@SIPAVCAIStateGroupBase@@XZ | 0x30 | R1 implicit: ??0CAIStateGroup_ApprenticeHero 0x008FE862 + vptr | 0x0128AF1C |
| 0x00902777 | ?Alloc@CAIStateGroup_MazeTutorialBattleTeleport@@SIPAVCAIStateGroupBase@@XZ | 0x30 | R1 implicit: ??0CAIStateGroup_MazeBase 0x00900720 + vptr | 0x0128C2D8 |
- Forms: GameMaster on its existing header (every slot already PDB-spelt); SkillPractice has no header: in-row class on engine/CAIStateGroup_ApprenticeHero.h
  (the KidPlayHopscotch 0x0090243A no-header form), declaring its three PDB overrides; Teleport on a new add-only FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_VIRTUAL_MODEL
  opt-in (the NF325 form of the landed sibling RespondToLightning 0x0090279B, whose preamble the row copies).
- Blockers cleared: slot 3 0x0094C850, slot 14 0x0092B3E0, slot 1 0x00953FE0 were bound to made-up spellings; run rS1 respells them.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 3 / 3, no WARN (logs/vland_strict.log). relocsym2: operator new, the base ctor, the own vftable
  (logs/relocs.txt). objcheck9 (with rS1's selves): bad 0 of 3 (OBJCHECK9.txt).
- vtgate2 with rS1 applied (tools/vtsim.sh): GATE2 OK, every slot of all five tables (logs/vtgate2.txt). At HEAD only the three rS1 slots are BAD (logs/vtgate2_head.txt).
- pk_all (--row-length): NEQ 0 (PK_post.tsv). Gained pick-any copies with an address, symeq vs the landed objects (logs/symeq.txt): ??0 GameMaster = 0x0090032F, ??0 SkillPractice
  = 0x008FE8A6, ??0 MazeBase = 0x00900720, ??1 GoToPub = 0x008FDCCA, ??1 CAIStateGroupBase = 0x008FD288 (hash-equal). ??0 Teleport is EQ at 0x0090082B but its landed
  row's object differs by one relocation name: 0x0090082B binds its base call as the stand-in ??0CAIStateGroupBehaviourBase@@QAE@XZ (bound to 0x009009A7, not its retail
  callee 0x00900720): HEAD debt, NAME_FIXES open line. ??_G copies: no address (landed ??_G rows are free stand-ins); vtgate2 checks their bytes.
- hdrcheck2: CHANGED engine/CAIStateGroup_MazeTutorialBattleTeleport.h, default=same and =same for every existing macro; includer proof 6 / 6 SAME.
- Link (logs/LINK_R52.txt): LNK2005 on each class's implicit ctor COMDAT vs its landed ctor row (0x0090032F, 0x008FE8A6, 0x0090082B) and on ??0CAIStateGroup_MazeBase vs
  0x00900720. Option S (R48-1 / R57-1 / R58-1): FableWin puts every Alloc, ctor and ??_E / ??_G here, and MazeBase's ctor, in ai_brain_tables.obj
  (fablewin_obj_functions.tsv); HEAD's landed RespondToLightning Alloc 0x0090279B fails the same way vs 0x00900720 (logs/LINK_HEAD_precedent_0090279b.txt).
  0x008FE862 vs 0x008FD288 (??0ApprenticeHero) is a HEAD pair, not new.
- Tracker + witness on HEAD + rS1 + nS1 (logs/sim_S1): moves = rS1's 3 only; 6 / 6 RELOCATION_MATCH; control 5 / 5 reproduced. One missing pair:
  ??_7CIntelligentPointerThing@@6B@ (0x0094C850's row-local stand-in table, a made-up spelling, the same relocation at HEAD): not proposed.
  Derived slot lines: 21 proposed (DERIVED_TABLE_CHANGES_proposed.tsv: each symbol = the target's self in the simulated record, none multi-target);
  6 skipped (DERIVED_skipped.tsv: ??_E / ?v00@ and the stand-in line above).
