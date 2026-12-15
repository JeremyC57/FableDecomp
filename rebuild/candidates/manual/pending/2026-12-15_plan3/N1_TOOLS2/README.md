# N1_TOOLS2: respell_batch builds an Option S forwarder unit, and reads an empty `// Flags:` line as empty

One patch against origin a041062e76 (`patches/01_respell_batch_moved_forwarder_and_flags.patch`). It touches only
`naming_batch/respell_batch.py` (11 lines added, 2 changed). `git apply --check` is clean. Nothing changes until the coordinator applies it.
The shared gate is not touched.

## The gaps (finding N1_IDD-1)
Kit N1_IDD (0x00A696B0) had to be assembled by hand because `respell_batch.py build --headers` stopped twice.

1. **The owner row 0x00A698B0 had an empty map ("objeq_rename fails ... 0 map lines").**
   - The row was a kit row with its own LINES. Its X / P pair was dropped because X (`?FrameEnd@CPreallocTexturePool@@QAEXXZ`) is still a
     symbol of the new object.
   - The reason: X is now *defined* there. The kit moves the losing name's body into the caller's unit, per the ruling "a forwarder with
     its own retail body is a row".
   - The rule "X not in the new object" assumes a respell removes X. After the empty map, leafeq had no pair and the row failed.
   - Once the pair was kept, `pk_all` read the new body of X against X's HEAD target 0x009FC150 and refused it as a gained NEQ copy.
2. **The includer 0x00A6A670 was refused with "the source // Flags: line differs from the catalog".**
   - Its source has an empty `// Flags:` line followed by `// Inline-budget: ...`.
   - The pattern `^// Flags:\s*(.*?)\s*$` lets `\s*` cross the newline, so it read the next comment line as the flags.

## The patch
1. **Moved X.** X counts as respelt when every entry of it in the new object is a definition (section > 0) and the HEAD object only
   references it (no definition). The pair stays in the map and the existing binder leafeq path (N1_TOOLS1) proves the row.
   - `pk_all` skips that moved symbol alone. Its retail address is the kit's new row, which the shared gate's step 5 grades with the
     kit's SELF_SYMBOLS applied; N1_IDD's gate read EQ 6, NEQ 0.
   - Every other gained NEQ copy still reverts the row.
2. **Flags.** The pattern becomes `^// Flags:[ \t]*(.*?)[ \t]*$`, so it reads one line.

New rows (NEW_ROWS / BOUNDS / OPTION_S / SELF_SYMBOLS / EXPECTED_MOVES lines for the thin rows) are still added by hand. respell_batch
handles only landed rows.

## Test: N1_IDD rebuilt with the patch (`logs/`)
| run | input | result |
|---|---|---|
| A, `build_unpinned_header.log` | N1_IDD's first edits (header opt-in with the size assert unpinned) | `2 rows proven, 1 renames, 1 leafeq`: 0x00A698B0 by leafeq, and the includer 0x00A6A670 (it no longer stops on its Flags line). Its LEAFEQ.tsv and TABLE_CHANGES.tsv lines equal N1_IDD's hand-made ones (`logs/TABLE_CHANGES_rebuilt.tsv`) |
| B, `build_pinned_header.log` | N1_IDD's committed stage (assert pinned) | `1 rows proven, 1 renames, 1 leafeq`: only 0x00A698B0 differs. The staged source and header sha1s equal N1_IDD's FILES.tsv, and LEAFEQ.tsv is byte-identical (`logs/LEAFEQ_rebuilt.tsv`) |

Run B's files are byte-identical to N1_IDD's, so its regrade is N1_IDD's gate run: KIT_N1_IDD_GATES_PASS, regrade 5 / 5, LEAFEQ
0x00A698B0 PASS (56 bytes, 1 relocation).

Run A shows the Flags fix. Its unpinned header would still stop the shared gate at 4b, because 0x00A6A670 then preprocesses
differently: the `__LINE__` assert name moves. That is the gate's rule, so kits still pin moved asserts (rebuild_abi.h, `pin_asserts.py`).
