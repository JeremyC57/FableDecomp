# B12A run-15 landing, 2026-12-08 (Account B): 0x00D07E50 CCampHostage::Main, and the 0x00D07D20 Alloc port

**0x00D07E50 NScript::CQ_BanditCampBossBattleScript::CCampHostage::Main**: RELOCATION_MATCH + test PASS (96 scenarios; the case-3 mutant fails),
strict headers, no WARN, stock flags, 6 grades.
- Main is defined in the class body in the shared header (EXTRA_RULES 2026-11-27 R1). FableWin.pdb's register_scripts.obj line table puts it at
  q_banditcampbossbattle.hpp lines 1437+.
- The TU follows the skeleton of the landed guard row 0x00D09010.
- The locals carry FableWin's S_BPREL32 names: HelpTimer / HelpLevel / Conversation.
- `// Inferred:` lines: the PhaseOne / necklace scaffolding is byte-required, as in the landed same-TU rows 0x00D0C410 / 0x00D09010 (without
  it: DIFFER(2168v2068)).
- Pick-any: 12 EQ / 0 NEQ, every copy bound at HEAD. The other 24 emitted text symbols have no binding.
- Header (touches A-area script header, add-only): engine/CQ_BanditCampBossBattleScript.h
  - FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_FACTORY (ctor + inline Alloc);
  - FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE (Main in class).

**0x00D07D20 CCampHostage::Alloc, ported (coordinator decision).** HOSTAGE_FACTORY makes Alloc an inline member, so the Main row emits it as a
COMDAT. The landed Alloc row defined the same symbol strongly from a local model, which would be a duplicate definition at link.
- The row is ported onto the opt-in, in the form of the CCampHostageGuard Alloc 0x00D08E50: the header's class, and a scaffolding function that
  takes Alloc's address.
- Its identity comments and landed test are kept.
- Regrade under strict headers: RELOCATION_MATCH PASS.

Recheck: all 26 rows that include the header PASS (2 MATCH, 23 RELOCATION_MATCH, plus the ported Alloc). 0x00D038E0 reports HEADER_POLICY under
strict headers only, because of its own local model; it is RELOCATION_MATCH PASS without strict.

Parked by the same run (pending/2026-12-08_b_authoring):
- 0x00590F0B GetItemsListUIComponentPC: DIFFER(2912v2907), colouring and a frame slot.
- 0x00D886B0 Nostro guard Main: DIFFER(2128v2064), the ~MovieBase out-of-line split. /d2inlS and T<20 are untried.
- 0x00CF0D20 ArenaHolding CEntranceGuard2 Main: DIFFER(2821v2755), duplicated exit tails.
