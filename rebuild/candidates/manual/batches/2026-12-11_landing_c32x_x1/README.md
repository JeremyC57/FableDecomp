# Landing c32x_x1 (2026-12-11): owner 0x0041A7E0 C2DBoxF::C2DBoxF(const C2DVector&, const C2DExtentsF&) emits a pick-any copy (in place)

Agent C32X (Codex pass 32 return, unit OWN:0041a7e0), coordinator account A, landing group C32XJ (session_kit run_template: land_check pre /
land / post), with in-place unit `c32x_y1` and new row `c32x_x1n` (0x0054E6F0 NUISystem::CViewport::Draw) in one commit. Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x0041A7E0 | `??0C2DBoxF@@QAE@ABVC2DVector@@ABVC2DExtentsF@@@Z` | HEADER_POLICY | MATCH | MATCH | PASS (landed test unchanged) |

The row drops its local class models: it uses the shared `engine/C2DBoxF.h` extents constructor and emits it through the placement-new /
`inline_depth(0)` helper form of 0x004371A0, so it is a pick-any copy, not a strong one. Every compared copy of the constructor has the same
bytes (x1, x1n, landed includers 0x0064822A / 0x00648820 / 0x0064CCB3, and the HEAD owner), so this also clears the HEAD clash between the
strong owner and those includers. pk_all: 1 EQ (placement new `??2@YAPAXIPAX@Z` at 0x00405C10, a pick-any copy from `<new>`, already bound
there; links with 0 duplicates beside the landed 0x00405C10 row, the nf387 case), 1 NOADDR (the helper). The name is in FableWin only (the old
comment said Ego_r; egor has no line), so the comment now says FableWin: a one-PDB name used as proven. HEAD strict was HEADER_POLICY, unchanged
from HEAD at pre, so the C32 results check took it with ALLOW_HEAD_POLICY. No table, catalog, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/x1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XJ done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34470, agree_std 5676

## Debt
None.
