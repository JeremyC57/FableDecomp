# Landing c32x_r1 (2026-12-11): four new rows from the Codex pass 32 return, after the C32X regate

Agent C32X regated the 144 open Codex pass 32 rows (60 bucket A, 62 B, 22 C) at HEAD 3c1bb11b98 and found these four clean (or cleared by
ruling); coordinator account A landed them with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates.
Agent README: AGENT_README.md. Codex's sources and tests are used unchanged.

| address | row | grade |
|---|---|---|
| 0x007FF2F0 | CTCNamedUserActionPoints::OnCreate | RELOCATION_MATCH |
| 0x00985A60 | MarriageCommentUpdate | RELOCATION_MATCH |
| 0x00986830 | BackAwayUpdate | RELOCATION_MATCH |
| 0x00C780C0 | CFloatReverbParameterTranslator::UpdateDiffusion (133 B) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain grades on each row's own `// Flags:`; test PASS under the repo contract; purity
  genuine; pk_all 0 NEQ; full-definer /FORCE link 0 duplicates, every definer compiled from HEAD; vtgate2 OK on the three rows with vftables.
- **Coordinator landing (logs/):** vland --land strict 4 of 4 on base flags (no swept tag); catalog flags OK; manifest lines OK; multi-target
  20 -> 20. objcheck9: one `leaf:` line (0x00C780C0, the GameCODA SDK name), covered by HEAD's descriptive line (descriptive_names line 1909).
  `keypayload.py` (retail class keys) changed two texts; every row graded and passed its test after the change.
- **Tracker:** exactly the 2 expected moves (0x007FF2F0 `-` -> agree_pdb, 0x012BF158 `-` -> agree_descriptive), 0 new splits.

## Table, names, bounds
- One binding, `_sc_fDefaultShortReverbInputGain` 0x012BF158 (witness 0x00C780C0; vland wrote it; the wrapper's apply_table pass read it as a
  duplicate). The agent dropped a second generated pair at 0x012BF150: the relocation of `fmul [eax+0x012BF150]` carries a -8 addend and
  points inside the landed `_sc_fDefaultLongReverbInputDelay` table (0x012BF138..0x012BF157). It is not in the table.
- DESCRIPTIVE_NAMES: 0x012BF158 `_sc_fDefaultShortReverbInputGain`, basis `one-source:gamecoda-sdk` (CODAApi.lib and CODAApiDbg.lib
  FloatReverbParameterTranslator.obj; the same basis as the landed table at 0x012BF178).
- BOUNDS: 0x007FF460 (6 B), 0x00985D50 (309 B), 0x00986B10 (13 B), the code after each row, added as discovered boundaries.

## Debt
- 0x007FF2F0: pk_all 11 EQ_AMBIG on `??_GCCharString@@QAEPAXI@Z`; landed through ruling **R-PK-GSELF-2** (the self on the 28-B bodies
  0x004509F8 / 0x00CD22A4 stays booked as debt for its own unit).
- 0x00985A60, 0x00986830: **test body-copy** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The four rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
