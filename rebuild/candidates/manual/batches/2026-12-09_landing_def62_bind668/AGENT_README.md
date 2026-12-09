# Run bind668 (DEF62, beh71): 0x00668B60's binder onto its PDB name

A binder-only port. Four landed rows called the out-of-line pointer constructor 0x00668B60 through the made-up row-local
`??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z`. They now call it by the Ego_r.pdb / FableWin.pdb name
`??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z`, the self of the landed row
00/66/CIntelligentPointer_CThingCreatureBase_CIntelligentPointer_00668b60.cpp.

Rows: 0x0078E820 CTCDivineWrath::SetPTarget, 0x00793D20 CTCUnholyPower::SetPTarget, 0x0096C2E0 CAIStateGroup_Thunder::IsRunnable,
0x0091EB60 CAIStateGroup_CreatureRangedCombat2::IsRunnable. Selves, leaves and bytes are unchanged. Tests are unchanged and equal
orig/, so each `// Pass:` string is still the catalog PassPattern.

## Source change
- Each row defines `FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE` before `engine/CIntelligentPointer.h`. This is an existing
  opt-in, so there is no header change and no HEADERS/. It also forward-declares `class CThingCreatureBase;`.
- The row-local `CIntelligentPointerConstThing(const CThing*)` temporaries become shared `CIntelligentPointer<CThingCreatureBase>`
  temporaries built from `(CThingCreatureBase*)target`. Each keeps its named block-scoped local shape.
- 0x0078E820 keeps its implicit conversion (`PTarget = (CThingCreatureBase*)target;`).
- The local `operator=` overloads that took the const-thing class now take `const CIntelligentPointer<CThingCreatureBase>&`.
- In 0x00793D20, the local class keeps its name and its same-type `operator=`, which the `PTarget = CIntelligentPointerConstThing();`
  line needs. The new overload is added beside it. Dropping the same-type overload graded DIFFER(206v220) on the first try.
- No other shared `CIntelligentPointer<T>(T*)` constructor is used in these TUs, so CTOR_OUTOFLINE changes nothing else.
- All four new objects reference only the PDB constructor symbol (checked with objdump).

## Strict mode (R-NFB11-3)
Strict is exactly as at HEAD: all four rows are HEADER_POLICY in both HEAD and new (evidence/GRADE_*_st.txt; the verdict lines diff
empty). Non-strict is RELOCATION_MATCH for all four in both, and the tests PASS. This run is therefore landable non-strict.

## Tables
- TABLE_CHANGES: 1 delete, `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z 00668b60 0078e820` (reloc_bindings line 24648),
  which was the made-up name's only line. There is no add: the real pair
  `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z 00668b60 0092fab0` (line 21829) already exists.
  No other reloc_bindings line is deleted or respelt.
- T3_PULL: `nf303 0x00668B60`, copied exactly from rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv (its only line for this address).
- EXPECTED_MOVES: 0x00668B60 split_fixable -> agree_pdb (evidence/TRACKER.txt).
- SELF_SYMBOLS / RESULTS: 4 unchanged selves, 4 ACCEPT lines.
- HAND_TABLE_CHANGES / CATALOG_CHANGES / relabel: empty.

## Callers check
callers.py finds 27 E8 sites for 0x00668B60. Only these four rows used the made-up name in a call. 0x0080F270 still declares it but
never calls it (FLAGS F62-3).

## Gates (evidence/)
| gate | result |
|---|---|
| grade | HEAD and new: RELOCATION_MATCH non-strict, HEADER_POLICY strict (same as HEAD), tests PASS |
| pk_all | no new NEQ. Gained: inline `??1?$CIntelligentPointer@VCThingCreatureBase@@@@UAE@XZ` (NOADDR) and the respelt local `??4` overloads |
| relsym | 11 problems, all pre-existing local stand-ins (??_G / v00 of the row-local pointer classes, Find_* helpers, the module virtual); none from this change |
| purity / ppcheck / vtgate2 | genuine/genuine / 8 same / GATE2 BAD in both HEAD and new (unchanged) |
| witness | reproduced 6/6. It proposes 4 adds for the rows' remaining stand-ins; not taken, since they are made-up names (FLAGS F62-4) |
| land_check pre | screen OK; it stops at the coordinator's DEF62 claim. lcrest PASS |
