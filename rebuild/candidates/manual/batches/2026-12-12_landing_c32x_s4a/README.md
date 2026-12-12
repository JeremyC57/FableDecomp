# Landing c32x_s4a (2026-12-12): Codex pass 32 row 0x00C371C0 CGridCursor::Update (descriptive), test linked

Agent C32X (slice S2C-4, run s4a); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of the in-place run s4ai (batch 2026-12-12_landing_c32x_s4ai: 26 grid-cursor rows respelled, 9 R-EHSTATIC debt lines),
committed together. Codex's source; Codex's test as given LINK_FAILed (a second Update definition and three unresolved helpers), so the
agent's port adds `#define FABLE_TEST_LINK_SUBJECT` and links the row object. Agent README: AGENT_README.md.

| address | row | grade (strict + plain) | test |
|---|---|---|---|
| 0x00C371C0 | `?Update@CGridCursor@@QAEXJ@Z` (descriptive, `style`) | RELOCATION_MATCH | PASS, links the row |

## Names
In no PDB name set; one descriptive line (`style`): the grid cursor's per-tick update (sole caller the callback slot at 0x00C2A479).
MANIFEST_RELABEL replaces the manifest's `CTCTavernGame_OnStateUpdate`; one address, one name.

## Gates
- vland --land 1 win of 1, strict headers + strict leaf, own `// Flags:`; flags bad 0; manifest bad []. Table: 6 adds (witness 00c371c0; one
  reported "dup add", already made by s4ai); multi-target 20 -> 20. objcheck9: 1 `leaf:` line = the descriptive leaf (expected).
- pk / gained (agent evidence, s4ai + s4a landed): OK, NOADDR 4, all leafref n / reach n; 0 gained holds.
- Tracker: exactly the 1 expected move (0x00C371C0 agree_unverified -> agree_descriptive; s4ai took it from standin), 0 new splits.

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
