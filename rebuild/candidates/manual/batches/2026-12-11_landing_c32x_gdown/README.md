# Landing c32x_gdown (2026-12-11): four CTCTavernGame rows drop their strong GetSubDef<CTavernGameDef> copies for the shared header (in place)

Agent C32X (Codex pass 32 return, unit OWN:005ed4a0), coordinator account A, landing group C32XN (session_kit run_template: land_check pre /
land / post), with in-place unit `c32x_gdef` and new row `c32x_o7` (0x007D00F0 CTCTavernGameShoveHaPenny::FrameUpdate) in one commit.
Agent README: AGENT_README.md.

## Rows (in place)

| address | row | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x005EA650 | CTCTavernGame::OnInitialActivate | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005EB590 | CTCTavernGame::GivePrize | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005EB9E0 | CTCTavernGame::FrameUpdate | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005EC270 | CTCTavernGame::ProcessInput | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

Each strong `template <>` GetSubDef<CTavernGameDef> block is replaced, at the same point, by `#include "engine/CDefClassBase_GetSubDef.h"`;
the owner 0x005ED4A0 already had the pick-any form (NF170). Callers compiled first (evidence/LINK_gdown.txt): xrefs gives 16 landed callers plus
Codex 0x007D00F0; after the change every GetSubDef<CTavernGameDef> copy is selection 2, 182 bytes, one sha1. pk_all line-for-line as at HEAD
(the 7 NEQ lines are HEAD's); gained-copy check 0 holds. No includers; no table, catalog, self, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/gdown): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XN done; no T3 line, live lock or open claim names any of the 4 rows
- results: RESULTS.tsv has one header and one line per row (4)
- stale: orig/ equals HEAD (8 files); head/payload.json equals a fresh payload for all 4 rows
- stale: HEAD graded into headwd/ and pk_all run on all 4 HEAD objects (pk_head_<addr>.tsv)
- lander: 4 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 4 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 7 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 4 rows): rows with a missing pair 0 of 4; control 10 of 10 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34473, agree_std 5675

## Open item (queued)
STANDIN:005ea3c0: 0x005EA3C0 CTCTavernGame::GetBanter emits its own 11-byte same-file stand-in GetSubDef<CTavernGameDef> body over local models
(selection 2, different sha1). No LNK2005, but a pick-any link could select that body; it needs a shared-header port.

## Debt
None.
