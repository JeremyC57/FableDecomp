# C_USED_3A: menus, searches and rewards that called a stand-in now run the function of Fable.exe

43 rows, all proven by the builder on 9e659fbb38. Every own function keeps its bytes and call targets. No shared header changes, no name moves, no new function, no asm, no new volatile. Three rows get the compiler flag /Gr.

**Still wrong at the head, and not cured here: 0x00AC8540.** Its copy of `COptimisedPrimitive::PaintSegment` (home 0x00AC8170) sets only the first face of a segment. Step 6b stops the cured row, because its copy of 0x0042AB73 would become pick-any with 62 bytes instead of 23. The row is in LEFT.tsv. It goes to C_USED_3B as one unit with 0x00AC8170; in a trial both own functions are equal that way.

**Also open, and not in this kit: 0x00CAB370 and 0x00CAC070.** Their copy of 0x00CA7780 is right code that calls `CMyBaseObject` under a name without an address. The cured files stopped the dry ship run: the same SDK class would stand locally in two files, and the renaming touches a line with the SDK's own volatile member. They go to C_USED_3B, in LEFT.tsv too. Their four unwind rows 0x01216F40, 0x01216F48, 0x01217080 and 0x01217088 stay as they are.

**What the reviewer should read first**

- Ten tests run the text of the row's file, compiled at /Od, and not the row's object (section "Tests").
- Two growth functions in 0x00A91640 still differ from their homes (section "Copies that still differ").
- The weapon menus: nine functions stand in one file now, eight of them as thin rows (section "The unit of the weapon menus").
- The three /Gr lines in CATALOG_EDITS.tsv, and six lines in PK_DEBT.tsv.

## The faults

These copies are not the rows' own functions. The rows' code calls them, except where the table says that nothing does.

| Fault at the head | Rows (home of the copy) |
|---|---|
| A stand-in body does nothing or something else: the weapon menus of the inventory build no entry | 0x005C66B2 (0x005C3E91), 0x005C8176 (0x005C47D5), 0x005C8459 (0x005C574E, 0x005C66B2), 0x005C9A95 (0x005C5F11, 0x005C8176) |
| `GetDef<CThingObjectDef>` stores the index itself as the pointer to the definition | 0x005E4430 (0x0042B040) |
| `CSmallVector<CEvent>::resize` never takes a new block | 0x006FB640 (0x006FADE0) |
| The opinion of the player leaves out his stats, the village and the faction | 0x00701750 (0x00700AE0) |
| The rewards of a container: no gold, no potion, no item | 0x0074EE90 (0x0074E860) |
| Another random generator: other values, another sequence | 0x00830260 (0x004978A0) |
| A search or helper calls a made-up function that exists nowhere | 0x004FF920 (0x00518130), 0x0076D4F0 (0x0076CFE0), 0x0091E750 (0x00915760), 0x0095AB50 (0x007FD110) |
| The copy calls a helper that Fable.exe has only expanded, so no address exists for it | 0x004C1060 and 0x004C10E0 (0x004C0560), 0x005F519F (0x005F4C8F), 0x00744FB0 (0x006A8240), 0x00752E00 (0x00751E80, 0x007525C0), 0x00761560 (0x00761280), 0x00761B50 (0x007649D0), 0x0082CEE0 (0x0082CD00), 0x008F2280 (0x008F28A0), 0x00A3D3E0 (0x00A3CF20), 0x00A91640 (0x00A96A90, 0x0066E370) |
| The code is right, but a global or a function in it has a name without an address | 0x0048E072 (0x0048DE44), 0x00537776 and 0x005379F5 (0x0052E470, 0x0052E4D0), 0x00841FC0 (0x00841DE0), 0x00B812F0, 0x00B814B0 and 0x00B81640 (0x00B806E0), and 0x00BD3070 (0x00BA9360, 0x00BA95D0, 0x00BA9830, 0x00BA9A70) |
| Wrong, but nothing in the object calls the copy | 0x00834530 (0x00835440), 0x0087CDF0 and 0x0087CEC0 (0x0062E900), 0x00B94540 (0x00B93E40) |
| One search leaves out a test for null that Fable.exe has | 0x0050A650 (0x00518340) |

- **Six more rows come along.** 0x005C3E91, 0x005C47D5, 0x005C4F42, 0x005C574E and 0x005C5F11 are the homes in the unit of the weapon menus. 0x0087E5C0 includes the file of 0x0087CDF0.
- **How the rows were cured:** with the shared headers and switches that exist, with the file of the landed home row, or with a declaration. logs/model.txt has one line per row.
- **Three functions are written out in the row, and the reviewer should read them:** `GetDef<CThingObjectDef>` in 0x005E4430 (text of the shared header, a strong definition as at the head; eight landed rows have the same), `GetOpinions` in 0x00701750 (text of its home row, strong as at the head) and `GetEvent` in 0x0091E750 (text of engine/CTCEntityEvents.h). All three equal their homes. 0x0091E750 also keeps its local `CEventChildHurtGoToMother`: a trial with the shared header of that class did not compile with the row's other local classes.
- **Proven names in place of made-up ones:** `CMainGameComponent::PMainGameComponent` 0x013B86A0, `NEngineInternal::GPCamera` 0x01436EA0, `NEngineInternal::GPPrimitiveRenderer` 0x01436E80, `DefaultBackBufferWidth` and `DefaultBackBufferHeight`.
- **Compared with the head's objects** (the kit's rows, compiled at the head and now): 73 differing copies are equal now or gone. No copy that was equal differs now.

## The unit of the weapon menus

- The nine functions call each other, so a file with one of them needs the others. They stand in the file of 0x005C3E91 now, in the order of Fable.exe. The other eight rows include it.
- **They belong together:** Ego_r.pdb has all nine in `tc_inventory_weapons.obj`, in the same order as in Fable.exe. FableWin.pdb has them in `tc_inventory_weapons.cpp`. Four pairs of neighbours touch without a gap. logs/weapon_unit.txt has addresses, sizes and places.
- **Each thin row finds its own function:** in all nine objects the row's own function is equal (strict check, and own function by name in logs/weapon_unit.txt).
- The unit sets FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER, which makes 0x0041C8C5 equal. Its header asks that no optimize pragma of the row stands above that include. The unit has one there, and sets its mode again behind it. All copies were compared with the file in this form.

## Inline controls

All stand between `#ifdef _MSC_VER` and `#endif`. logs/ablation.txt compares the objects with and without each.

| Row | Control | Without it |
|---|---|---|
| 0x005C3E91 (unit) | `optimize("s", on)` above the headers of the action parameters | three unused deleting destructors have 31 bytes, Fable.exe 29 (0x0041C88F, 0x0047CEBD, 0x0047CEF3) |
| 0x005C3E91 (unit) | `optimize("s", on)` above the functions | own functions differ: 0x005C3E91 has 2,032 bytes, Fable.exe 1,641 |
| 0x005E4430 | `optimize("s", on)` round `GetDef<CThingObjectDef>` | the copy of 0x0042B040 has 108 bytes, Fable.exe 98 |
| 0x00537776 | `optimize("s", on)`, kept from the head but below the includes | own function 562 bytes, Fable.exe 480 |
| 0x005379F5 | the same | own function 2,517 bytes, Fable.exe 2,102 |
| 0x00701750 | `inline_depth(0)` at two local sets in GetOpinions | the copy has 1,386 bytes, Fable.exe 1,322 |
| 0x00701750 | `optimize("s", on)` round small bodies | 0x004516E7 has 91 bytes, Fable.exe 40 |
| 0x00752E00 | noinline on `GetTurningAnglesAndCheckForTurningBody` | own function 373 bytes, Fable.exe 296 |
| 0x00A91640 | noinline on the copying of `C3DVector` 0x0066DDF0 | 0x0066E370 has 303 bytes, Fable.exe 270 |

Rows also set switches of shared headers that hold an inline control (`..._NOINLINE`, `..._FORCEINLINE`, `..._OUTOFLINE`). All of them exist already; the sources name the function each one is for.

## /Gr

CATALOG_EDITS.tsv adds `/O2 /Oy /W3 /Gr` to 0x0050A650, 0x005F519F and 0x00701750. It makes free functions without a written convention `__fastcall`. logs/calling_convention.txt lists every free function of the three objects, before and after.

- **Four called names turn from YA into YI:** 0x0050D600, 0x0050D640 and 0x00510FE0 in 0x0050A650, and 0x0043E060 in 0x00701750. At the head the objects hold them under the YA name, but nothing calls them there. In Fable.exe all four take their first two arguments in ecx and edx and clean the rest off the stack themselves (`ret 8`, `ret 8`, `ret 8`, `ret 4`); no caller adds to esp behind the call. So `__fastcall` is right.
- Every other called one was YI before or was not in the object.
- Each called function that the object holds is equal to its home: three in 0x0050A650, four in 0x005F519F, one in 0x00701750.
- They come from the shared STLport header, so the convention cannot be written at a declaration in the row.

## Copies that still differ

**Used: two in 0x00A91640.** 0x00A97AB0 and 0x00A97CE0 are the growth of two vectors of counted pointers. They have the same bytes as at the head.

- **Who calls them:** only the object's own copies of `push_back`, which nothing calls. No own function reaches them.
- **They do the same.** Fable.exe has 86 instructions and calls the copying (0x00A95750) and the filling (0x00A95790); the copy has 124 and both expanded. Order in both: new size, new block, old elements before the place, new ones, the rest, old elements destroyed, old block freed, three pointers set. Both are printed side by side in logs/two_growth_copies.txt. This is by reading, not by a run.
- **Tried, and the own function differs each time:** growth only declared; its helpers only declared; helper bodies kept out of line; helpers and growth kept out of line (all copies equal then, own function 5,764 bytes); the last form with /d2inlT 60 to 600, the one before with 107 to 118.
- The row has a line in LEFT.tsv.

**Unused: nothing in the object refers to them, and the link takes the home.**

- 0x004118C0 `CThing::HasTC`: in the nine rows of the weapon unit and in 0x005F519F. Five of them are new copies (0x005C4F42, 0x005C574E, 0x005C5F11, 0x005C66B2, 0x005C8176).
- 0x004D78ED, the destructor of a counted event pointer: new in 0x0091E750.
- As at the head: 0x00515BC0 in 0x004FF920; 0x0040EC50 and 0x0041C830 in 0x005F519F; 0x00660F06 in 0x00701750; 0x00643B3B and 0x00660DD8 in 0x00744FB0; 0x004292C0 in 0x00834530; 0x00485033 and 0x0048550C in 0x008F2280; 0x00A56530 in 0x00B814B0 and 0x00B81640.

**PK_DEBT.tsv** has the six new ones, under the ruling of 2026-12-18. comdat_cmp finds the five of 0x004118C0 identical to the copy in the landed row 0x00577AC0, and the one of 0x004D78ED identical to the copy in 0x00915760. A `// Pick-any:` note stands in each source. Tried for HasTC: the mere declaration (0x005C3E91 and 0x005C47D5 then call it, where Fable.exe has it expanded); FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 and FABLE_RETAIL_CTHING_HASTC_MATERIALISED (own functions change); two switches for the bit test below it (no cure).

## Tests

39 rows have a new test. Every one passes now and fails at the head (logs/tests_on_todays_objects.txt, with what each says there).

- **29 run the row's object.**
- **Ten run the text of the row's file:** 0x004C1060, 0x004C10E0, 0x004FF920, 0x005C3E91, 0x005C47D5, 0x005C66B2, 0x005C8176, 0x005C8459, 0x005C9A95, 0x005F519F. They use names of an unnamed namespace, whose spelling carries a hash of the build path, so no other file can name them at the landing. The test includes the row's file, as 895 landed tests do, and defines those names itself. The verifier compiles it at /Od, so these ten check what the code does, not the bytes of the object; the bytes are the strict check's part. The same ten checks also passed against the row's objects in my folder, where the hash is known.
- **What a failure at the head means:** in 13 rows a wrong value, a failed check or a crash. In 21 rows the code at the head calls a function that the test does not provide, because Fable.exe does not call it there; the log names it where the test can. In 5 rows the head's object does not link with the test. For 0x005C3E91 and 0x005C47D5 the failure proves nothing about their own functions, which were right at the head: their new tests go through 0x005C66B2 and 0x005C8176, which the head's files do not hold.
- **Four rows keep the head's test** (MODEL_TESTS.tsv): 0x005C4F42, 0x005C574E, 0x005C5F11 and 0x0087E5C0. Their own functions do not change, and these tests hold their own copy of the function. That is open work.

**Planted mistakes**

- **In the machine code of the cured copies** (29 rows with their object, and the ten in their earlier form against the object): 330 changes, 254 noticed (4 of them by a run without end), 76 not (logs/variants.txt).
- **In the text of the cured functions, for the ten tests:** 212 changes, 204 noticed, 8 do not compile, none unnoticed. My rules found nothing to change in the lookup of the component map (0x004365B0, 0x0040F020), so the text form has no planted mistake there.
- **The unnoticed ones are of these kinds:** the same result (a comparison moved by one where only the exact key occurs, a store that is written again); values that only the exception state uses; and code that no test reaches:
  - the four texture getters in 0x00BD3070, where only the name of a global changed;
  - the branch of 0x0074E860 for a container with its own reward definition;
  - 0x005C574E in 0x005C8459, 0x005C5F11 in 0x005C9A95 and 0x005EEFF2 in 0x005F519F. All three are equal to their homes.

## Checks

```
build: 43 rows proven, 0 renames, 43 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 43 row objects, 872 self hits compiled, 0 clashes, 33 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 0 new selves (0 homes define no copy, 0 anonymous-namespace), 0 candidate objects read (0 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_USED_3A: 43 owner objects: new rc=145 LNK2005/LNK1169 lines=3; HEAD rc=145 LNK2005/LNK1169 lines=11; gained 0
CALLTARGETS C_USED_3A: 1982 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 44 / 44 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_3A 43 rows, 0 not PASS
PKGATE C_USED_3A PASS
KIT_C_USED_3A_PRECHECK_PASS
```

- Stage hash 19c8c710a542cce41b14a3a39d46ef6c796cbb17 (81 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.
- Strict counts 44 for 43 rows, because it grades 0x0087E5C0 twice. No row outside the kit is in it.
- The warnings of the strict log name no new problem: each name in a RELOC_NAME line is bound to that address in our tables already. The two STANDIN_LEAF lines (0x00834530, 0x0082CEE0) compare the function's name with an older catalog label.
- The objects "at the head" were compiled on 36e161936d. Between that and 9e659fbb38 no source of this kit changed, and of the headers that the rows read only engine/CTCHeroStats.h did (0x0074EE90), by a declaration behind a switch that the row does not set.
- The full patch has more than 1 MB, so it is not in logs/; stage/ holds all files.

## Not checked

- The game was not built or started with these files.
- The four kept tests do not run the rows' objects.
- The ten text tests do not see a wrong instruction that the compiler makes only when it optimises.

## Landing

- Queue subject: `land: weapon menus, container rewards and opinions run the functions of Fable.exe`
- Body: `Functions beside the own function of 37 rows were stand-ins, called helpers that exist nowhere or used names without an address: the weapon menus built no entries, container rewards were empty, opinions left out most of their parts, and one random generator was another one. They are the functions of Fable.exe now, or the row calls them there. Six more rows change with them, and the nine weapon menu functions share one file. Three rows are compiled with /Gr. No own function changes a byte. 0x00AC8540, 0x00CAB370 and 0x00CAC070 stay open.`
