# Landing c32x_y1 (2026-12-11): owner 0x004FAB10 C2DBoxI::ContainsPoint emits a pick-any copy, with an asm-free test (in place)

Agent C32X (Codex pass 32 return, unit OWN:004fab10), coordinator account A, landing group C32XJ (session_kit run_template: land_check pre /
land / post), with in-place unit `c32x_x1` and new row `c32x_x1n` in one commit; its new row `c32x_y1n` (0x0053E9A0
NUISystem::CScrollingViewport::ProcessEvent) lands in the next commit. Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x004FAB10 | `?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z` | MATCH | MATCH | MATCH | PASS (new test) |

The row takes the in-class body from `engine/C2DBoxI.h` and emits it pick-any through an address-taking helper. Every compared copy has the same
bytes (y1, y1n, landed includers 0x0082E420 / 0x0082E3D0, and the HEAD owner), so the HEAD clash with those includers is cleared too.

**Test replaced:** the landed test called a local model through inline assembly, which gates.py grades as asm. The new test links the row object
and checks 1,575 grid points; purity genuine for source and test. It keeps the catalog pass pattern `OK_0x004fab10`, so no catalog change.
No table, catalog, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/y1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XJ done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34470, agree_std 5676

## Debt
None (the landed asm test is retired).
