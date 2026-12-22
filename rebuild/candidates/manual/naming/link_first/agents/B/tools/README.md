# B's checking tools

`calltargets.py`: does every call and data reference of a kit row's own function go to the function its name stands for? RELOCATION_MATCH does not judge a name that has no binding yet.

- Run from a current checkout, after the gate, on its working folder: `python3 -I calltargets.py KIT_DIR GATE_DIR --exe Fable.exe`. Exit 1 = at least one BAD line.
- Known bad case, which it reports: 0x00C77650 as a thin row of 0x00C77440 (first draft of B_OWN_2) names `??1CVtable_012bf050` (0x00C74450) where retail calls 0x00C775A0.
