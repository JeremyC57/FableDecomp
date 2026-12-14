# Census kit g11: 5 sweep-only rows get the /Os their match needs (2026-12-14)

Staged and gated; nothing landed. Base: HEAD ea8141831b (g05-g08 staged, not landed; this kit touches none of their files or headers,
so it lands in any order with them). Gated by `land_check.sh` on a clean worktree at that HEAD (log `logs/land_check.log`).

## What this kit does
The full census (`../../2026-12-14_full_census/NOT_LANDED.tsv`) found six catalog rows that match only through the verify_and_land
sweep: neither the source nor the catalog entry carries the flag that makes them match, so the real build (`build_candidates.ps1`)
compiles them DIFFER. Five of them match with `#pragma optimize("s",on)`. Under the flags rule (catalog CompilerFlags = BASE
`/O2 /Oy /W3` plus the source's `// Flags:` extras) the fix is the catalog entry:

| Row | Name | Source `// Flags:` at HEAD | Change | Grade after (strict headers + strict leaf, no sweep) |
|---|---|---|---|---|
| 0x0043020A | `std::_Rb_tree<CCharString,pair<const CCharString,long>,...>::_M_erase` | none | source gains `// Flags: /Os` (+ a census note); catalog `CompilerFlags = '/O2 /Oy /W3 /Os'` | RELOCATION_MATCH PASS |
| 0x00579435 | `std::_Rb_tree<CCharString,pair<const CCharString,unsigned long>,...>::_M_erase` | none | as 0x0043020A | RELOCATION_MATCH PASS |
| 0x005BBF80 | `std::__destroy_aux<CEngineTextureMorph*>` | `/Os` | catalog `CompilerFlags = '/O2 /Oy /W3 /Os'` (the entry had none) | RELOCATION_MATCH PASS |
| 0x005BC0D3 | `std::vector<CEngineTextureMorph>::~vector` | `/Os` | as 0x005BBF80 | RELOCATION_MATCH PASS |
| 0x00658604 | `CTCVillage::GetIsHeroEnemyOfGuards` | `/Os` | as 0x005BBF80 | RELOCATION_MATCH PASS |

Three of the five already said `// Flags: /Os`; only their catalog entries lacked it. The catalog lines are applied by
`land_check.sh` step 1b from `CATALOG_EDITS.tsv` (each edit checks the HEAD value first). The rows are in-place changes of landed rows,
so they are listed in `OWNERS.tsv`, not `ROWS.txt`: their HEAD objects are compiled first and pk_all / vtgate2 / the link count only what
HEAD lacks.

**Not in this kit: 0x0065A5BB** `CTCVillage::GetRegionLeavingDurationForCurrentCrimes` (the sixth census row, `/EHsc`). Under strict
headers it does not reach a compile: HEADER_POLICY rejects its ten row-local models of classes that have shared headers (CThing,
CThingPlayerCreature, CPlayer, CWorld, CMainGameComponent, COpinionDeedEffectsDef, CDefPointer, COpinionDeed, CTCHeroOpinionDeedLog,
CTCVillage). Adding `/EHsc` alone would leave a strict-header failure, so it needs a re-author on the shared headers first.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 5 / 5 RELOCATION_MATCH, test PASS, no swept pragma or flag |
| Byte purity | no `__asm` / `naked` / `_emit` |
| flags (c32book) | 0 rows whose catalog flags differ from their `// Flags:` line |
| pk_all `--leaf` | EQ 1, NOADDR 31, **NEQ 0 gained** against the HEAD objects |
| vtgate2 | no object defines a vftable |
| Real VC7.1 link | in-place kit: the 5 new objects + the landed definer 0x005BBBCE v the 5 HEAD objects + the same definer: 0 v 0 LNK2005 lines, **0 gained** |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (empty) |
| Table | no change |
| Booking | UNMATCHED_ROWS -0, UNMATCHED_NOW -0 (none of the five is listed), RESERVED -0 |

Last line of a passing run: `P33_G11_GATES_PASS`.

`land_check.sh` is the g07 script plus: `CATALOG_EDITS.tsv` (step 1b), an empty `ROWS.txt` skipping the row link, the `sy` helper
defined before both links, and no labels file when `LABELS.tsv` is empty.
