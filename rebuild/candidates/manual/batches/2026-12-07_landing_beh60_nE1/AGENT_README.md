# BEH60 run nE1 (batch form, R56-2): new tier-1 0x00902C83 CAIStateGroup_EatAtTavern::Alloc (no respell run needed)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00902C83 | ?Alloc@CAIStateGroup_EatAtTavern@@SIPAVCAIStateGroupBase@@XZ | 0x4C | R1 implicit: ??0CAIStateGroup_EatAtTable 0x009019AA + vptr | 0x0128CEB4 |
- The BEH58 blocker ("EatAtTable has a flat header only") is gone at this HEAD: engine/CAIStateGroup_EatAtTable.h is now the polymorphic retail class (slots 5 / 10-15,
  Ego_r members), as the landed sibling EatAtHome::Alloc 0x00902E99 uses it. EatAtTavern has no engine header: declared in the row with its overrides GetBuilding
  0x0096D260 / IsTime 0x0096D380 (slots 14 / 15, protected virtual const, both PDBs). No header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1.
- vtgate2 at HEAD: GATE2 OK, 16 slots (one NOTE: the CIntelligentPointer<CThing> template ??_E helper table).
- pk_all: EQ 4, NEQ 0 (??0CAIStateGroup_EatAtTable = 0x009019AA).
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_EatAtTable vs 0x009019AA; HEAD's EatAtHome Alloc 0x00902E99 fails identically
  (evidence/LINK_HEAD_precedent_00902e99.txt); Option S (both in FableWin ai_brain_tables.obj, evidence/OPTION_S_fablewin.tsv).
- Tracker + witness: moves 0; 1 / 1 RELOCATION_MATCH; 0 missing pairs. Derived: 7 proposed, 2 ??_E skipped.
