# C_SHAPES_1: the shape manager, the emitter thing and their callers use the real classes; the clear() pair of 0x00756D00

Account C kit (builder CB2): 23 rows, 2 shared headers, NAMES names. **Built from B's hand-over** (B_SHAPES_1, 19 rows, which B built but never checked to the end), together with a three-row edit from account A's editor ED1 (0x00756D00, 0x007560C0, 0x007563E0). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

**What differs from B's patch.** Every row was compiled and compared again on the newest text. B's edits needed no correction. New are A's three rows, the unit of 0x007634E0 with its three thin rows and two destructors, the notes in section 3 and all the checks in section 5.

## 1. Classes and names

**Problem.** Each of these functions is right in its own row, but a caller or the row itself wrote the class out by hand. So one function had two names. The rows take the classes from the shared headers now.

| Group | Functions that get one name |
|---|---|
| CTCShapeManager | 0x007624E0 GetInstantiationFromEnum; 0x00762580 AddNewShape; 0x007640F0 std::__find over the list of all managers; 0x00765210 _M_insert_overflow of the same vector; the vector 0x013BAD80 itself |
| Containers of NShape | 0x00764BC0 std::__copy over counted pointers of CSubdivisionTriangle; 0x00764D10 erase of vector<CCountedPointer<CShape>> |
| CTCDParticleEmitter | 0x006E11F0 Create; 0x006E2640 the constructor of CParticleCreationParameters; 0x006E2710 its counted pointer's Reset |
| CHitParameters | 0x00789238 the constructor with nine arguments; 0x00453554 the constructor of its damage map |
| CPersistTraits | 0x00755F40 TransferIn of pair<long, long>, called by 0x00756D00 |
| CDefClassBase | 0x008E3240 GetSubDef<CThunderBattleDef>, called by 0x0096C2E0 |
| Scripted map brush | 0x0082F930 insert_unique with a hint and 0x0082F0D0 _M_lower_bound, of map<unsigned __int64, CThingPosAndOrientation> |

The names that the tracker counts as closed are in EXPECTED_MOVES.tsv. Five lines of it are mine and not the tool's prediction. Three open addresses close as well, because all their callers now agree: 0x00765210 (?_M_insert_overflow of vector<CTCShapeManager*>), 0x0125FEDC (`__real@3f666666`) and 0x01380104 (`g_IdentityRHSet`, as an unverified name). Two predicted moves do not happen: 0x007560C0 and 0x007563E0 keep the status "descriptive", as section 2 says (`logs/EXPECTED_DROP.tsv`). FINDINGS.tsv shows the differences to the prediction.

**The rows' own names.**

- 0x006E11F0 is the static member CTCDParticleEmitter::Create. Before, it was a free function over classes of its own.
- 0x007640F0 takes the element type CTCShapeManager* from its only caller, the landed destructor 0x00762110, which searches CTCShapeManager::RegisteredInstantiations. That vector's name is from Ego_d.
- 0x01380104 is g_IdentityRHSet, as in the landed row 0x006E13E0.

**Shared headers.** Two add-only switches in one, one in the other, off by default:

| Header | Switch | Users |
|---|---|---|
| engine/CTCShapeManager.h | FABLE_RETAIL_CTCSHAPEMANAGER_CTOR: the constructor, the destructor and two overrides of the class table | 0x00762090, 0x00762110 |
| the same | FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS: the static vector | 0x00762090, 0x00762110 |
| engine/NShape_STLHelpers.h | FABLE_RETAIL_NSHAPE_COPY_PICKANY: the same body of __copy as a pick-any copy | 0x007634E0 |

33 landed rows include one of the two headers, in the row or in its test. Their preprocessed text is the same with the headers of HEAD and with those of the kit (`equiv_check.py`, 0 differences).

**Compiler flag.** 0x0082FB90, operator[] of the brush's map, is compiled with /O2 /Oy /W3 /Gr now (CATALOG_EDITS.tsv; before without /Gr). Retail passes the iterator pair of 0x0082F930 in ecx and edx, and the shared STLport helpers of this row are __fastcall without a keyword. The function itself is equal with both. For the build the catalog line was one local commit, which was dropped afterwards.

**Thin rows.** 0x00761200, 0x00761F40 and 0x00762E10 include the file of 0x007624E0. 0x00760020, 0x00760190 and 0x00763060 include the file of 0x007634E0. All eight are in tc_geometric_shapes.obj in Ego_r and FableWin.

**One definition for each function.** At HEAD three functions were defined, strong, in more than one row:

| Function | Defined at HEAD in |
|---|---|
| 0x00760020 IsLineIntersectingWithOthersInList | 0x00760020, 0x00763060, 0x007634E0 |
| 0x00760190 IsTriangleWithPointsInside | 0x00760190, 0x00763060, 0x007634E0 |
| 0x00763060 FractureShape | 0x00763060, 0x007634E0 |

0x007634E0 UpdateSubdivisions is the unit now and has the only definition of each. FractureShape and UpdateSubdivisions need the bodies in their file, or they do not match. The two rows 0x00760020 and 0x00760190 are in the kit for this reason only. Where the texts of a function differed a little, the text of its own row was taken. All four functions are byte-equal to Fable.exe in the unit's object, with the flags the rows had.

**Two deleting destructors cured.** 0x007634E0's object held the deleting destructors of CClosedShapeBase and CSubdivisionTriangle in a form that calls the destructor (30 bytes). Retail's 0x00765080 and 0x00765370 have it expanded (63 bytes). The unit defines the two destructors now, empty, as both PDBs have them as written ones (compgen=0). `FABLE_FORCEINLINE` on both is needed: with a plain inline on either, 0x00765370 calls a base destructor (36 or 30 bytes). With plain `inline` on both I tried the flags /d2inlT96, 128, 200, 400 and /d2inlS5, 10, 15, 20, 30, 40, 80: 0x00765370 stays at 36 or 30 bytes, and all four T values and the S values from 30 up change other functions of the unit too. Both copies are identical to their homes now. The object also holds ~CClosedShapeBase out of line, 43 bytes.

**A home that turns pick-any (HOME_CHANGE.tsv).** 0x00789238, the nine-argument constructor of CHitParameters, is a function of the shared header. Fable.exe calls it at 25 places and has it expanded nowhere. The evidence is the object files: all three PDBs have it in tc_trap.obj, which has nothing to do with the class, and its three other constructors in tc_will_lightning.obj, combat_action_stealth.obj and tc_entity_events.obj. Each of these is the first object that uses its constructor, as for an inline function. The address is on the list of `home_change.py`. A small function in an unnamed namespace makes the row's object emit it; a comment says that it is not retail's.

**Pragmas that are new in a row.** Each stands so that the row's copy of a landed home equals that home; none changes the row's own function.

- 0x0078D250 and 0x00854DD0: `optimize("s", on)` and `optimize("y", off)` around the include of engine/CHitParameters.h, and `optimize("", on)` after it. Fable.exe has the nine-argument constructor 0x00789238 size-optimised with a frame pointer. The home's row had the same two states at HEAD.
- 0x0082FB90: `optimize("s", on)` around the body of _M_decrement, whose home 0x004294E2 is size-optimised.
- 0x007624E0: `intrinsic(sqrt)`. The unit holds the constructor of CTrack, 0x00761F40, which takes a square root with the instruction `fsqrt` and calls no function for it.

**Specializations in 0x0082FB90.** The row holds the bodies of _Rb_global<bool>::_M_decrement and of the tree's insert_unique, with the types filled in, as stlport/fable_map.h has them. Both copies are pick-any and IDENTICAL to their homes 0x004294E2 and 0x0082F860. Other forms failed: `extern template` of the two gives 192 bytes and another order of the stores, and FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY is off under a switch that the row needs.

## 2. The two clear() functions of map<CCharString, pair<long, long>>

0x007560C0 and 0x007563E0 have the same 51 bytes: the map's clear() and the tree's clear(). Our rows had the two names the wrong way round.

- 0x00756D00, CPersistContext::TransferMap, calls 0x007563E0 at 0x00756D42. TransferMap works on the map, and in STLport 4.6 the map's clear() only forwards to the tree's.
- VC7.1 writes a called function into the object before its caller. So the lower address, 0x007560C0, is the tree's clear, and the higher one is the map's.
- Nothing calls 0x007560C0: the map's clear() has it expanded.

No PDB set names either address, so both keep their descriptive lines (DESCRIPTIVE.tsv), now with the right name. The three rows land together, because 0x00756D00 calls the function by its name.

0x00756D00 also names 0x004046B0 as ~_List_base<CStringParserCommentBoundaries>, the name of its landed row. The list's own destructor is inline.

## 3. Copies

**Two copies that this kit adds (PK_DEBT.tsv).** The object of 0x0096C2E0 gains the destructor and Release of CDefPointer<CDefClassBase>. They have 27 bytes; the homes 0x0048550C and 0x00485033 are from an object that was built for size. Nothing in the object uses them, they are pick-any, and the landed row 0x007677E0 emits the same two copies, byte for byte.

**Copies that differ from retail and stay.** HEADNEQ

**Outside copies.** OUTSIDE

**COMDAT selection.** 0x00755F40, 0x007560C0, 0x007563E0, 0x007640F0 and 0x00764BC0 are template functions or members of class templates, so they are pick-any. 0x00789238 turns pick-any as said above. 0x006E11F0 stays an ordinary function. SELECTION

## 4. Class tables

VTAB

## 5. Checks

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 23, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py` on HAND.tsv and SELF_SYMBOLS.tsv): one hit, 0x00764D10. The PDBs have `erase` of the same vector with the signature of the STL that the debug builds used; retail uses STLport, whose `erase` takes and returns plain pointers. The name stays.
- Build: BUILT. Behaviour tests: 23 PASS (`logs/kit_tests.log`). The test of 0x0078D250 gets one more stub, because the row's object only declares the damage map's constructor 0x00453554 now. The tests of 0x00760020 and 0x00760190 get stubs for the functions that the unit's object refers to and these two rows never call; a call would end the test with an error. What the tests check is the same.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.
- Models that stay in a row are all at HEAD already (`local_models.py`: 0 new).
- Open: Fable.exe has three equal destructors of 43 bytes, 0x00761BD0, 0x00764F70 and 0x00765050. All three rows are named ~CShape. The unit emits such a body for CShape and for CClosedShapeBase. The order of the addresses gives the classes. 0x00764F70 stands before the deleting destructor of CShape, 0x00765050 between GetType and the deleting destructor of CClosedShapeBase, and 0x00761BD0 before the constructor of CTrack, where Ego_r has ~CSubdivisionTriangle. A later kit renames 0x00765050 and 0x00761BD0 and makes them thin rows of 0x007634E0.

## Landing

- Queue subject: land: the shape manager, the emitter thing and their callers use the real classes; two clear() functions change names
- Body: 23 rows, built from B's hand-over. CTCShapeManager's functions form one unit on the shared classes, FractureShape and its two helpers stand in the file of their caller UpdateSubdivisions and no longer have two or three definitions, CTCDParticleEmitter::Create and the nine-argument constructor of CHitParameters use the shared classes, and each function has one name. 0x007560C0 is the tree's clear() and 0x007563E0 the map's; the two names were the wrong way round.
