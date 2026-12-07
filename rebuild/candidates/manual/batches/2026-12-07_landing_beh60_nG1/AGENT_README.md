# BEH60 run nG1 (batch form, R56-2): new tier-1 0x00900FFA CAIStateGroup_CreatureGoUnderground::Alloc (lands AFTER rG1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00900FFA | ?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ | 0x14 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x0128A5D8 |
- Form: class declared in the row (no header), as its landed siblings; no header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rG1's self).
- vtgate2 with rG1 applied: GATE2 OK. At HEAD only slot 11 (the rG1 spelling) is BAD.
- pk_all: NEQ 0. symeq: ??0CAIStateGroup_CreatureGoUnderground = 0x008FE30C; ??1CAIStateGroupBase = 0x008FD288.
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_CreatureGoUnderground vs 0x008FE30C: Option S (both in FableWin ai_brain_tables.obj, evidence/OPTION_S_fablewin.tsv).
- Tracker + witness on HEAD + rG1 + nG1: moves = rG1's 2 only; 2 / 2 RELOCATION_MATCH; 0 missing pairs. Derived: 2 proposed, ??_E skipped.
