# BEH60 run nK1 (batch form, R56-2): new tier-1 0x00901FFD CAIStateGroup_MinionKidGroupTag::Alloc (lands AFTER rK1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00901FFD | ?Alloc@CAIStateGroup_MinionKidGroupTag@@SIPAVCAIStateGroupBase@@XZ | 0x30 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x0128B35C |
- Form: the nS2 tailjmp-inline form on the header's retail branch + _ONREPLACE + rK1's _VIRTUAL_MODEL + GETNAME_ALLOC (overlay HEADERS/, the same file as rK1's).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rK1's selves).
- vtgate2 with rK1 applied: GATE2 OK, 14 / 14 (slot 0 ??_E bytes EQ to 0x008FEF2F's ??_G). At HEAD only slots 5 / 11 (the rK1 spellings) are BAD.
- pk_all: NEQ 0. symeq (logs/symeq.txt): ??0CAIStateGroup_MinionKidGroupTag = 0x008FEF1D, ??1CAIStateGroupBase = 0x008FD288.
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_MinionKidGroupTag vs 0x008FEF1D: Option S, Alloc and ctor both in FableWin's ai_brain_tables.obj
  (evidence/OPTION_S_fablewin.tsv), as nS1 / nS2.
- Tracker + witness on HEAD + rK1 + nK1: moves = rK1's 2 only; 3 / 3 RELOCATION_MATCH; 0 missing pairs; control 5 / 5 reproduced.
- Derived: 7 slot lines proposed (dcheck: target's simulated self, no multi-target), ??_E skipped (DERIVED_skipped.tsv).
