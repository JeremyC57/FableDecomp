# N1_TOOLS1: respell_batch proves a binder row whose class model changes by the leaf COMDAT, with the unchanged self

One patch against origin 284770d9fc (`patches/01_respell_batch_binder_leafeq.patch`, 4 added lines in
`naming_batch/respell_batch.py`). `git apply --check` is clean. Nothing changes until the coordinator applies it. The shared gate
(`coordinator/kit/land_check.sh`) is not touched.

## The gap
`respell_batch.py build` proves a row with objeq_rename (the whole object). It falls back to leafeq only for a **self** respell. A
**binder-only** row cannot use leafeq, even when its class model must change for the binder's name to be right, for example a placeholder
base class replaced by its shared header. With the shared header the object gains an out-of-line base ctor call in scaffolding and a
different vftable, so objeq_rename fails while the graded COMDAT is unchanged. Kit N1_IDB (0x0099A300's placeholder binders) is the
first case: 4 rows revert with `objeq_rename fails`, and a manual leafeq passes 4 / 4.

## The patch
When objeq_rename fails, the row has no self pair, exactly one call pair, and a known HEAD self that the pair does not rename, leafeq
runs with head_leaf = new_leaf = the HEAD self and that one pair as its map. The LEAFEQ.tsv line it writes is
`address self self X P`, which the shared gate's step 7d already reads. Rows with a self pair are unchanged.

## Test
Kit N1_IDB's build with the patch: `build: 4 rows proven, 4 renames, 4 leafeq` (without it: 0 proven, 4 left with `objeq_rename
fails`). Its shared gate then ends `KIT_N1_IDB_GATES_PASS`, with LEAFEQ PASS 4 / 4 at step 7d (`N1_IDB/logs/land_check.log`).
Kit N1_IDA (binder rows, objeq) is unaffected: its rows pass objeq_rename first.
