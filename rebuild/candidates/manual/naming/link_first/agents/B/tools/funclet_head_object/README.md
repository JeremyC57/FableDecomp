# funclet_head_object: the builder proves an EH funclet row whose parent the kit respells

`funclet_head_object.patch` changes `naming_batch/respell_batch.py`, `coordinator/objeq_rename.py` and `coordinator/objeq_rename_negtest.py` and
adds `naming_batch/test_kit_sources.py`. Paths are under `tools/decomp_pipeline/linux_lane/lane_tools/`. Apply with `git apply` at the repo root.

## Reason

First case: 0x012167D0, the unwind funclet of 0x00C74360, in kit B_REVERB_1. Its file only includes the parent's source. The kit respells the parent and
edits a header that the parent includes, so `respell_batch.py build --headers` has to prove the funclet row too, and stopped:
`012167d0: objeq_rename fails`.

| # | cause | change |
|---|---|---|
| 1 | step 2 restores HEAD's headers and the row's own HEAD text, but not HEAD's text of the source it includes; its "HEAD" object had the kit's new names and no `.text$x` | `kit_sources` finds the kit's changed sources that the row's text includes, through any number of includes; step 2 restores them too |
| 2 | step 3 maps `$L` labels only, while land_check step 7c also maps `$T` (`lmap.py --tables`) | step 3 makes the objeq map with `--tables`; the leafeq map is as before |
| 3 | `.sxdata` holds symbol table indices; the compiler numbers its symbols differently, so the bytes differ while the entry names the same `__ehhandler` | `objeq_rename.py` compares `.sxdata` by the symbols it names: name after the map, storage class, section place, value |

With 1 alone, `.text$x`, `.xdata$x` and `.sxdata` still differ; with 1 and 2 only `.sxdata`.
A leafeq proof of the parent's function was the other way. It would not read the funclet, which stands in `.text$x`, so it is not used.

Point 3 also changes land_check step 7c, which runs the same `objeq_rename.py`.

## Tests

- `objeq_rename_negtest.py`, four new cases for an object with `.sxdata`: the handler's record moved to another index and `.sxdata` follows (PASS); it does not
  follow, it names another symbol, or an index that is no symbol (FAIL). 24 cases on the four objects of 0x012167D0 and 0x00C74360 and 170 on 40 HEAD objects
  with handlers: all as expected. With HEAD's `objeq_rename.py` two of the six cases on one object are not as expected.
- `test_kit_sources.py`: 8 of 8.
- The 9 existing tests of `naming_batch/`: all pass (16 skips in `test_decl_route.py`).
- B_REVERB_1's edits through `prep` and `build --headers` in a separate worktree at 49743de349: HEAD's tool stops at 0x012167D0 as above; with the patch the
  build ends with 23 rows proven, and 0x012167D0 is proven as a whole object, not by leafeq. No gate was run with the patch.
- Dropping one line of the rename map (`??3CDspOps`) makes the proof of 0x012167D0 fail in `.text$x`, as it should.

## Not changed

`head_obj` (used by `--decl`, `--hthin` and `--gthin`) restores the row's own text only. The same gap can arise there for an included source; no case is known.
