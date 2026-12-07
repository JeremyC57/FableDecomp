# BEH60 run nO1 (batch form, R56-2): new tier-1 0x00902D95 CAIStateGroup_MinionSitOutside::Alloc (lands AFTER rO1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00902D95 | ?Alloc@CAIStateGroup_MinionSitOutside@@SIPAVCAIStateGroupBase@@XZ | 0x44 | R1 implicit (SitOnSeat's inlined): ??0CAIStateGroup_MinionSitOnSeatBase 0x008FF247 + vptr | 0x0128D00C |
- Form: the existing SitOutside VIRTUAL_MODEL over the landed SitOnSeat Alloc 0x00902D71's preamble; no header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rO1's self).
- vtgate2 with rO1 applied: GATE2 OK, 19 slots. At HEAD only slot 5 (the rO1 spelling) is BAD.
- pk_all: EQ 7, NEQ 0 (base ctor / dtors / ??_G COMDATs equal their landed rows).
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_MinionSitOnSeatBase vs the landed 0x008FD56A object, as HEAD's SitAtHome Alloc 0x009021F9
  (evidence/LINK_HEAD_precedent_009021f9.txt); Option S (evidence/OPTION_S_fablewin.tsv: all in FableWin ai_brain_tables.obj).
- Tracker + witness on HEAD + rO1 + nO1: moves = rO1's 1 only; 2 / 2 RELOCATION_MATCH; 0 missing pairs. Derived: 9 proposed, 3 ??_E skipped.
