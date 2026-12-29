# May cleaned-up functions leave behind new unused library copies that differ from retail?

Consultant's report, 2026-12-29. Advice only; nothing outside this folder was changed. Tree read at 61d25ee08e. No kit was built, no gate or lander was run.

## 1. Recommendation

**Do not give this permission in general, and not for these two cases: neither needs it.**

- **0x004618C9: a fix works.** Written as retail wrote it (reached from the inline virtual `CArmourDef::Transfer`, in one unit with the constructor that names the class table), the compiler does not emit the copy. Own function: 65 bytes, equal to Fable.exe with all four call targets.
- **0x00B21A00: the copies are retail's.** Fable.exe holds both 19-byte bodies, at 0x0075F6A0 and 0x00B15BB0. They "differ" only because the tables give the two `CArray` names the addresses of the `std::vector` functions. Correct the tables.
- **Later cases:** a new unused copy may land only as OPEN work, under the conditions in section 6. "No fix works" may be said only after the two searches that solved these cases.

The question is badly put in one point: it assumes that "differs from the home" means "differs from retail" (false in case 2) and that no fix works (false in case 1).

## 2. Case 1: 0x004618C9 `GFSerialiseMapBinaryOut<float,EDamageAttribute>`

Measured:

| Fact | Result |
|---|---|
| Kit text, own function | 65 bytes, equal, targets right |
| Kit text, copy of `_Rb_tree_iterator<..EDamageAttribute..>::operator++` | 17 bytes, pick-any, nothing in the object refers to it |
| HEAD's object | only the row's function, so the copy is new |
| Home 0x006DA040 | 62 bytes, one caller: `CThingGameObject::OnHit` +0xE95 (0x0083A7D5) |
| Order in link_order.txt | row line 2843, home line 16473: the row comes FIRST; no line for this pair in link_order_first.tsv |
| HEAD's text | invented `SNode`, `STree`, `SHead`, a local `CDataOutputStream`, own name `?WriteState_004618c9@@...`, callee `TreeNext_004292c0` |

Read, not run again: the kit's emulator test (291 runs, 0 differences, 104 of 104 planted mistakes found).

**Why the compiler writes the copy** (measured, `rule/`, `c1/v/`): an ordinary function, an explicit instantiation or an address taken makes VC7.1 emit every inline helper on the way, even when all are expanded. A function reached only through an inline *virtual* member whose class table is named gets them expanded and not emitted. /O1, /O2 and /Ob1 behave alike.

**Retail's form** (measured, FableWin.pdb line tables): `CArmourDef::Transfer` stands in the header `tc_hit_locations_def.hpp`, lines 129-140; `GFSerialiseMapBinaryOut` in `lib_serialise_binary.hpp`; all in `definition_manager.obj` with the constructor.

**The cure** (`c1/u/unit3.cpp`, 46 lines of plain C++): the text of the landed row 0x00458573 (`CArmourDef::CArmourDef()`), plus the landed switches for the stream and persist headers, plus the inline body of `CArmourDef::Transfer`, and the constructor. No `__asm`, no `volatile`, no invented class. Compared with Fable.exe (`same.py`, relocated fields left out, targets read):

| Function | Bytes | Fable.exe |
|---|---|---|
| CArmourDef constructor | 42 | 0x00458573 equal |
| CArmourDef::Transfer | 101 | 0x004615FB equal |
| TransferMap<float,EObjectAugmentationType> | 53 | 0x00461660 equal |
| GFSerialiseMapBinaryOut<float,EObjectAugmentationType> | 65 | 0x00461695 equal (see note) |
| TransferMap<float,EDamageAttribute> | 53 | 0x00461894 equal |
| **GFSerialiseMapBinaryOut<float,EDamageAttribute>** | **65** | **0x004618C9 equal** |
| _Rb_global<bool>::_M_increment | 44 | 0x004292C0 equal |

Note: the landed row of 0x00461695 says 61 bytes in its comment; 65 bytes match.

`objcmp.py`: the object has all 33 symbols of HEAD's object of 0x00458573, unchanged, plus 7 (the six functions above without the constructor, and the empty string). `operator++` is not among them. `all.py`: every function in it that has a home by name equals that home. So the cure brings no differing copy.

How to land it: 0x00458573 becomes the owner of an Option S unit, 0x004618C9 a thin row (GOTCHAS.md line 528). Rows 0x004615FB, 0x00461660, 0x00461695 and 0x00461894 can join it, so that `Transfer` is not written twice.
Limit: with the binary *reader* bodies visible too (`unit4.cpp`), the two readers come out at 180 bytes instead of 176, so they stay declared only.

Inferred: retail's own object did not hold the copy. Had it done so, its 17-byte body would have come before 0x006DA040 and won. Also, 0x0045C000-0x00477FFF has not one unreferenced landed function, while neighbouring units are full of them.

## 3. Case 2: 0x00B21A00 `CSplinePosParamData` constructor, unit 0x00B22670

Measured:

- In the kit 0x00B21A00 is a thin row (it only includes 0x00B22670's text), so it adds no object to a link. The object of 0x00B22670 has both copies at HEAD already. The copies are "new" only in a reading per row.
- Both are unreferenced, pick-any, 19 bytes.

| Copy in the kit | Table says | Same bytes and same call target in Fable.exe |
|---|---|---|
| `??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z` | 0x006F0810 (137 bytes) | **0x0075F6A0**, calls 0x006F0810 |
| `??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z` | 0x0075B8D0 | **0x00B15BB0**, calls 0x0075B8D0 |

- Both retail bodies are unreferenced and stand in no row. Of 174 bodies of this shape in Fable.exe these are the only ones with these targets.
- 0x006F0810 and 0x0075B8D0 are landed as `std::vector<C3DVector>`'s copy constructor and `operator=`. FableWin.pdb lists the `CArray` functions as functions of their own (0x01D14EC0, 0x02EBD0E0).
- The wrong addresses come from one line each in reloc_bindings.tsv: line 5826 (row 0x00BD8B30) and line 30266 (row 0x00B21DD0). Both rows declare a local made-up `CArray` and call it where retail calls the vector function.
- HEAD's text of 0x00B21A00: local `CCardinalSpline` and `CParticleSystem`, a global `CSplinePosParamData` (retail: nested in `CPSCSplineBase`), a pointer where the PDB has `const CCardinalSpline&`.

Inferred: the names of the two retail bodies. Shape, target and PDB fit; 0x00B15BB0 stands directly before `GFInterpolateArray<C3DVector>` (0x00B15BD0). A wrapper of the same shape in another class derived from that vector is not excluded.

How to land it: give the two rows the real `engine/CArray.h`, remove the two bindings, land 0x0075F6A0 and 0x00B15BB0 under the `CArray` names. This also answers the other rows that chk.out stops for `??4?$CArray@VC3DVector@@..` (00b20b60, 00b21dd0, 00bcd8f0).

## 4. What such a copy means for a real link

Measured with link.exe 7.10 (`link/`, row.obj + home.obj, both orders):

| Order | operator++ used elsewhere | /OPT:REF | /OPT:NOREF (retail's) |
|---|---|---|---|
| home first | yes / no | home / nothing | home / home |
| row first | yes / no | **the row's 17-byte copy** / nothing | **the row's copy** / **the row's copy** |

- The linker says nothing about it. /OPT:REF does not help when somebody uses the name.
- In today's address order the row is first, so a plain link of the raw objects would give `OnHit` the 17-byte copy. It behaves the same (kit's test) but is not retail's byte form.

Read in the files, not run:

- The build path of the exe, `link_first/gen/gen_cut.py`, makes build copies in which a name with a home keeps only the home's definition. There the wrong copy cannot be picked.
- Under tools/ and rebuild/, link_order.txt is named by order_link.py, harmless_copy.py, land_check.sh, their tests and some research scripts. I found none among them that runs link.exe with it.

## 5. What retail and the tree show about unused copies in general

- Retail was linked without /OPT:REF and holds masses of unused copies: 4,628 of 35,638 landed rows with names have no reference in Fable.exe (measured). An unused copy as such is therefore normal. A *differing* one is a sign that the text or the table is still wrong.
- The tree has 1,287 pairs marked "differs" for names nobody uses (link_order_first.tsv), and the log names several landed kits with new ones. The home row of 0x006DA040 itself carries an unused 54-byte `_M_increment` (retail: 44).
- The owner's answers of 23 December ("Allow unused copies") were given for copies that stood at HEAD. EXTRA_RULES extends them to gained copies; that extension is the coordinators' reading. So asking was right.

## 6. Options

| Option | For | Against |
|---|---|---|
| A: allow with conditions | invented classes and names go now | the object is provably not retail's; hides wrong tables; the pile grows |
| B: refuse, keep HEAD's text | no new copy | keeps invented classes and wrong names |
| **C: cure both, A only as open work** | right bytes, right names, no exception | a few neighbouring rows must change |

Conditions for a later case, each checkable by script except 3:

1. The row's own function and class tables equal Fable.exe, call targets included.
2. The copy is pick-any and no relocation in its object refers to it.
3. The home's name for the copy is proven, not only bound by a caller.
4. `inretail.py` finds no body with the copy's bytes AND the copy's call targets (landed addresses of the names it calls). A hit means the table is wrong: correct it, no permission.
5. The unit form was compiled: the row reached from its real retail caller, up to the inline virtual and the class table where there is one. The kit holds the source and the list of symbols.
6. Same behaviour shown as the rules ask (all blocks run, all planted mistakes found), with the hash of the copy.
7. The home stands before the row in link_order.txt with no ring, and cut.tsv of gen_cut.py shows the row's copy removed.
8. The pair has a line in a list of open work (row, home, hash, cures tried). The gate refuses a kit whose copy has no line, and a line whose copy is gone.
9. A thin row is compared with HEAD's object of its unit, not with HEAD's object of the row.

## 7. Strongest argument against

The cure of case 1 makes a five-line row depend on another class's constructor, and its neighbours must move with it. The copy is unused, behaves the same and cannot reach the exe on the build path. A permission would land the clean text today. If the owner values speed over a right object, option A under these conditions does no harm to the bytes of the exe.

## 8. Confidence, and what would change my mind

- Case 2 needs no permission: high for "new only per row" and "Fable.exe holds these bodies" (measured); fairly high for the names.
- Case 1 cure: high that it compiles to the right bytes without the copy (measured). Not tested: the lander, the gates, the catalog flags, the thin-row reading.
- I would change my mind on case 1 if the unit fails the gate for a reason that no declaration cures, and on case 2 if 0x0075F6A0 or 0x00B15BB0 is shown to be another class's function.

## 9. Not verified

The kit's emulator test (read only); a full link or gen_cut.py run; whether the build uses link_order.txt anywhere outside the scripts I searched; the log's older landed cases (read, not compiled again); whether changing row 0x00BD8B30 to the real CArray keeps its bytes.

## 10. Files

`c1/row.cpp`, `c1/head.cpp`, `c1/home.cpp` (texts compared), `c1/u/unit3.cpp` (the cure), `c1/v/round.cpp` (first trial with a mock class), `rule/` (compiler rule), `c2/` (case 2 objects), `link/` (link test, `which.py`), `same.py`, `all.py`, `objcmp.py`, `syms.py`, `xref.py`, `unref.py`, `region.py`.
