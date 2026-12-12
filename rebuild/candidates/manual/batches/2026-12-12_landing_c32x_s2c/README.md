# Landing c32x_s2c (2026-12-12): Codex pass 32 row 0x00C20580 CSoundPlayParameterOverride::ApplyTo (descriptive), test ported

Agent C32X (slice S2C-1, run s2c); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of the in-place run s2ci (batch 2026-12-12_landing_c32x_s2ci: 0x00C1BAB0 renamed `GetPitchSendFaders`, its two callers
recompiled, libpk/CSoundPlayParameters.h `class` -> `struct` under a conditional ruling), committed together. Codex's body; the Leaf line
spells the record as a struct (`AAU`, the spelling landed StartEvent 0x00C12940 binds). The test is the agent's port and links the row
object. Agent README: AGENT_README.md.

| address | row | grade (strict + plain) | test |
|---|---|---|---|
| 0x00C20580 | `?ApplyTo@CSoundPlayParameterOverride@@QBEXAAUCSoundPlayParameters@@@Z` (descriptive, `one-source:caller-binding`) | RELOCATION_MATCH | PASS, 16384 cases, links the row |

## Gates
- vland --land 1 win of 1, strict headers + strict leaf, own `// Flags: /O2 /Oy`. Table: 20 adds (witness 00c20580; one reported "dup
  add", already present once); multi-target 20 -> 20. objcheck9: 1 `leaf:` line = the descriptive leaf (expected).
- Flags: the chain stopped on `/O2 /Oy` (source) against the catalog's default `/O2 /Oy /W3`. /W3 sets only the warning level, and 36
  landed rows carry `// Flags: /O2 /Oy` with no catalog flags; c32book.py now ignores /W3 (fixed in this commit). flags bad 0; manifest bad [].
- pk / gained (agent evidence/POSTPK_group.txt, s2ci + s2c landed): OK; fx/gained.py 0 holds.
- Tracker: exactly the 1 expected move (0x00C20580 agree_unverified -> agree_descriptive), 0 new splits (base taken after s2ci).

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
