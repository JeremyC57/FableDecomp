# BEH60 run nI1 (batch form, R56-2): new tier-1 0x00902180 CAIStateGroup_MinionSitAtInn::Alloc (no respell run needed)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00902180 | ?Alloc@CAIStateGroup_MinionSitAtInn@@SIPAVCAIStateGroupBase@@XZ | 0x3C | R1 implicit: ??0CAIStateGroup_MinionSitOnSeatBase 0x008FF247 + vptr | 0x0128B624 |
- Blocker (BEH58 map): the header's retail branch forced the older MinionSitOnSeatBase branch (new virtuals in a different order, no slot 14). Fix: an add-only opt-in in
  engine/CAIStateGroup_MinionSitAtInn.h (HEADERS/): with FABLE_RETAIL_CAISTATEGROUP_MINIONSITATINN_VIRTUAL_MODEL the base comes from its existing VIRTUAL_MODEL branch
  (retail slot order, 19 slots), and the class's three existing declarations override slots 16 / 17 / 18. Without the macro nothing changes. The plain
  FABLE_STATIC_ASSERT whose line moved is pinned (FABLE_STATIC_ASSERT_AT(20, ...)). hdrcheck2: default and every macro =same; includer proof 4 / 4 SAME.
- Preamble: the landed SitAtHome Alloc 0x009021F9's (CINTELLIGENTPOINTER, USESSEAT_VIRTUALS_PASS27, MINIONSITONSEATBASE_VIRTUAL_MODEL + REAL_POWNER).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1.
- vtgate2 at HEAD: GATE2 OK, every slot bound (one NOTE: the CIntelligentPointer<CThing> template ??_E helper table, NOTE-only).
- pk_all: EQ 7, NEQ 0 (the base ctor / dtors / ??_G COMDATs equal their landed rows).
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_MinionSitOnSeatBase vs the landed 0x008FD56A object; HEAD's landed SitAtHome Alloc 0x009021F9 fails
  identically (evidence/LINK_HEAD_precedent_009021f9.txt); Option S (the base ctor / dtors and this Alloc all in FableWin ai_brain_tables.obj,
  evidence/OPTION_S_fablewin.tsv).
- Tracker + witness: moves 0; 1 / 1 RELOCATION_MATCH; 0 missing pairs. Derived: 3 proposed, 2 ??_E skipped.
