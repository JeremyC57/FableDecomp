# respell_batch.py: a name that changes owner within one build

Account B (B4), 2026-12-22, asked for by A. First case: `_M_erase` of the map<long, CCharString> tree in B_SH_PLACEMENT_2, from 0x00CD29F0 to 0x00451B4B.

- `respell_owner_move.patch`: against `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py` as at 6ddde2cc23.
- `test_owner_move.py`: goes into `naming_batch/`. 11 cases, among them: a name moves within one build; the build stops when one binder at the old address does not prove; it stops when the old table line stays.

What it does: a name that is still bound at another address is no second target when every row that binds it there (census binders, table witness, and the old home itself if the name is its self) gives it up in the same build.
The proofs are checked afterwards; one row that does not prove stops the build.

Checked: the new test fails on the unpatched file and passes on the patched one; the six existing `naming_batch` tests pass (B4). On the data of B_SH_PLACEMENT_2 the decision allows exactly that kit's two moves.
Not done: a full kit build with this file. B_SH_PLACEMENT_2 itself was built with an earlier private copy, which asked only for the table witness.
