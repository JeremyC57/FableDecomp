# Census kit g12: the 39 EH funclet rows 0x012114F4..0x01216E40 grade as funclet slices, each offset proven (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 11bec0c85d (g05-g08 and g11 staged, not landed; this kit touches none of their files,
so it lands in any order with them). Gated by `land_check.sh` on a clean worktree at that HEAD (log `logs/land_check.log`).

## What this kit does
The full census (`../../2026-12-14_full_census/NOT_LANDED.tsv`) found 39 catalogued EH funclet rows that the project grader marks DIFFER.
Their oracle name was `_global::Unwind<addr>` (no `@`) and their source had no `funclet block offset` line, so `recheck.py` set no
`funclet_offset` and vland compared the whole parent `$L` block against the 11-24 byte oracle (DIFFER(857v11) and the like). The fix is
to the name and the Grade line, not to code:
- `ORACLE_EDITS.tsv` (applied by `land_check.sh` step 1c): `rebuild/oracles/auto-re-candidates.tsv` name `_global::Unwind<addr>` ->
  `_global::Unwind@<addr>` for all 39.
- Each source gains a `// Grade: EH funclet slice ... funclet block offset 0x<n> ...` line with its proof (38 sources: four comment
  lines after the comment head, nothing else changed).
- **0x01214FE0** held a row-local copy of its parent 0x00C3DA60 CCodaContext::Create2DSource. Its comment said the parent was not
  landed then; it is landed now. That copy gave 0x00C3DA60 a second strong body text. The source is now the standard funclet form:
  a comment head, the Grade line and `#include` of the landed parent.

## Offset proof (`FUNCLET_PROOF.tsv`, `tools/funclet_proof.py`)
The census warned that the funclet extractor accepts a relocation-masked match anywhere in the block when the expected offset misses.
The 8-24 byte slices can match at several offsets (15 of the 39 do), so a slice match is weak proof. The proof here uses the whole
block instead. For each row the tool takes these steps:
1. It compiles the parent's TU with the funclet row's catalog flags.
2. It finds, in retail, the `__ehhandler$` thunk that follows the funclet (`mov eax,FuncInfo ; jmp __CxxFrameHandler`).
3. It sets the retail block start B = thunk end − length of the compiled `$L` block.
4. It requires the **whole** compiled block to equal retail [B, thunk end) under a relocation mask. Every non-relocated byte must be
   equal: frame displacements, the other funclets and the thunk.

The offset is then funclet address − B, fixed by the block's placement. It is not searched. The tool also checks that every relocation
in the slice whose symbol the table binds points at retail's target (`rel=n/n`). 17 rows have no table-bound relocation in their
slice (`rel=0/0`). For those rows the whole-block equality is the proof. All 39 lines are `PROVEN` with `whole=ok`. The offsets agree
with the address order inside each parent block: 0x01211DE8 / DF3 / DFE are at 0x0 / 0xb / 0x16 of one 43-byte block, and so on.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 39 / 39 RELOCATION_MATCH, test PASS (graded as funclet slices at the proven offsets) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` (each row's parent leaf) | EQ 67, NOADDR 403, **NEQ 0 gained** against the HEAD objects (13 NEQ copies the HEAD objects already have) |
| vtgate2 | 10 objects with a vftable, 10 OK |
| Real VC7.1 link | in-place kit: the 39 new objects + 19 landed definers v the 39 HEAD objects + the same definers: 39 v 39 LNK2005 lines (each funclet row's object carries its parent TU, as at HEAD), **0 gained** |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (empty) |
| Table | no change |
| Booking | UNMATCHED_ROWS -0, UNMATCHED_NOW -0, RESERVED -0 |

Last line of a passing run: `P33_G12_GATES_PASS`.

Notes:
- The oracle lengths are kept as catalogued: 18-24 bytes for a funclet that ends its block, which includes the 10-byte thunk.
  `rebuild/manifest/manifest-gaps.tsv` already records those thunks as gaps of these rows. That is how the census graded them, and it
  is not changed here.
- `OWNERS.tsv` gives pk_all each row's parent leaf, since the object is the parent's TU. 0x01215000 / 0x01215080..0x012150A1 carried a
  `$L` / `.text$x` Leaf line at HEAD.
- `land_check.sh` is g11's script plus `ORACLE_EDITS.tsv` (step 1c) and a residual-binder census for table replace / delete lines
  (step 3b; none here).
