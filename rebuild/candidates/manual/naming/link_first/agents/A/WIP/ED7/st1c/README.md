# C_STRONG_1C: two reduced callers of ImeUi.cpp give back their names

Rows: 0x00CB2F80 0x00CB3420, both proven by the builder. No function changes, no row name moves, no header, no catalog line.

Each row holds a static of ImeUi.cpp and a cut-down caller, which is there so that VC7.1 chooses the static's registers as in the original. The two callers had the names of real functions with rows of their own. They have helper names now, in the style that stands in this unit already, and a comment that says what they are:

| row | caller before | caller now |
|---|---|---|
| 0x00CB2F80 | `ImeUi_RenderUI` (home 0x00CB38E0) | `ImeUi_DrawImeIndicator_caller` |
| 0x00CB3420 | `GetReadingString` (home 0x00CB4340) | `ImeUi_GetReadingWindowOrientation_caller` |

The two new names are descriptive, for a stand-in and for no address. Each is defined once.

**On top: what is still open, as at the head**

Read from objects of the six ImeUi rows: the four others compiled at 456c9d9095, the two of this kit from the kit (logs/imeui_doubles.txt).

- **0x00CB38E0 is not the only definer of `ImeUi_RenderUI`.** 0x00CB48A0 defines it too, and 0x00CB38E0 defines `ImeUi_ProcessMessage`, the function of 0x00CB48A0. Both are strong in both objects, with the same bodies, so there is no wrong code, but a plain link refuses them. In the first build of C_STRONG_1, 0x00CB38E0 was proven as a thin row of 0x00CB48A0, without a tool change; that would end both doubles. (That build's 0x00CB48A0 also held the body of `DrawImeIndicator`, so it would need its own proof.)
- `GetReadingString` has one definer now, 0x00CB4340.
- **The two statics do not reach their real callers.** The objects of 0x00CB48A0 and 0x00CB38E0 want `DrawImeIndicator` from outside, that of 0x00CB4340 wants `GetReadingWindowOrientation`, and these exist only as statics in the rows of this kit. No source or header of the tree defines either of them in another way, so a full link finds neither. ImeUi.cpp as one unit ends that.

## Tests

The test of 0x00CB2F80 holds its own copy of the function and of the reduced caller; the caller has the new name there too. The test of 0x00CB3420 stays as it is; it has no such caller. Both tests run on their own copy of the function's text, not on the row's object, as before. No new wrong variants were run, because no function changes.

## Results

- builder, at 456c9d9095: 2 rows proven, 0 renames, 0 table lines, 0 lines left
- strict leaf and headers: 2 of 2 MATCH or RELOCATION_MATCH with PASS
- tests: 2 of 2 PASS
- 3d: orphan_check rc 0, "0 symbols lose their last address". It looks at names that lose an address only, so it says nothing about a helper without one, for these two as for the five that stand in the unit already (0x00CB26B0 0x00CB2710 0x00CB27F0 0x00CB2820 0x00CB2D90).
- 6: 91 references, 0 bad
- 6b: 0 clashes, 0 debts of the head
- 7b: 0 duplicate lines, 0 at the head; gained 0
- package gate PASS, pre-check PASS

Deviations and hand-written lines: none.

## Not checked

- No full link and no run of the game.

## Landing

- Queue subject: `land: two reduced callers in the ImeUi rows give back the names of real functions`
- Body: `The rows of DrawImeIndicator and GetReadingWindowOrientation each hold a cut-down caller that had the name of a real function with a row of its own. The callers have helper names now and a comment that says what they are. No function changes.`
