# Landing c32v_r1 (2026-12-11): nine small new rows from the Codex pass 32 return

Agent C32V verified bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`); coordinator account A
landed this run with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates below. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00A43ED0 | `std::vector<CLipSyncDataBankEntry>::insert` (5 B) | RELOCATION_MATCH |
| 0x00797750 | CTCUnholyPower creature-map `_Rb_tree::end` (11 B) | MATCH |
| 0x00797740 | CTCUnholyPower creature-map `_Rb_tree::begin` (14 B) | MATCH |
| 0x009322B0 | `operator!=<CThingBuilding>` (19 B) | RELOCATION_MATCH |
| 0x00419CA0 | NGlobalConsole::ConsoleSetConsoleDebugString (55 B) | RELOCATION_MATCH |
| 0x00A43E80 | CLipSyncFrameData `scalar deleting destructor` (69 B, `/Gr`) | RELOCATION_MATCH |
| 0x00419D30 | NGlobalConsole::ConsoleSetControlScheme (82 B) | RELOCATION_MATCH |
| 0x007FA230 | `std::__linear_insert<CThing**, CThing*, CThingCompare_BestForTargeting2>` (90 B) | RELOCATION_MATCH |
| 0x00A43DF0 | `GFContainerSizeof<CArray<CLipSyncDataBankEntry>>` (130 B, `/Gr`) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract
  (test `/Od`, MS link.exe with the row object only); purity genuine; pk_all 0 NEQ; no LNK2005 against the full landed definer set;
  tracker dry run 0 new splits.
- **Coordinator landing (logs/):** vland --land strict: 9 of 9 won on base flags (no swept flag or pragma tag); CompilerFlags in the
  catalog equal each row's `// Flags:` (`/O2 /Oy /W3 /Gr` for 0x00A43E80 / 0x00A43DF0, none for the rest); one functions.tsv line each;
  multi-target lines 20 -> 20; reloc_bindings unchanged (TABLE_CHANGES empty).
- **objcheck9:** 4 findings, exactly the expected `leaf:` lines for the std instantiations no PDB set holds (0x00A43ED0, 0x00797740,
  0x00797750, 0x007FA230). Ruling R-STDLEAF (accepted): the tracker reads them agree_std.
- **Tracker (`land_check.py post --stages tracker`):** exactly the 9 expected moves (`- -> agree_pdb` x5, `- -> agree_std` x4), 0 new splits.

## Names and the function list
- MANIFEST_RELABEL.tsv applied to functions.tsv, auto-re-candidates and the catalog; the 8 boundary-starts.tsv lines of these rows respelt
  from their stand-ins (FUN_..., CVertexBufferWin32_SizeofElements) to the same names (one address, one name).
- 0x00419CA0 / 0x00419D30 are in both PDB sets; 0x009322B0, 0x00A43DF0, 0x00A43E80 in FableWin only (one-PDB rule); four std names.

## Debt
- 0x00797740 / 0x00797750: **test model-only** (the repo-contract test computes the tree result itself and never runs the row's code); held
  by MATCH bytes. Landed under R-HOSTMODEL (model-only tests accepted, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5;
  real-object tests are backlog).
- Inferred: retail emitted the template rows from ordinary uses in their translation units; the explicit instantiation is our spelling.

## Bookkeeping
The nine rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
