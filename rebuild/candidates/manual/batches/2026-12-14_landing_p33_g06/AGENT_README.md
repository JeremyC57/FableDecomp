# Pass 33 rows, kit g06: 2 held rows cleared of LNK2005 by porting 4 landed owners (route R-LNK2005-HEADER) (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b42f9c1fcd (g01-g04 landed; independent of g05: no shared file). Gated by `land_check.sh`
on a clean worktree at that HEAD (log `logs/land_check.log`). No script from the Codex package was run.

## What this kit does
This kit uses the g05 form (`../g05/README.md`): `FILES.tsv` `replace` lines carry the HEAD sha1, `OWNERS.tsv` lists the owners, and
step 7b links the new owner objects against HEAD's.
- **0x0089CE70 `CGameScriptInterface::IsThingAwareOfOtherThingInAnyWay`.** It emits the shared-header body of the private
  `CanThingBe_Sensed_ByOtherThing`, whose owner 0x0089C910 defined it strongly. The owner takes Codex's prepared port
  (`respell/0089c910/`, BINDINGS kind `selection_1_to_2`; source and test, read as files, no script run). The port includes
  `engine/CGameScriptInterface_sensed.h` and takes the private member's address through the header's existing friend hook
  `FABLE_RETAIL_SENSED_OWNER_PASS33` (`friend struct SensedAddress`, marked `Fidelity: scaffolding, not retail`). It keeps `/d2inlS11`.
- **0x0099C1E0.** It emits `CWideString`'s default constructor, destructor and `operator=`, whose owners 0x0099AED0, 0x0099B510
  and 0x0099B7D0 were strong. Each owner takes the held row's prelude and emits the body pick-any (`tools/` form of g05):
  - the constructor through placement new at `inline_depth(0)`;
  - the destructor through a qualified call at `inline_depth(0)`;
  - `operator=` by address.

The owners' HEAD text (and 0x0089C910's HEAD test) is in `logs/owner_was/`.

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x0089CE70 | `CGameScriptInterface::IsThingAwareOfOtherThingInAnyWay` | `?IsThingAwareOfOtherThingInAnyWay@CGameScriptInterface@@UBE_NABVCScriptThing@@0@Z` | `rows/0089ce70/0089ce70.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | /d2inlS11 |
| 0x0099C1E0 | `CWideString::Replace` | `?Replace@CWideString@@QAEXABV1@0@Z` | `rows/0099c1e0/0099c1e0.cpp` | A_BYTES_TEST / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 6 / 6 (2 rows + 4 owners) MATCH or RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` (rows and owners) | EQ 22, NOADDR 118, **NEQ 0** |
| vtgate2 | no object defines a vftable |
| Real VC7.1 link, rows | 2 row objects + 16 definers v the definers alone: 3 v 3 lines, **0 new LNK2005 symbols** |
| Real VC7.1 link, owners | 4 new owner objects + 5 definers v HEAD's owners: 0 v 0 lines, **0 gained** |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x0089CE70 `-` -> agree_pdb) |
| Booking | UNMATCHED_ROWS -2, UNMATCHED_NOW -2, RESERVED marked 2 |

Last line of a passing run: `P33_G06_GATES_PASS`.
