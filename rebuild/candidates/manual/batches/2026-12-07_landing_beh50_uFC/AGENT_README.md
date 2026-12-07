# runs/uFC (agent BEH50, 2026-12-07): the WillForcePushLongRange factory 0x008B6450 as the PDB static Create, with its binder 0x008B0D10 -- READY (independent)

2 rows, ACCEPT 2/2 strict headers + strict leaf (RELOCATION_MATCH + test PASS; logs/vland_s2.log, graded with relabel.tsv applied).

| address | was | now |
|---|---|---|
| 0x008B6450 | ?Alloc_CCombatSequence_WillForcePushLongRange@@YIPAUCCombatSequence_WillForcePushLongRange@@PAVCThingCreatureBase@@0@Z (made-up; binder spelling ?CreateSeqWillForcePushLongRange@@YI...) | ?Create@CCombatSequence_WillForcePushLongRange@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z (Ego_r 0x008EE0F0 + FableWin 0x02A37710) |
| 0x008B0D10 | ?RegisterCombatSequences@CCombatManager@@AAEXXZ (self unchanged) | the same; ported onto engine/CCombatSequenceBase.h and registers CCombatSequence_WillForcePushLongRange::Create |

- 0x008B6450: `return new CCombatSequence_WillForcePushLongRange(creature, target);` with uFP's inline `_INLINE_CTOR` expanded; defines / includes of uFP's ??_G row 0x008B53D0.
  pk_all EQ=1 (the ??_G COMDAT at 0x008B53D0) NEQ=0.
- 0x008B0D10: the row-local `class CCombatSequenceBase { static StatRegisterClass }` is replaced by the shared engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + the
  new `_STATREGISTERCLASS`, Ego_r 0x008EBDB0 + FableWin 0x02A2EFE0, public static __fastcall); the WillForcePushLongRange entry names the static Create. The other 62 factories
  keep their made-up CreateSeq* declarations: XCHECK's 64 "to review" are HEAD's 63 CreateSeq* lines minus this one, plus RegisterCombatSequence and StatRegisterClass,
  all bound (wsweep: 65 witnessed, 0 missing). Family lead in NAME_FIXES.
- Headers (add-only): CCombatSequence_WillForcePushLongRange.h new `_CREATE`; CCombatSequenceBase.h new `_STATREGISTERCLASS`. hdrcheck2 every macro `=same`;
  includer proof 345/345 SAME.
- TABLE_CHANGES: 1 replace ?CreateSeqWillForcePushLongRange@@YI... -> ?Create@CCombatSequence_WillForcePushLongRange@@SI... (target 008b6450, witness 008b0d10).
  relabel.tsv: 008b6450 -> CCombatSequence_WillForcePushLongRange / Create (manifest `_global` / Alloc_...).
- vtgate2 GATE2 OK 2/2. Callers: no E8/E9 site; one imm32 push at 0x008B11AC inside 0x008B0D10 (evidence/callers_scan.tsv).
- Stock pre: claim hold only; no-claim PASS. EXPECTED_MOVES: 0x008B6450 split_unknown -> agree_pdb.
