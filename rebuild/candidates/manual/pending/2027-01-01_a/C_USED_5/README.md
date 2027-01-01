# C_USED_5: four inventory lists delete the parameters of their actions, and projectile aiming tests the view cone as Fable.exe does

Five rows change their source, all proven by the builder on 6194141315. Their own functions were equal before and still are. What changes is one function that each row's object brings along and uses. No header changes.

The head has moved since, to d4cc0aba48 (C_STRONG_2C). That changed none of the six rows, and none of them reads one of its three libpk headers.

rows.txt has a sixth row, 0x005F519F. The builder proves it again because of its dependencies; its files are not in the kit.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x0059D270, 0x0059ED42, 0x0059FEE3, 0x005EEFF2 | the object has its own `~CAction` 0x0053FD00 of 20 bytes, which only empties two lists. The parameters of the action are never deleted | `~CAction` is only declared, so the row calls 0x0053FD00. That deletes every parameter whose type is not COMPONENT (1) |
| 0x00803D60 | `CThingFilter_IsInFOV::operator()` 0x006A7270 adds the squares as (y*y + x*x) + z*z | the copy is byte for byte 0x006A7270, which adds (z*z + x*x) + y*y |

- The cure is a switch that the shared headers already have: FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26 in the four rows; FABLE_RETAIL_CTHINGFILTER_ISINFOV_TWO_RETURNS and FABLE_RETAIL_C3DVECTOR_NORMALISE_PAREN_SQUARES_XYZ in 0x00803D60.
- No copy that was equal to its home is different now, and no new differing copy appeared (logs/copies.txt, one line per function that changed).
- Two other copies in 0x00803D60 still differ in form, as at the head: `GetAllThingsInRoughArea` 0x0080A550, which the row uses (read line by line: the same tests, calls and order), and `C2DBoxI::C2DBoxI`, which nothing in the object uses.
- In 0x0059ED42 two more differ in form, as at the head: `CVectorMap::LowerBound` 0x0040F020, which the row uses (only the address of the middle element is formed earlier), and `CThing::HasTC` 0x004118C0, which the row does not use.

## The order of the squares can be seen

The test "at the eye" compares the squared distance with 0.01. For the offset x = 3d486afe, y = 3db29716, z = 3aa644eb (floats as bits) the sum is exactly 0.01 in the order of Fable.exe and one unit in the last place less in the other. With the camera looking away from the point:

| Code | Result |
|---|---|
| Fable.exe | not seen |
| copy at the head | seen |
| copy of this kit | not seen |

Run in an emulator with the x87 at 53 bits, the precision that the game sets (0x0040135C; the device is created with D3DCREATE_FPU_PRESERVE). Three more such points are in logs/view_cone_emulator.txt.

## Tests

**The four list rows** have a new part in their test, on the row's own object. `DeleteData` of the object gets actions with 0 to 7 parameters of the types 3, 1, 4, 0, 1, 2, 1. Each parameter must be deleted once, in order and with flag 1, those of type 1 never, and the action itself is given back once.
- The body of `~CAction` in the test is the source file of row 0x0053FD00, included.
- All four pass now. With the head's objects all four fail with "number 0, type 3, was deleted 0 times".
- What the tests checked before is still there. 0x005EEFF2's model got class names of its own, and one vector<long> in it is a vector<int>, because the real names are in the object now.

**0x00803D60: the landed test does not show the cure.** It is the test the row had before, unchanged, and it passes with the head's object too (MODEL_TESTS.tsv). Main allowed this on 2027-01-01. A better test in the tree is not possible here:
- Linked with the row's object: the object leaves two functions of an unnamed namespace open. Their names carry a hash of the build path, so a test cannot name them, and the link fails.
- With the row's source included: tests are compiled with /Od, where both sums of the function are formed on their own. The cured source then fails like the old one, also with `#pragma optimize("gty", on)`.

What shows the cure instead: the copy in the object is byte for byte 0x006A7270 (logs/copies.txt), the emulator run above, and a test on the object that I ran by hand.
- Test: logs/view_cone_test.cpp.txt. To run it, put it in the place of the row's test in a folder that also holds the object as `on/00803d60.obj`. The names in its two lines with `?A0x` must be those of that object.
- Command: `python3 -B keep/ED6/U3/tests/tt7.py <folder> 00803d60`, from the scratch folder of the session.
- Result (logs/tests_on_both_objects.txt): PASS with the object of the kit, FAIL with the head's on the first of the four points.

**Planted mistakes** (logs/variants.txt): 73 changes, 70 noticed. 55 of them are in 0x00803D60 and were judged by the hand-run test, not by the landed one; there 52 were noticed. The three others have no effect or nearly none:
- a 0.0 that becomes 1e-45;
- a bit that is shifted out of the word;
- the lowest bit of the index into the table of inverse roots.

## Checks

```
build: 6 rows proven, 0 renames, 5 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 6 row objects, 183 self hits compiled, 0 clashes, 11 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_5: 6 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=6; gained 0
CALLTARGETS C_USED_5: 780 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 6 / 6 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_5 6 rows, 0 not PASS
PKGATE C_USED_5 PASS
KIT_C_USED_5_PRECHECK_PASS
```

- Stage hash 756f5d9d687331e49bb2b8a4c9cf324843ebaf81 (9 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files.

## Landing

- Queue subject: `land: inventory lists delete the parameters of their actions`
- Body: `Four rows that fill the inventory and shop lists brought a destructor of CAction that leaves the action's parameters undeleted; they call the one of Fable.exe now. The view-cone test that projectile aiming uses adds its squares in the order of Fable.exe, which decides points at the very edge.`
