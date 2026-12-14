# Pass 33 kit g55: 0x006FEE20 / 0x006FF9A0 constructors respelt to their PDB classes (rename kit; NAME_FIXES of held row 0x00677970) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp f9cada1fd9 (g53 applied in the gating tree; the kits share no file). Gated by
`land_check.sh` on a clean worktree (log `logs/land_check.log`). In-place rename kit: two landed rows change (OWNERS.tsv). No script from the
Codex package was run (the two bodies are the Codex pass 33 respell units `rows/00677970/respell/006fee20` and `/006ff9a0`, read as data,
with full headers added).

## Why
NAME_FIXES 0x006FEE20 / 0x006FF9A0: the landed constructors define the row-local model classes
`CReactionFrequencyTraits_ControlledCountRetail` / `CReactionFrequencyTraits_LinearTimeRetail` (`??0...Retail@@...`). Ego_r and FableWin both
carry `??0CReactionFrequencyTraits_ControlledCount@@QAE@KMM_N@Z` and `??0CReactionFrequencyTraits_LinearTime@@QAE@MM@Z`. Held Codex row 0x00677970
binds the PDB spellings (agree_unverified -> split_fixable at both). At HEAD the two rows fail strict headers / strict leaf
(0x006FEE20 HEADER_POLICY, 0x006FF9A0 LEAF_MISMATCH), and their objects' vftables `??_7...Retail@@6B@` fail vtgate2 (retail vftable not found).

Codex's own trial of this port (g22) recorded vtgate2 BAD lines. That was at an older base. On this base the ported objects give GATE2 OK
(`logs/vt_*.txt`), because the class chain headers (`FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24`) now carry the retail slots.

## What this kit does
- Both sources and tests are replaced by the header ports (engine/CReactionFrequencyTraits_LinearTime.h, engine/CReactionFrequencyTraits_ControlledCount.h,
  engine/CMainGameComponent.h for `GetConstantFPS`). File names are unchanged.
- Tables:
  - reloc_bindings: the two model vftable lines (`??_7...Retail@@6B@` at 0x01264B94 / 0x01264B64, witnessed by these rows) are deleted. The PDB
    class vftables are already bound there (witness 0x006FF930), so both vftable addresses leave split_fixable.
  - self_symbols: the two lines are replaced. Labels file added.
- Residual-binder census: the two old ctor selves (`RENAMED.tsv`) and the two deleted vftable lines. No landed source outside the kit spells them.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | NEQ 0 gained |
| vtgate2 | 2 objects with a vftable, 2 GATE2 OK (HEAD objects: GATE2 BAD) |
| Owner link (7b) | 0 LNK2005 lines, gained 0 |
| Residual binders (3b) | 0 |
| Tracker | 4 moves == `EXPECTED_MOVES.tsv`: 0x006FEE20 / 0x006FF9A0 agree_unverified -> agree_pdb, 0x01264B94 / 0x01264B64 split_fixable -> agree_pdb |

Last line of a passing run: `P33_G55_GATES_PASS`.

## 0x00677970 itself: owner decision, not in a kit
With this kit applied, the Codex row's only tracker regression left is 0x005D8167: agree_pdb -> split_pdb_multi. The row binds
`?TransferIn@?$CPersistTraits@K@@...AAK@Z` (unsigned long) at the address where landed row 0x005D8167 and witness 0x009E8C10
(CPersistTraits<CRGBColour>::TransferIn) bind `?TransferIn@?$CPersistTraits@J@@...AAJ@Z` (long). Both spellings are in the FableWin name set
(real, separate instantiations in the debug build). The two bodies are byte-identical, and both retail callers call the one address
0x005D8167. Which instantiation that address is cannot be settled from the name sets, and casting the row to `long` only to quiet the
tracker is not allowed. Recorded for the owner (see the findings of the last kit).
