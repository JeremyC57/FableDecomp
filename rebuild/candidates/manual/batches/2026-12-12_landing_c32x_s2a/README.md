# Landing c32x_s2a (2026-12-12): two Codex pass 32 audio-library rows with descriptive names (tests ported)

Agent C32X (slice S2, run s2a); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates. Codex's sources; tests ported (each links the row object). Agent README: AGENT_README.md.

| address | row | grade (strict + plain) | test |
|---|---|---|---|
| 0x00C0B570 | CRampedParam::SetTarget(float, float, float) (descriptive, `style`) | RELOCATION_MATCH | PASS, 2940 ramp paths |
| 0x00C35290 | CVirtualPlayer::SetPitch(float) (descriptive, `one-source:libpk-header+vtable`) | RELOCATION_MATCH | PASS, 8192 paths |

## Names
Neither name is in a PDB name set, FSE, EgoCore or the strings; both go to descriptive_names.tsv (basis as above). 0x00C0B570 is the
three-float overload that the landed two-float wrapper 0x00C0B880 (`?SetTarget@CRampedParam@@QAEXMM@Z`, `style`) calls (its one
reloc_bindings line; corrected 2026-12-12: an earlier text also named 0x00C461E0, which is an open Codex row, not landed); the manifest's old `CAngleInterpolator::SetTarget` (CAngleInterpolator is in no PDB set) is replaced, one address, one
name. 0x00C35290 is slot 0 of the CVirtualPlayer table at 0x012B37DC; CSoundEvent::Update 0x00C21A50 calls it with GetPitch. The agent's
`best-evidence:` bases were changed by the coordinator to the two forms descriptive_check.py accepts.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`; tests PASS; purity genuine; pk replay OK; gained holds 0.
- **Coordinator landing (logs/):** vland --land 2 wins of 2; desc lines added 2; multi-target 20 -> 20. objcheck9: 2 `leaf:` lines = the two
  descriptive leaves, in no PDB name set (expected for descriptive rows).
- **Tracker:** exactly the 2 expected moves (0x00C0B570 agree_unverified -> agree_descriptive, 0x00C35290 new -> agree_descriptive), 0 new
  splits (0x00C0B570's pair 0x00C0B510 was split_unknown at HEAD). Table: 1 add (WrapAngle -> 0x00C0B4C0, landed under that name).

## Debt
None.

## Bookkeeping
The rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
