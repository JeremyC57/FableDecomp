# C32V run r1: nine small new rows from Codex pass 32 bucket A (template instantiations and two console handlers)

Rows (smallest first): 0x00A43ED0 vector<CLipSyncDataBankEntry>::insert (5 B), 0x00797750 / 0x00797740 the CTCUnholyPower creature-map
`_Rb_tree::end` / `begin` (11 / 14 B), 0x009322B0 `operator!=<CThingBuilding>` (19 B), 0x00419CA0 NGlobalConsole::ConsoleSetConsoleDebugString
(55 B), 0x00A43E80 CLipSyncFrameData `scalar deleting destructor` (69 B), 0x00419D30 NGlobalConsole::ConsoleSetControlScheme (82 B),
0x007FA230 std::__linear_insert<CThing**, CThing*, CThingCompare_BestForTargeting2> (90 B), 0x00A43DF0 GFContainerSizeof<CArray<CLipSyncDataBankEntry>> (130 B).
All are new rows (no build_candidates.ps1 entry): route R56-2 (`session_kit/batch_template.sh`): rows.tsv, payload.json, SELF_SYMBOLS.tsv,
TABLE_CHANGES.tsv. Every extent ends in padding (PAD): no BOUNDS line.

## What changed against Codex's return
- Sources: Codex's selected source (ROW_INDEX.tsv), unchanged.
- Tests: 00797740, 00797750 and 00A43E80: the `#pragma comment(linker, "/alternatename:...")` lines are removed. Each sat inside an
  `#ifdef FABLE_TEST_LINK_SUBJECT` block that the repo contract never enables (tools/strip_alt.py checks the nesting: all inactive). Proof
  (evidence/TEST_STRIP_IDENTITY.txt): Codex's test and the stripped test, both compiled by vland, have the same disassembly and the same
  .data / .rdata / .drectve; the symbol tables differ only in the .file AUX record (the build path). Nothing else changed.
- payload.json module / name: from the demangled `// Leaf:` (llvm-undname), not the stand-in manifest names (FUN_..., CVertexBufferWin32_SizeofElements).
  The manifest lines keep their old names until the coordinator applies MANIFEST_RELABEL.tsv (new rows: relabel_tab.py asserts a ps1 entry, so there is no relabel.tsv).

## C++ spelling decisions
- 00797740 / 00797750 / 007FA230 / 00A43ED0 / 00A43DF0 / 009322B0 are emitted by explicit instantiation of the shared-header
  template (`template ... ;`). 00A43E80 is not instantiated itself: the row explicitly instantiates `std::_Destroy<CLipSyncFrameData>`, and
  the compiler-generated `??_GCLipSyncFrameData@@QAEPAXI@Z` (a COMDAT) is the code that instantiation pulls in; the graded leaf is that `??_G`. Inferred: retail emitted each from an ordinary out-of-line use in its TU; the explicit instantiation is the
  standard spelling that makes VC7.1 emit the same COMDAT standalone. This answers p31b's open question for 0x009322B0 (no retail caller, and
  our Update TU inlines the overload).
- 00A43E80 / 00A43DF0 carry `// Flags: /O2 /Oy /W3 /Gr` (the lipsync bank TU is __fastcall by default): CATALOG_CHANGES.tsv lists the full flag
  string; vland --land writes it into CompilerFlags.

## Gates (evidence/GATES.txt, per row)
- Grade: MATCH (00797740, 00797750) or RELOCATION_MATCH, on each row's own `// Flags:` (flag / pragma sweep off), strict headers + strict
  leaf and without strict env; test prints `<addr>_TEST PASS` (test /Od, MS link.exe with the row object only).
- How each test reaches the row (evidence/GATES.txt `test` column, from the test object's symbol table; VERDICTS.tsv):
  includes-row (the test `#include`s the row source, /Od): 00419CA0, 00419D30, 007FA230. header-instance (the test object defines the leaf
  itself from the same shared-header body the row instantiates): 00A43ED0, 009322B0, 00A43E80, 00A43DF0. **model-only**: 00797740, 00797750:
  under the repo contract (no FABLE_TEST_LINK_SUBJECT) the test computes `header->left` / `header` itself and never runs the row's code;
  the row is held by bytes alone (MATCH). Ruling asked ($A/RULINGS_NEEDED.tsv R-HOSTMODEL; T1B14 landed model tests). If the ruling says no,
  drop these two rows from the run (nothing else in the run depends on them).
- Purity genuine (source and test); no `__asm` / `naked` / `_emit` / `/alternatename` / `#pragma comment(linker` in row or test.
- pk_all (`--merge-anon --fold-eg`): 0 NEQ, 0 NEQ_AMBIG on all nine; `# leaf` names the self.
- Link duplicates: every landed definer of a symbol these objects define (self_symbols + Leaf lines) was compiled from HEAD; deflink.py
  finds no duplicate involving a row object (LINK_*.txt). Only 00A43E80 has definers (2).
- objcheck9: undefined externals all PDB / bound. Its 4 `leaf:` findings are the std instantiations (00797740, 00797750, 007FA230, 00A43ED0):
  no PDB set holds them (Ego_r / FableWin inline them); the tracker reads them agree_std (no PDB spelling expected).
- Names: 00419CA0 / 00419D30 two PDB sets; 009322B0, 00A43DF0, 00A43E80 FableWin only (one PDB = proven, 2026-11-30); four std names.
  No DESCRIPTIVE line needed.
- Tracker dry run (naming_status --dump-rec in a shadow with the rows, their self symbols and every derived table line): 9 moves, all
  `- -> agree_pdb / agree_std` at the rows' own addresses; 0 new splits (EXPECTED_MOVES.tsv). TABLE_CHANGES.tsv is empty: every relocation
  pair is already bound at HEAD.
- vftables: none emitted. Ownership (evidence/OWNERSHIP.txt): no T3 line, lock or open claim names a row; the CODEX32 reservation covers them.
