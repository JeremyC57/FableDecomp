# BEH60 run nN1 (batch form, R56-2): new tier-1 0x00900B01 CAIStateGroup_MinionReactToNoise::Alloc (lands AFTER rN1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00900B01 | ?Alloc@CAIStateGroup_MinionReactToNoise@@SIPAVCAIStateGroupBase@@XZ | 0x28 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x0128A104 |
- Form: the nS2 form on the existing VIRTUAL_MODEL (no header edit).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rN1's selves).
- vtgate2 with rN1 applied: GATE2 OK. At HEAD only slots 1 / 11 (the rN1 spellings) are BAD.
- pk_all: NEQ 0. symeq: ??0CAIStateGroup_MinionReactToNoise = 0x008FE06F; ??1CAIStateGroupBase = 0x008FD288.
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_MinionReactToNoise vs 0x008FE06F: Option S (both in FableWin ai_brain_tables.obj, evidence/OPTION_S_fablewin.tsv).
- Tracker + witness on HEAD + rN1 + nN1: moves = rN1's 2 only; 3 / 3 RELOCATION_MATCH; 0 missing pairs; control 2 / 2. Derived: 6 proposed, ??_E skipped.
