# BEH59 run nS4 (batch form, R56-2): 1 new tier-1 CAIStateGroup Alloc (lands AFTER rS4)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x009029A2 | ?Alloc@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@SIPAVCAIStateGroupBase@@XZ | 0x1C | R1 implicit (HoverAttack / HoverMovementBase implicit too): ??0CAIStateGroup_EnemyCreatureBase 0x008FF720 + vptr | 0x0128C694 |
- Form: the landed sibling CAIStateGroup_HoverAttackArea::Alloc 0x009029EA's preamble with this class's VIRTUAL_MODEL. No header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rS4's self). vtgate2 with rS4 applied: GATE2 OK.
- pk_all: NEQ 0. symeq: ??0 / ??1 EnemyCreatureBase = 0x008FF720 / 0x008FD769, ??1 CAIStateGroupBase = 0x008FD288, ??0 CIntelligentPointer<CThingCreatureBase> = 0x004D67A6,
  ??0 HoverAttackUnlessTargetIsFleeing = 0x00900C76 (hash-equal).
- Link: LNK2005 ??0 EnemyCreatureBase vs 0x008FF720 and ??0 HoverAttackUnlessTargetIsFleeing vs 0x00900C76: Option S (FableWin ai_brain_tables.obj); HEAD's landed HoverAttackArea
  Alloc 0x009029EA fails the same way vs 0x008FF720 (logs/LINK_HEAD_precedent_009029ea.txt).
- Witness on HEAD + rS4 + nS4: 2 / 2 RELOCATION_MATCH, 0 missing pairs. Derived lines in DERIVED_TABLE_CHANGES_proposed.tsv (??_E / ?v0N@ skipped).
