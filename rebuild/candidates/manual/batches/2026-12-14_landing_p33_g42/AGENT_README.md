# Pass 33 rows kit g42: 0x00509A20 CWorldMap::GetMapNavigationAreaUpdateInfo landed, with two owner ports and the list-dtor pk fix (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b13444109d. Gated by `land_check.sh` (g41's script) on a clean worktree at that HEAD (log
`logs/land_check.log`). No script from the Codex package was run; its files were read as evidence only.

## Why
Pass 33 RECONCILE held 0x00509A20 on two counts:
- pk_all NEQ: its pick-any copy of `??1?$list@VCStringParserCommentBoundaries@@...` (table: 0x004046B0) is a 5-byte `jmp ~_List_base`
  forwarder, where retail 0x004046B0 is the 62-byte clear + free body.
- Two LNK2005 owners: `??0CSwitchableBlockage@CNavigationAreaUpdate@@QAE@XZ` (strong 0x005155F0) and
  `?ClipAndConvertWorldMapAreaToLocalArea@CWorldMap@@QBE?AVC2DBoxI@@JABV2@@Z` (strong 0x004FC4D0).

## What this kit does
- 0x00509A20 (new row, `/Gr`): the Codex source plus one define, `FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29` (an existing inline-budget
  opt-in of stlport/fable_containers.h: `~_List_base` force-inlined, "both 004046b0 destructor spellings expand clear/free in full"). Measured:
  the row's own 3120 bytes are unchanged (SAME, relocations masked) and pk_all goes from 1 NEQ to 0. A second probe,
  `FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST`, kept the bytes but left 2 NEQ, so it was not used. Test: Codex's (8192 scenarios, links the row
  object).
- Owner 0x004FC4D0 (replace source; test unchanged): the row's own define block plus `FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31` /
  `..._NAVIGATION_CLIP_OWNER_PASS33` (the row's configuration), so engine/CWorldMap.h's existing inline body is the definition. The strong
  body goes, and an anonymous-namespace helper (`Fidelity: scaffolding, not retail`) takes the leaf's address. Leaf line now the full symbol.
- Owner 0x005155F0 (replace source; test unchanged, self-contained): the row-local C2DVector / C2DLineF / allocator / list models go. The
  row includes engine/CNavigationAreaUpdate.h, whose in-class `CSwitchableBlockage() {}` is the definition. The helper constructs the record
  in place (a constructor's address cannot be taken; it names only the leaf). Leaf line now the full symbol.
- Measured (`c32x/work/comdat.py`): the owners emit selection 2 copies, 142 B `26d155219519` and 32 B `72714b81665e`, the same bytes as HEAD's
  strong copies and as the row's pick-any copies. Owner pk_all: ClipTo EQ, ~_List_base<C2DLineF> EQ (0x005127A0), placement new EQ.
- Tables: 10 reloc_bindings adds (witness 0x00509A20), the self_symbols line, catalog / oracle via NEW_ROWS.tsv, labels file.

No header changes, so no landed includer is affected. No gap: the row's extent is its full retail length (3120 B, Codex native extent).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3 (row + 2 owners) MATCH / RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 73, NOADDR 251, NEQ 0 gained |
| vtgate2 | no vftable in any object |
| Real VC7.1 link, row | 1 row object + 66 landed definers v the definers alone: 14 v 13 lines, **0 new LNK2005 symbols**. The extra line is a third report of `?ToC2DCoordI@C2DVector@@...`, which three landed definers (0x00405F40 / 0x004347D0 / 0x00C46ED0) already clash on. |
| Real VC7.1 link, owners | 2 new owner objects + 3 definers v HEAD's owner objects + the same: 0 v 0, 0 gained |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` |
| Table | 10 adds, 0 misses |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G42_GATES_PASS`.
