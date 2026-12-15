# Pass 33 kit g63: 0x007896AF and 0x007896E6 respelt from the `_Transform` stand-in to STLport `std::transform` (rename kit, ahead of the 0x0078891D row kit g64) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 47427fd739 + g62 (local simulation commit). Gated by `land_check.sh` on a clean
worktree (log `logs/land_check.log`). In-place rename kit: two landed rows change (OWNERS.tsv). The units come from the Codex package
`2026-12-14_codex_pass33_return/rows/0078891d/respell/{007896af,007896e6}`, read as data. No script from the package was run.

## Why
Held row 0x0078891D CTCMeleeTrap::PerformPossibleTrapDamage calls both transform copies (0x00788993 and the next call). The landed rows
use a local model whose leaf is the bare prefix `_Transform` (tracker: standin). Their emitted symbols use a vector with no allocator and a
struct functor, so they match no PDB record.

Naming evidence (for the owner's attention):
- Ego_r names these instantiations `std::_Transform<...>` (with tc_trap.obj's tag `?A0xedf0dd2a`).
- FableWin names the same instantiations `std::_Transform1<...>`.
- So two PDB sets disagree. Both are Dinkumware spellings: GOTCHAS NF28 says Ego_r's containers are 16 bytes v retail STLport's 12.
- Retail's STL is STLport 4.6.2, which has no `_Transform`. Its algorithm is `transform` (stl/_algo.h).
- The landed sibling 0x0080EC50 (same functor, explosion hits) is already `??$transform@...@std@@` (tracker agree_std).
This kit uses the STLport spelling, as 0x0080EC50 does. If the owner rules for a PDB spelling, these two rows and the row kit g64 need the
`_Transform` form instead.

## What this kit does
- Replaces the two landed sources and tests with the Codex units: shared headers (`engine/CThing.h`, `engine/CIntelligentPointer.h`,
  `stlport/fable_containers.h`, `stlport/fable_algorithm.h` under `FABLE_RETAIL_STLP_TRANSFORM_PASS30`), and the anonymous-namespace
  functor class. Bytes still match retail.
- Catalog: both gain CompilerFlags `/Gr /Os`, the tc_trap.obj size build, matching the source `// Flags:` lines.
- MANIFEST_RELABEL / LABELS: `std::_Transform` -> `std::transform`.
- Table: delete `?push_back@?$vector@PBVCThing@@@std@@QAEXABQBVCThing@@@Z` at 0x0049C450 (witness 0x007896AF). The units call the
  allocator spelling, which the table already binds there; no other landed source spells the old one (census 0).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 0, NOADDR 12, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 2 new owner objects v HEAD's (no landed definer of their external symbols): 0 LNK2005 lines either side |
| Residual binders (3b) | 0 |
| Tracker | 4 moves == `EXPECTED_MOVES.tsv` |

Tracker moves:
- 0x007896AF and 0x007896E6 standin -> agree_std.
- 0x0049C450 split_fixable -> agree_pdb: its last non-PDB caller spelling goes.
- 0x008099B0 standin -> agree_unverified: the bare leaf `_Transform` is now only its own, so it is no longer an address-shared stand-in.

Last line of a passing run: `P33_G63_GATES_PASS`.
