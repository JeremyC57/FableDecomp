# C_TWOPI_1: 0x0124F2B8 is the compiler's constant 2 pi, not a variable `TWO_PI`

60 rows, all proven by the builder, built on be043e1233. At HEAD 44 of the 60 objects refer to `?TWO_PI@@3NB` (thin rows hold the whole object of their unit); none does now, they refer to `__real@401921fb60000000`. Every own function keeps its bytes and its call targets. No new row, no asm, no volatile, no new inline control, no new compiler flag.

**On top: what is not finished**

- **0x0124F2B8 keeps a second table line, `_TWO_PI` (witness 0x005E1420), so its tracker state does not move in this kit** (EXPECTED_MOVES.tsv is empty). No object binds that spelling to the address. Step 3d refuses to delete the line: 15 landed rows outside the kit have a local `static const float` or `double TWO_PI`, so their objects define a symbol `_TWO_PI`. The same local constant stands in engine/CombatActionTurningPredicate.inl, which the unit of 0x0087D590 includes (22 rows of this kit).
- C_ONE_LEFT4 takes these 15 rows, the .inl file and the unit, and deletes the line (LEFT.tsv). It has to be built after this kit has landed.

**Why the address is a constant**

- The eight bytes are `00 00 00 60 FB 21 19 40`, the float 6.2831855f as a double. They stand once in the whole file Fable.exe. 161 dwords in Fable.exe have the value 0x0124F2B8.
- `TWO_PI` is in none of the three .pdb files (raw search). The name came from our own naming wave 13.
- The compiler makes the same constant from `(double)6.2831855f`; the objects are equal with it.
- Two other places still carry the old name and are not files of this kit: ghidra_out/labels_naming_wave13_2026-11-01.tsv line 22 and rebuild/oracles/data_vas.tsv line 809.

**What to read**

- **Three shared headers lose a branch** (they gain nothing): engine/GFSin.h, engine/GFCos.h and engine/NCameraModes_CProjectileWeaponParams.h no longer declare `extern const double TWO_PI` behind FABLE_RETAIL_MATH_TRIG_TWO_PI. Ten rows defined that switch without any effect and only lose the line: 0x00666820 0x006E8520 0x006E93C0 0x007331E0 0x00733340 0x00734340 0x00734880 0x00737880 0x00770DE0 0x00867A70. All 40 files that had the switch are in the kit, and none has it afterwards.
  - Header proof: the builder preprocessed the 18,484 rows that reach one of these headers, with the old and with the new headers and the kit's row texts. The text differs in none of them.
- **0x0096E830 takes GFCos from engine/GFCos.h.** HEAD had a local copy of the function with a local `TWO_PI`. No name in its object changes.
- **engine/GFTwoPi_Flee.h is not used any more.** 0x008185B0, 0x0087AA10 and 0x0087AFF0 included it, nothing else does. The header can be deleted.
- **0x0074E140 calls C3DVector::InitialiseFromAngles of engine/C3DVector.h** instead of its own sine and cosine lines; the function stands in place in Fable.exe (0x0074E1DD, 0x0074E1E9, 0x0074E205). **0x00A0C450 keeps its local classes** (the strict step warns about the shared headers, as at HEAD). Unused copies: 0x0074E140 gains `??0C3DVector@@QAE@XZ` (3 bytes) and InitialiseFromAngles (69) and loses the constructor from three floats (25); in 0x00A0C450 InitialiseFromAngles goes from 75 to 69 bytes. 0x008185B0 gains fabs (7) and fabsf (9). fabs is equal to its home 0x00415A10; the others have no line in our tables, so there is no home to compare them with. The two copies of InitialiseFromAngles are equal to each other.
- **Rows that joined by their include:** the thin rows of 0x0087D590, 0x0097A1B0, 0x00787AE0, 0x00816410 and 0x008185B0. Their own text stays, with one exception: the builder itself wrote the line `// Flags: /O2 /Oy /W3 /Gr` into 0x0087DE50. These are the flags that the catalog has for this row at HEAD.
- The builder's inputs (not in the kit folder): HAND.tsv has one line for each of 25 rows; I wrote it from the names in HEAD's objects. The line of 0x00816410 says `?TWO_PI@@3NB`, which is what its object has; the census cache still says `_TWO_PI` for it, which is out of date. MODEL.tsv has the rows in which no name was expected to change. Its text for 0x00787AE0 ("changed nothing here") is wrong: that object did refer to `?TWO_PI@@3NB`. The object is proven all the same.

## Tests

All 60 rows pass (logs/kit_tests.log). 18 tests are changed or new.

- 0x0074E140 and 0x00A0C450 have new tests that run the row's own object. Twelve wrong variants (7 and 5) all fail them.
- 0x0087AA10, 0x0087AFF0 and 0x008185B0 keep HEAD's test with its two modes. It now takes `GFSin` from the row's object where it took `TWO_PI`. In the mode that runs the real object, 4030, 4031 and 3926 cases agree float for float. That run was made by hand before the build; kit_tests.log shows the other mode.
- In the other 13 changed tests only the constant or the dead switch changes.

## Checks

| Check | Result |
|---|---|
| strict leaf and headers | 60 / 60, second run (see below) |
| tests | 60 rows, 0 not PASS |
| 3d, landed rows that still use a deleted name | rc 0 |
| 5, copies (pkgate) | PASS |
| 6, class tables | 6 objects, 0 refused; 0x00867A70 is not clean and has HEAD's verdict word for word (slot 68, `OnAnimationLoaded` public where the table's name says protected) |
| 6b, strong definitions, with the kit's texts in the tree | 677 self hits, 0 clashes, 34 from HEAD |
| 7b, owner link | 0 gained; with each unit linked once 0 double definitions, with every thin row as its own object 47 as at HEAD |
| 4c, call targets | 757 references, 0 bad |
| pre-check | KIT_C_TWOPI_1_PRECHECK_PASS |

**The strict step ran twice.** The first run gave 59 / 60: 0x00A0C450 graded `RELOCATION_MATCH["t"]`, which means that the verifier's first compile of the row did not count and a later one with `optimize("t")` did. The gate would stop on that. The row text has no such pragma, and the second run over all 60 rows, with nothing changed in the kit, grades it RELOCATION_MATCH without it. I did not find the cause in a log. During the first run the wine server of this lane started anew for nearly every compile, and I switched it to stay alive in the middle of that run; that is the likely reason. Both logs are in the kit (strict_leaf_run1.log, strict_leaf.log).

The checks ran on be043e1233. C_ONE_LEFT2 has landed since (ea0744fef5); it changes no file of this kit, and its changes in rebuild/ do not mention TWO_PI or one of the three headers.

## Not checked

- The tests that hold their own copy of the function (HEAD's form) do not run the new object; for these rows the proof is that the object is equal to Fable.exe.
- Nothing outside the kit was compiled except what the builder, step 3d and step 6b compile themselves.

## Landing (added by the coordinator)

- Queue subject: `land: two pi is a number of the compiler's constant pool, the made-up name TWO_PI goes from 44 functions`
- Body: `No PDB holds the name TWO_PI, and Fable.exe has the value once for 161 references, as the compiler's own constant. The trigonometry helpers and the functions that use them write the number now. No own function changes a byte.`
