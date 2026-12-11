# Landing c32x_d67890 (2026-12-11): 0x00D67890 NScript::CQ_GuildTrainingWoodsWillScript::Main from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
unit `batches/2026-12-11_landing_c32x_vtsf` in the same working tree, and both go in one commit. Codex's source and test are used unchanged.
Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00D67890 | NScript::CQ_GuildTrainingWoodsWillScript::Main | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 16 EQ, 53 NOADDR,
  0 NEQ; full-definer /FORCE link 18 definers, 0 duplicates; objcheck9 0 bad.
- **vftables (ruling R-VT-NORTTI):** retail has no RTTI for any CEntityScriptBinding / CSpawnedFunc instance, so vtgate2 cannot find them
  ("retail vftable not found" is its only BAD). Checked by relocation pair with `session_kit/vtnortti.py` (the R56-1 precedent), with unit
  VTSF's names in place: CSpawnedFunc 0x012D1E1C all 7 slots OK, CEntityScriptBinding 0x012D1F4C both slots OK (evidence/VTNORTTI_with_vtsf.txt).
- **Coordinator landing (logs/):** vland --land strict 1 of 1 (no swept tag); objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
  `keypayload.py` changed one text (retail class keys); the row graded and passed its test after it.
- **Tracker:** exactly the 3 expected moves (0x00D67890, 0x00D68AE0, 0x012D1F4C `-` -> agree_pdb), 0 new splits, against a base taken
  after unit VTSF landed.

## Table
Four bindings, written by vland: the vftable witness `??_7?$CEntityScriptBinding@VCQ_GuildTrainingWoodsWillScript@NScript@@@@6B@` 0x012D1F4C
(ruling R-NORTTI-WIT), `CWillWhisper::Alloc` 0x00D68720, `WatchForTermination` 0x00D68600, `DoMission` 0x00D68AE0 (witness 0x00D67890).

## Debt
- **Test model-only** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
