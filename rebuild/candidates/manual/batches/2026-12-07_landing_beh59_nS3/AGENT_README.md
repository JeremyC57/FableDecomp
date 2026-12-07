# BEH59 run nS3 (batch form, R56-2): 4 new tier-1 CAIStateGroup Allocs (lands AFTER rS3)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x0090272F | ?Alloc@CAIStateGroup_MazeShieldedChase@@SIPAVCAIStateGroupBase@@XZ | 0x20 | R1 implicit: ??0CAIStateGroup_MazeBase 0x00900720 + vptr | 0x0128C260 |
| 0x009033A4 | ?Alloc@CAIStateGroup_CreatureAdvanceInCover@@SIPAVCAIStateGroupBase@@XZ | 0x4C | R1 implicit: ??0CAIStateGroup_CreatureUseCoverBase 0x00902FB9 + vptr | 0x0128D4E4 |
| 0x009033E4 | ?Alloc@CAIStateGroup_CreatureTakeCover@@SIPAVCAIStateGroupBase@@XZ | 0x4C | as above | 0x0128D54C |
| 0x009034B5 | ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ | 0x4C | as above | 0x0128D64C |
- MazeShieldedChase needs no respell: its only non-agree slot, 12 = 0x009552C0, has no landed row and the header spells it in the PDB form
  (?Update@CAIStateGroup_MazeShieldedChase@@UAEXXZ, Ego_r + FableWin): vtgate2 NOTE, not BAD. Preamble: the landed Maze Allocs' (MAZE_TUTORIAL_PASS29 makes MazeBase's
  implicit ctor non-trivial, so it stays out of line as retail; without it the first grade inlined it: RELOC_CONFLICT).
- The Cover rows likewise need nothing for slot 23 = 0x00970DF0 (no landed row; PDB spelling in the header). Header: engine/CAIStateGroup_CreatureUseCoverBase.h gains the add-only
  FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL (the base ctor declared). Both PDBs mark that ctor compiler-generated, but the VIRTUAL_MODEL keeps its members as
  raw bytes, so the implicit ctor would inline (first grade: RELOC_CONFLICT to ??0CAIStateGroupBase); retail calls it out of line. R1 "if possible": the bytes need it.
  The precedent: engine/CAIStateGroup_GoToPub.h / ApprenticeHero.h declare their compiler-generated ctors for the same reason. RULINGS_NEEDED line 1 asks to confirm.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 4 / 4, no WARN. relocsym2 OK; objcheck9 bad 0 of 4 (with rS3's selves).
- vtgate2 with rS3 applied: GATE2 OK (every slot of all tables; slot 12 / 23 PDB NOTEs).
- pk_all: NEQ 0. symeq: the three Cover ??0 copies hash-equal their landed ctor rows (0x0090313F / 0x0090315B / 0x009031DE), ??0 MazeBase = 0x00900720, ??1 CAIStateGroupBase =
  0x008FD288; ??0 MazeShieldedChase is EQ at 0x009007C7 but that row binds the ??0CAIStateGroupBehaviourBase stand-in (NAME_FIXES open line).
- hdrcheck2: CHANGED engine/CAIStateGroup_CreatureUseCoverBase.h, every macro =same (the 14 moved asserts pinned with FABLE_STATIC_ASSERT_AT at their old lines);
  includer proof 42 / 42 SAME.
- Link: LNK2005 on each class's implicit ctor COMDAT vs its landed ctor row, and ??0 MazeBase vs 0x00900720: Option S (all 8 in FableWin ai_brain_tables.obj).
- Witness on HEAD + rS3 + nS3: 6 / 6 RELOCATION_MATCH; 0 missing pairs; control 3 / 3. Derived: 39 proposed, 13 skipped (??_E / ?v0N@ stand-ins).
- Note: the Cover ??_G copies call ??1CAIStateGroup_CreatureUseCoverBase@@MAE@XZ: rS3 makes it 0x00902F71's self.
