# BEH60 run nB1 (batch form, R56-2): new tier-1 0x008FF88E CAIStateGroup_BirdFlyToFood::Alloc (lands AFTER rB1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x008FF88E | ?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ | 0x34 | R1 implicit: ??0CAIStateGroup_FlyingThingBase 0x009126C0 + vptr | 0x0128961C |
- Form: the landed SmallBirdWander::Alloc 0x008FF84E (class declared in the row over engine/CAIStateGroup_FlyingThingBase.h with _CTOR); no header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rB1's self).
- vtgate2 with rB1 applied: GATE2 OK. At HEAD only slot 1 (the rB1 spelling) is BAD.
- pk_all: NEQ 0. symeq: ??0CAIStateGroup_BirdFlyToFood = 0x008FD84E; ??1CAIStateGroupBase = 0x008FD288.
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_BirdFlyToFood vs 0x008FD84E: Option S (both in FableWin ai_brain_tables.obj, evidence/OPTION_S_fablewin.tsv).
- Tracker + witness on HEAD + rB1 + nB1: moves = rB1's 1 only; 2 / 2 RELOCATION_MATCH; 0 missing pairs. Derived: 3 proposed, ??_E skipped.
