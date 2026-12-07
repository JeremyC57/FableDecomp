# BEH59 run nS2 (batch form, R56-2): 2 new tier-1 CAIStateGroup Allocs (lands AFTER rS2)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00901E45 | ?Alloc@CAIStateGroup_AvoidRegionExit@@SIPAVCAIStateGroupBase@@XZ | 0x20 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x0128AFC0 |
| 0x009027BF | ?Alloc@CAIStateGroup_MazeTutorialBattleUseShield@@SIPAVCAIStateGroupBase@@XZ | 0x24 | R1 implicit: ??0CAIStateGroup_MazeBase 0x00900720 + vptr | 0x0128C350 |
- Forms: the existing VIRTUAL_MODEL opt-ins (no header edit); UseShield copies the landed sibling RespondToLightning::Alloc 0x0090279B's preamble.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 2 / 2, no WARN. relocsym2 OK; objcheck9 bad 0 of 2 (with rS2's selves).
- vtgate2 with rS2 applied: GATE2 OK (at HEAD only the two rS2 slot-11 spellings are BAD).
- pk_all: NEQ 0. symeq: ??0 AvoidRegionExit = 0x008FE8F0, ??0 MazeBase = 0x00900720, ??1 CAIStateGroupBase = 0x008FD288; ??0 UseShield is EQ at 0x0090088F but that landed
  ctor row binds its base call as the stand-in ??0CAIStateGroupBehaviourBase@@QAE@XZ (as 0x0090082B, NAME_FIXES open line).
- Link (logs/LINK_R52.txt): LNK2005 ??0 AvoidRegionExit vs 0x008FE8F0, ??0 UseShield vs 0x0090088F, ??0 MazeBase vs 0x00900720: Option S, every one in FableWin's
  ai_brain_tables.obj (as nS1; HEAD precedent 0x0090279B in runs/nS1/logs).
- Tracker + witness on HEAD + rS2 + nS2: moves = rS2's 2 only; 4 / 4 RELOCATION_MATCH; 0 missing pairs; control 2 / 2. Derived: 9 proposed, 3 ??_E skipped.
