# Census kit g15: the three "manifest functions with no catalog row" that do have one (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 160b46546a. Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`).

## Finding
The full census (`../../2026-12-14_full_census/UNLANDED_MANIFEST.tsv`) lists 88 manifest functions with no catalog row. Cross-checked with
`../RECONCILE.tsv`, 85 of them are pass 33 rows (35 interior, 50 held or kit rows). The other three are not unlanded:
- 0x00A7A5E0 `CNavQuadTree::InitialiseLines`
- 0x0088EDB0 `CGameScriptInterface::CameraCancelScreenEffect`
- 0x0088EDA0 `CGameScriptInterface::CameraUseScreenEffect`

They **are** in `rebuild/build_candidates.ps1` (lines 126-141 at HEAD), with sources and tests since 2026-11-15 (c94bf3563e). But their
blocks are indented 6 / 10 spaces instead of 4 / 8, and the next block, 0x00A77480, opens with 6. Every regex reader of the catalog uses
`\[pscustomobject\]@\{(.*?)\n    \}` (recheck.py, the census and the land_check plan step; c32book reads each block by its `Address` line). Each of them merges the four blocks into one, which
resolves to 0x00A77480. So the three rows were never graded or booked by any lane tool. 58,600 `Address` lines parse to 58,597 entries at
HEAD; the three missing are exactly these.

Graded once visible, none landed as written:
- 0x00A7A5E0: SRC_FAIL. It used a row-local model (`candidates/nav_quad_tree_initialise_lines_compiled.h`: a vector adapter, the 0.125
  constant as a `DAT_` global).
- The two hooks: LEAF_MISMATCH under strict leaf, on a row-local class model
  (`candidates/game_script_interface_screen_effect_compiled.h`).

## What this kit does
- **Catalog** (`CATALOG_REINDENT.txt`, `tools/catalog_reindent.py`, `land_check.sh` step 1d): the four blocks are rewritten in the catalog's
  4 / 8 / 4 form, one key per line, because c32book reads `Address = '..'` followed by a newline. The tool checks that every key and value
  is unchanged, that all four addresses then parse, and that 0x00A77480 stays as it was.
- **0x0088EDB0 / 0x0088EDA0** are re-authored on `engine/CGameScriptInterface.h` (FABLE_RETAIL_NSCRIPT), in the landed DisplayTime
  0x0088E210 form. They are empty hooks: `ret` and `ret 0Ch`. Ego_r / FableWin names them, CGameScriptInterface vftable 0x01260F0C slots
  420 / 419. The Leaf lines are full. The tests are standalone.
- **0x00A7A5E0** is re-authored on `engine/CNavQuadTree.h`, using its PDB declaration (FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30) and the
  UpdateLines opt-in. The tree grid is `(long)(MapWidth * 0.125f)` × `(long)(MapHeight * 0.125f)`.
  `vector<list<C2DLineF> >::resize(size_type)` is called out of line (landed 0x00A85240; FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL), then
  UpdateLines runs over the box (0, 0, wide, high). VC7.1's code has the same shape as retail's: 102 bytes, the same frame and stores.
  The test includes the row and names the private member through an explicit instantiation.

The two `candidates/*_compiled.h` headers lose their only users and are left in place.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3: 0x0088EDB0 MATCH, 0x0088EDA0 MATCH, 0x00A7A5E0 RELOCATION_MATCH; tests PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| flags (c32book) | 0 bad (the blocks now parse) |
| pk_all `--leaf` | NOADDR 1, **NEQ 0** |
| vtgate2 | no vftable |
| Real VC7.1 link | 3 row objects, no landed definer of anything they define: 0 LNK2005 lines |
| Tracker | 3 moves == `EXPECTED_MOVES.tsv` (all three `-` -> agree_pdb) |
| Table | 2 adds (0x00A7A5E0's resize and UpdateLines pairs), 0 misses |
| Booking | none of the three is in UNMATCHED_ROWS / UNMATCHED_NOW / RESERVED |

Last line of a passing run: `P33_G15_GATES_PASS`.

`land_check.sh` adds step 1d (`CATALOG_REINDENT.txt`) to the g14 script. Earlier kits do not use it.
