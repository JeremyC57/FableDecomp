# Landing c32x_tp3 (2026-12-11): 0x0096A8B0 CAIStateGroup_WhisperPotionCombat::Initialise from the Codex pass 32 return (test ported)

Agent C32X (test-only batch 3); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, on
top of `batches/2026-12-11_landing_c32x_pn1` (previous commit). Codex's source is used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0096A8B0 | CAIStateGroup_WhisperPotionCombat::Initialise (Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
All 21 linker-alias lines (a banned pragma) are removed; each of the 19 references the row makes is defined in the test with Codex's recorder
body. 4096 cases PASS, as Codex; mutation check: forcing the filter to return true makes it fail.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; vtgate2 OK; full-definer link
  19 definers, 0 duplicates; objcheck9 0 bad; pk_all 13 EQ, 4 EQ_AMBIG, 70 NOADDR, 0 NEQ. The 4 EQ_AMBIG gained-copy holds are the
  CIntelligentPointer<CThing> copy constructor: **waived by identity (NF532-4)**, the row's copy and the four landed copies share one sha1
  (evidence/WAIVER_EQ_AMBIG.txt).
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest relabel (module and name from the decorated symbol);
  multi-target 20 -> 20.
- **Tracker:** exactly the 1 expected move (0x0096A8B0 `-` -> agree_pdb), 0 new splits.

## Table
No change.

## Debt
- **Test defines the row's 19 external references** with recorder bodies (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
