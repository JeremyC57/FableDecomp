# B's checking tools

`calltargets.py`: does every call and data reference of a kit row's own function go to the function its name stands for? RELOCATION_MATCH does not judge a name that has no binding yet.

- Run from a current checkout, after the gate, on its working folder: `python3 -I calltargets.py KIT_DIR GATE_DIR --exe Fable.exe`. Exit 1 = at least one BAD line.
- Known bad case, which it reports: 0x00C77650 as a thin row of 0x00C77440 (first draft of B_OWN_2) names `??1CVtable_012bf050` (0x00C74450) where retail calls 0x00C775A0.

2026-12-22, second version (based on the gate's own copy with CALLTARGET_OK.tsv): it also compares every `__real@` constant the function uses with the bytes at the retail address (BAD VALUE, exit 1).

- Tested on eight rows of DATA_VALUES.tsv: 12 of 12 known wrong references reported (0x00657240, 0x006D72D0, 0x0082FED0, 0x009A25D0 three, 0x00C0AAD0, 0x00C90D40, 0x00CFD6C0 two, 0x00DA4E30 two); their other 30 constants are right and not reported.
- Control: 24 landed rows with 37 constants, no line.

`respell_batch_witness.patch` (2026-12-22, for tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py): definer_check picks a new witness by the spelling only. In B_OWN_1 it kept `?_Push_heap@@YIXPAUSPair@@JJU1@USLess@@@Z` -> 0x004CB640 with witness 0x004D04F0, which uses that spelling for 0x004CFD80. With the patch such a line goes and the line for the right address is added. `test_witness.py CHECKOUT PATCHED_FILE`: five cases on made-up tables.

calltargets.py, third version (2026-12-22, A's two wishes after the scan of all rows; based on the gate's copy):

- A `__real@` name at another address than its table line is no error when the value there is the same (0x00AEB8C0, 0x00B4AC10: 0.0).
- The hash of an anonymous namespace (`?A0x` + 8 digits) is not compared, and an adjustor thunk `??_G..@@W..` is also looked for as `??_E`, the name VC7.1 gives it. Two anonymous functions of one name in different files count as one name, so a mix-up between those two is not reported.
- Tested on eight rows with a hash and eight thunk rows that the second version did not read or was not asked to: all 16 read, no line; 0x00662410 (BAD) and 0x00C9DD40 (BAD VALUE) are still reported.

leafeq_per_offset.patch (2026-12-22, for the gate's `leafeq.py` and one line of `land_check.sh`): a LEAFEQ.tsv line may carry a sixth column, the hex offset of one relocation. It then holds for that relocation only, and only between two `__real@` constants.
Needed by 0x009A25D0: one wrong constant (1/256) becomes two right ones (1/1024 at +80c, 1/512 at +81a), which one new name per old name cannot say.
Tested on the row's two objects: right offsets pass; a wrong offset, a missing line and the same map without offsets fail; a line for anything but a constant is refused; an unchanged object passes as before.
