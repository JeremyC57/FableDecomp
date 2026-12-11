# UpdateForeground

The baseline compiles to 1,134 bytes. Offsets +0x1E9 and +0x1ED contain swapped member displacements in the new-array count. All four mapped inline copies agree with retail. The fragile neighbour at 00BE6F70 recompiled to all 2,654 bytes on the FIX9 header tree.

| Draft | Source change and evidence | Retail comparison |
|---|---|---|
| 01-locals | Ego_d and FableWin name campos, header_size, overflow_check, patchx and patchy. Restored their names and ordinary scoped loops. | 1134/1134, same two offsets |
| 02-typed-box | Replace the offset cast with the shared CLandscapeBackgroundTreeNode model. FableWin PeekBoundingBox at 02CC8420 returns the named member; the retail layout asserts +0xA8. | 1134/1134, same two offsets |
| 03-vector-copy | Editor constructor at 018BFF40 assigns X, Y and Z in order. Use the shared header's original copy constructor spelling. | 1134/1134, same two offsets |
| 04-square-xyz | Editor GetSquaredMagnitude at 01907260 sums X squared, Y squared and then Z squared. Select that exact header body. | 1134/1134, same two offsets |

FableWin at 02CC7AE9 evaluates width times height before GetFileHeaderSize(). At 02CC7C00 the debug build also evaluates width times height for new[]. Simply reversing the source operands contradicts that debug source evidence and does not settle the retail compiler decision. The original name of the patch initialiser is ?Initialise@CEngineLandscapePatch@@QAEXPAVCEngineLandscapeMap@@JJ@Z, identified by the editor call in the inner loop; the prior registered name at 00BF3700 requires a binder port if this row lands.

The fifth draft also restores the assertion from FableWin 02CD3154 that the vector's X and Y fields are consecutive, as well as the two map assertions at editor lines 170 and 179. The normal release form and original nested condition still give 1,134/1,134 bytes with the same two displacement differences.

06-patch-header uses the typed patch/map layout shared with the second FIX, including the 36-byte file header, typed palette, debug overlay and movable-resource base. The image still differs at +0x1e9 and +0x1ed only.

Additional shared-header trials in rows/00bdc510 use the full original diagnostic strings. Keeping the dead diagnostic inside the live predicate or short-circuited diagnostic chain retained the 1,134-byte length and differences at +0x1e9 and +0x1ed. Moving the full statement into the outer dead arm gave the same length and 545 differing overlapping bytes. Width times height remains the original expression in the debug build.

FableWin 01D2F810 and 02CCFA10 check that Info and Data are either both null or both non-null before returning. The lowercase get at 02CCFB70 calls Get. operator-> at 02CCF540 checks Data before returning it. Three additional source probes restored all of these original checks. Compiling out the debug break, placing its condition inside the release dead arm, and keeping the condition around a dead report each retained exactly the two differing array-multiply displacements. The combined header tree with the two still-private declarations produced the same baseline. See accessor-review/GRADES.tsv.
