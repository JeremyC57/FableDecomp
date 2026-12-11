# Landing c32x_t1n (2026-12-11): 0x006A03A0 CCreatureAction_UseObject::Initialise from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place units
`batches/2026-12-11_landing_c32x_t1` (which clears its hold TRK:005e3a50) and `batches/2026-12-11_landing_c32x_u1` in the same working tree; all
three go in one commit. Codex's source and test are used unchanged (bucket-A includes-row test). Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x006A03A0 | CCreatureAction_UseObject::Initialise (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 6 EQ, 11 EQ_AMBIG,
  31 NOADDR, 0 NEQ; objcheck9 0 bad with t1's selfs and this run's adds; full-definer /FORCE link 0 own duplicates, also with t1's new objects.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** exactly the 1 expected move on top of t1 (0x006A03A0 `-` -> agree_pdb), 0 new splits.

## Table
Two adds, witness 0x006A03A0: t1's `std::sort<CCharString*>` spelling at 0x005E3A50 and
`CTCGraphicAppearance::GetDummyObjectNamesStartingWith` at 0x004BDD70.

## Debt
- **pk_all EQ_AMBIG on `??_GCCharString@@QAEPAXI@Z`** (R-PK-GSELF-2, as 0x007FF2F0): the 30-B copy is EQ at nine landed addresses and differs
  from the 28-B /Os bodies at 0x004509F8 / 0x00CD22A4.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
