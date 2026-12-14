# Pass 33 kit g57: 0x005D8167 is CPersistTraits<unsigned long>::TransferIn, not <long> (identity respell; ahead of row kit g58) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 76bc1f6038. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`).
In-place rename kit: two landed rows change (OWNERS.tsv). No script from the Codex package was run.

## Why
Held Codex row 0x00677970 calls 0x005D8167 as `?TransferIn@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCStringParser@@AAK@Z`. It reads the
ControlledCount `max_count`, which it passes to the PDB `??0CReactionFrequencyTraits_ControlledCount@@QAE@KMM_N@Z`. The landed row 0x005D8167 and
its witness 0x009E8C10 (CRGBColour channel temporaries) spell it `...CPersistTraits@J@@...AAJ@Z`, so the address went agree_pdb -> split_pdb_multi.
Both names are FableWin names. Retail has no identical-code folding (GOTCHAS nf380), so only one of the two instantiations is at 0x005D8167,
and the evidence settles which:

| Evidence | <unsigned long> (K) | <long> (J) |
|---|---|---|
| retail neighbour | 0x005D8167 TransferIn is followed directly by 0x005D8185, `CPersistTraits<unsigned long>::TransferOut` (engine/CPersistTraits.h, landed row 0x005D8978's callee) | the O2 body 0x005CC6A0 (same statements, no direct caller) is followed directly by 0x005CC6C0, `CPersistTraits<long>::TransferOut` |
| FableWin.pdb order | TransferIn<K> 0x0189B010, TransferOut<K> 0x0189B040, in the TU that first instantiates them (CActionInputControl / ETutorialCategory persistence: input settings, as retail's 0x005D8xxx input-key TU) | TransferIn<J> 0x018986E0 beside TransferOut<J> 0x01898790 (CPersistContext_TransferableComponent TU) |
| retail callers of 0x005D8167 | 0x00677F05 (the count, typed unsigned long by the PDB ctor parameter it feeds) | 0x009E8DBC / 0x009E8DFF (CRGBColour channels: a 4-byte temporary the PDB does not type; a J copy in that TU would sit in the persist TU, and none does) |

So 0x005D8167 = `CPersistTraits<unsigned long>::TransferIn`, and the long twin is 0x005CC6A0. This kit fixes the model, not the row: there is
no cast and no row-side table edit.

## What this kit does
- 0x005D8167 (replace source): the explicit instantiation is `CPersistTraits<unsigned long>::TransferIn`. The bytes are the same
  (RELOCATION_MATCH), and the identity evidence is in the file. Its old model-only test is unchanged.
- 0x009E8C10 (replace source): the four channel temporaries are `unsigned long` read through `CPersistTraits<unsigned long>` (RELOCATION_MATCH).
- Tables:
  - reloc_bindings: replace J -> K at 0x005D8167 (witness 0x009E8C10).
  - self_symbols: the line of 0x005D8167 is added (there was none).
  - catalog Module, oracle name and manifest relabel `CPersistTraits<long>` -> `CPersistTraits<unsigned long>`; label.
- `land_check.sh` (g51's) gains one rule in the pk_all owner comparison. A HEAD NEQ copy whose symbol this kit respells (TABLE_CHANGES
  `replace old -> new`) is compared under the new spelling. Here 0x009E8C10's object emits its usual pick-any copy of 0x005D8167
  (31 v 30 bytes: the O2 form of the size-optimised body). HEAD's object has the same NEQ copy under the J name, so it is HEAD's debt
  renamed, not a gained copy. Tried and dropped: a declaration-only specialisation in 0x009E8C10 to stop the copy, which grades DIFFER(1160v1134).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | 0 gained NEQ (the one NEQ copy is HEAD's, renamed by the kit, same lengths 31 v 30) |
| vtgate2 | no vftable |
| Owner link (7b) | 0 LNK2005 lines, gained 0 |
| Residual binders (3b) | 0 (no table line and no landed source spells the J name at 0x005D8167) |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (0x005D8167 stays agree_pdb, now under the K spelling) |

Last line of a passing run: `P33_G57_GATES_PASS`.
