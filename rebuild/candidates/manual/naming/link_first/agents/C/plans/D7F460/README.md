# 0x00D7F460: do its two differing `??_G` copies behave like the landed functions?

Yes, both. Asked by account A (RS1 `ON_HOLD.tsv`), done by account C's builder CB3, run again by C with the same output.

| Copy in the row's object | Landed home | Difference | Runs, all the same |
|---|---|---|---|
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | the home expands the class's destructor in place, the copy calls it (0x004AA840) | 25 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | the same, the copy calls 0x007E74D0 | 75 |

`amini.py` runs home and copy over the same memory in a small interpreter: flags 0, 1, 2, 3 and -1; no count block, or count 0, 1, 2 and 7; for the second class no weak block, or weak count 0 and 1. It compares each DeleteFunc and
operator delete call with its argument and the object's memory at that moment, the memory at the end, the return value, esp and the saved registers. `amut.py ret` and `amut.py mask` put one mistake each into the copy (another return value; flag mask 2 in place of 1); both are reported in both classes. `out.txt` has the output.
It needs FABLE_EXE, LT (the lane_tools folder) and L (a folder with `d7/new.obj`, the row's object after RS1's edit).

Not modelled: a DeleteFunc that itself changes the object, and exceptions. RS4 `COPIES_CAUSES.tsv` lists both copies as "same" too. It lists a third differing copy in this row, `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0), also as "same"; this comparison does not cover it.
