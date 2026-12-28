# C_SCRIPTEDTHING_2: a friendly bandit stands on the shared script classes, and his five class tables are Fable.exe's

Account C kit (second builder machine). 1 changed row, one changed header, no new row. Built with `respell_batch.py prep / build` at ef60e301bd, gated at df91c8eecf.

**On top: what needs reading**

- **One row,** 0x00DF80B0, `Main` of the bandit follower `NScript::CQ_TraderConflictEvilScript::CTC_BanditFollower`. Name, address and own function (2004 bytes) stay as they are.
- **At HEAD the row had class models of its own.** The table of `CScriptGameResourceObjectScriptedThingBase` had 28 slots in its object, not 30, with stand-in functions in the wrong places, and the one of `CIsThingAlive` had 2, not 3. Now all classes come from the shared headers. The five tables that the object writes are right in every slot: 0x012C32F0 (3 slots), 0x012C2FF4 (3), 0x0126008C (2), 0x01260EF4 (2), 0x0127094C (30).
- **Used copies that differ from their home: 4 at HEAD, 0 now, 0 new.** All used copies of the object are equal to their home.
- **The owner's three tests.** Matches retail: own function, used copies and tables are equal to Fable.exe, and so is the list of calls, address by address. Behaves as retail: a new test runs the row's own object, and 34 of 36 deliberate errors make it fail (section 2 on the others). Clean portable C++: plain code of the shared classes, no assembler, no `volatile`; every pragma stands in `#ifdef _MSC_VER`.
- **Flags `/O2 /Oy /W3 /Og- /d2vol8` and `#pragma optimize("g", on)`,** as in the landed 0x00D0FE80. With `/Og-` the compiler gives each function a limited volume for expanding calls. The function is equal with plain `/O2 /Oy` as well, but then the object keeps a copy of `~CIsThingAlive` that nothing uses, with 25 bytes where its home 0x00E241B0 has 84 (HEAD has 14). With the flags no such copy is written: the object holds the function and ten copies, and all ten are equal to their home. Only volume 8 does it (4 to 12 measured): at 4 to 6 the function has 2008 bytes; at 7 it is equal, but the deleting destructors 0x006E7BD0 and 0x007E7520 have 30 bytes for 87; from 9 on it has 2298.
- **The movie object is ended by hand: scaffolding, not retail.** Fable.exe ends it at three exits in two ways. At 0x00DF8854 it calls the complete destructor 0x006E7B80. At 0x00DF8474 and 0x00DF881C the destructor is expanded, and the release of its pointer 0x006E7AB0 is called. A plain local variable does not give both: 1970 bytes, with plain flags and with volume 8; in a scope of its own with volume 8 1980 bytes. The object stands in raw storage, as in 0x00DEB000 of C_MOVIE_3, and three small helpers of the same names end it, with `#pragma inline_depth(0)` inside `EndMovie` and `ReleaseMovie`. Left out, the first pragma gives 2066 bytes, the second 2074.
- **Inlining marks.** The helpers are forced, see above. Of the header switches only `FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27` brings a keyword, forceinline on `~CIsThingAlive`. The row needs the bodies of that switch, not the keyword: with plain `inline` the function and the used copies stay equal. The switch is landed and has other users, so the header keeps it.
- **Header `engine/CQ_TraderConflictEvilScript.h`:** one new switch, `FABLE_RETAIL_TRADERCONFLICTEVIL_BANDITFOLLOWER_MEMBERS`, set by this row only. It gives the class its members and the functions `Main`, `Init`, `OnPredicateFail` and `GetParentScript`; layout from Ego_r.pdb, access from the letters of the names in FableWin.pdb. 4 landed rows read the header besides; the preprocessed text of none changes, source or test.

## 1. What changes, and why

**Problem.** The row modelled the script classes, the handles, the predicate and the game interface itself, with stand-in names for the functions it does not call. A link that took its tables would call wrong functions.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- The row is equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 1 OK.
- Checks before the gate, with the kit applied at ef60e301bd: pre-check PASS; step 4: 1 of 1 rows; step 4c: 81 references, 0 BAD; step 4d: 1 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Step 3d (names without a home) had nothing to compare: the kit changes no line of `self_symbols.tsv` and `reloc_bindings.tsv`, so no name goes away.
- Behaviour tests, `logs/kit_tests.log`: 1 rows, 0 not PASS. The new test links the row's own object. It plays 14 stories: the bandit is talked to, hit once or twice, hit by a special ability, hit by the healing one, sees another bandit attacked near and far, finds the quest over at once, and waits for the quest, for the scripted control and for the end of his speech. It compares every call, its order and its arguments. Each story then runs once more for every question whether the thread is ending, with yes as the answer there: the calls up to that point are the same, the game is unpaused, the movie is released once, and no handle, thing or text is left. 36 deliberate errors in copies of the object, 34 caught. The others change a bit that nothing reads: the function keeps in one word which of its temporary texts exist (bits 0 to 3), and the errors touch one of the other bits, or a bit whose text is gone already.

**The calls of Fable.exe** (functions with an address; the functions of the game interface and of the bandit are called through their tables, and the test checks each slot):

| Called | Home | Places in 0x00DF80B0 |
|---|---|---|
| `CScriptThing::CScriptThing` | 0x004ABE90 | 0x00DF80D0 |
| `CEntityScriptBase::SetPredicate` | 0x00F35B10 | 0x00DF80DC |
| `CScriptThing::~CScriptThing` | 0x004AA840 | 0x00DF80E9, 0x00DF83F7, 0x00DF86D0, 0x00DF886E |
| `CEntityScriptBase::IsActiveThreadTerminating` | 0x00F35B30 | 0x00DF80F8, 0x00DF81EA, 0x00DF8203 and 12 more |
| `CBaseObject::CBaseObject` | 0x0099A380 | 0x00DF8109, 0x00DF836E |
| `CCharString::~CCharString` | 0x0099EAE0 | 0x00DF813D, 0x00DF8167, 0x00DF8191 and 9 more |
| `CCharString::CCharString` | 0x0099EBF0 | 0x00DF814D, 0x00DF8177, 0x00DF8238 and 8 more |
| `CScriptGameResourceObjectScriptedThingBase::IsValid` | 0x00CD23B9 | 0x00DF8308 |
| `CScriptGameResourceObjectScriptedThingBase::Release` | 0x00CD2770 | 0x00DF8315 |
| `CScriptGameResourceObjectScriptedThingBase::GetScriptThing` | 0x007E7490 | 0x00DF83D1 |
| `CScriptGameResourceObjectScriptedThingBase::Speak` | 0x007E7390 | 0x00DF841D |
| `CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask` | 0x007E7450 | 0x00DF8426, 0x00DF844B |
| `CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer` | 0x006E7AB0 | 0x00DF8474, 0x00DF881C |
| `CBaseObject::~CBaseObject` | 0x0099A430 | 0x00DF8485, 0x00DF882D |
| `_global::IsDistanceBetweenThingsUnder` | 0x00CBE2FF | 0x00DF865B, 0x00DF8702 |
| `CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase` | 0x007E74D0 | 0x00DF87FE, 0x00DF8836, 0x00DF885D, 0x00DF8877 |
| `CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase` | 0x006E7B80 | 0x00DF8854 |

The 13 texts and constants are the same too.

**The copies that were wrong at HEAD, checked against Fable.exe:**

| Copy at HEAD | Fable.exe has there | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|
| `~CScriptGameResourceObjectMovieBase`, 25 bytes | the row calls 0x006E7B80 at 0x00DF8854, 66 bytes | one | one, 0x006E7B80 |
| deleting destructor of `CScriptGameResourceObjectMovieBase`, 46 bytes | slot 0 of 0x01260EF4 holds 0x006E7BD0, 87 bytes; the row does not call it | one | one, 0x006E7BD0 |
| deleting destructor of `CScriptGameResourceObjectScriptedThingBase`, 30 bytes | slot 0 of 0x0127094C holds 0x007E7520, 87 bytes; the row does not call it | one | one, 0x007E7520 |
| deleting destructor of `CIsThingAlive`, 39 bytes | slot 2 of 0x012C32F0 holds 0x00CDF160, 45 bytes; the row does not call it | one | one, 0x00CDF160 |

## 3. Not checked, and open work

- The names `movie_storage`, `EndMovie`, `ReleaseMovie` and `EndMovieExpanded` are ours.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: a friendly bandit stands on the shared script classes, and his five class tables are Fable.exe's (C_SCRIPTEDTHING_2)`
- Body: `Main of the bandit follower in the trader-conflict quest had local class models with stand-in functions: the table of the scripted thing had 28 slots, not 30. It uses the shared headers now. Tables, used copies and the function are equal to Fable.exe. 1 row changes, one header gets a switch. No function changes a byte.`
