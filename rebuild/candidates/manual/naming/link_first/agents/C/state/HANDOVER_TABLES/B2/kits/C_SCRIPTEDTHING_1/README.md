# C_SCRIPTEDTHING_1: three cut-scene players stand on the shared script handles, and their class tables are Fable.exe's

Account C kit (second builder machine). 3 changed rows, no changed header, no new row. Built with `respell_batch.py prep / build` at 0cfa73d47b, gated at fb8d3d73ac.

**On top: what needs reading**

- **Three rows,** `PlayCutscene` of `CQ_HeroSoulsBriarScript` 0x00D823A0, of `CQS_ScytheInfoScript` 0x00E2A900 and of `CV_TravellingHeroesScript` 0x00EE2DB0. Names, addresses and own functions (669, 499 and 902 bytes) stay as they are.
- **At HEAD each row had class models of its own.** The table of `CScriptGameResourceObjectScriptedThingBase` had 2 slots in their objects, not 30, and the one of `CScriptGameResourceObjectMovieBase` led to a deleting destructor with 46 bytes, not 87. Now both classes and the script classes come from the shared headers. The three tables that the rows write, 0x0126008C (2 slots), 0x01260EF4 (2) and 0x0127094C (30), are right in every slot.
- **Used copies that differ from their home: 3 at HEAD (one in each row), 0 now, 0 new.** All four used copies of each object are equal to their home.
- **The owner's three tests.** Matches retail: own functions, used copies and tables are equal to Fable.exe, and the list of calls is the same, address by address. Behaves as retail: each row has a new test that runs its own object, and 63 of 66 deliberate errors make them fail (section 2 on the others). Clean portable C++: plain code of the shared classes, no assembler, no `volatile`; the only pragma stands in `#ifdef _MSC_VER`.
- **Flags `/O2 /Oy /W3 /Og- /d2vol9` and `#pragma optimize("g", on)`,** as in the landed 0x00D0FE80 and 0x00E19560. With `/Og-` the compiler gives each function a limited volume for expanding calls. That is what gives both pictures of Fable.exe in one object: the release of the movie pointer, 0x006E7AB0, is called in the row and expanded in the movie's deleting destructor 0x006E7BD0. Only volume 9 gives the functions:

| Row | plain `/O2 /Oy` | `/d2vol8` | `/d2vol9` | `/d2vol10` | measured |
|---|---|---|---|---|---|
| 0x00D823A0 | 705 | 619 | **669, equal** | 655 | 5 to 14 |
| 0x00E2A900 | 537 | 445 | **499, equal** | 482 | 3 to 14 |
| 0x00EE2DB0 | 938 | 852 | **902, equal** | 888 | 6 to 14 |

- **Inlining marks, each taken away alone.** Three marks are needed, no setting tried gives the function without one of them: `FABLE_RETAIL_PRISON_EVENT_PASS33` (forceinline on the constructor steps of STLport's tree; in 0x00D823A0 and 0x00EE2DB0), `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN` (on the assignment of the scripted handle, all three rows) and `FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL` (on the release and the destructor of the scripted handle's pointer, all three rows). The first two were measured by leaving the switch out, the third with plain `inline` in place of the keyword: with volume 9 the rows then have 624, 469 and 817 bytes. The settings: volumes 4 to 16; `/d2inlS` 12 to 92 without a volume and with 8, 9 and 10; `/d2inlT` 50 to 110 without a volume, 80 to 200 with 8, 9 and 10; in steps. `FABLE_RETAIL_SCOPED_MOVIE_PASS33` brings a mark too, on the release of the movie pointer. The rows need its body, without the switch they have 705, 537 and 938 bytes; they do not need its keyword, with plain `inline` functions and used copies stay equal. The switch is landed and has other users, so the header keeps it. No other switch that the rows set brings a keyword in a header that they read (searched in all 54 headers of 0x00D823A0 and those of the other two).
- **No header changes.** The rows set the landed switch `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE` of `engine/CScriptGameResourceObjectMovieBase.h`, which came with C_MOVIE_1. It gives the struct `SpeechMovie`, which holds one movie handle. The scope is inferred from the order of the cleanup, and its name is descriptive.
- **0x00E2A900 calls two homes of `clear`:** `map<CCharString, CCharString>::clear` 0x009AACE0 for the arguments, and the tree's `clear` 0x00CD3699 for the cast. The first is named by `extern template`, as at HEAD.

## 1. What changes, and why

**Problem.** The rows modelled the script classes, the two handles and the game interface themselves. A link that took their tables would have a scripted thing with 2 of its 30 functions.

**Change.** Section "On top". No function changes a byte. Two unused copies leave each object with the local classes: `~CScriptGameResourceObjectMovieBase` and a `clear` of the cast map.

## 2. Evidence

- All 3 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 3 OK.
- Checks before the gate, with the kit applied at 0cfa73d47b: pre-check PASS; step 4: 3 of 3 rows; step 4c: 96 references, 0 BAD; step 4d: 3 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Step 3d of the gate (names without a home) did not run in the builder's pre-check: the kit changes no line of `self_symbols.tsv` and `reloc_bindings.tsv`, so no name goes away and there is nothing to compare. The gate runs it.
- Behaviour tests, `logs/kit_tests.log`: 3 rows, 0 not PASS. The new tests link the row's own object and run it in 16 cases: with and without a hero, a movie, member handles, and entries of the cast that hold a handle already. They compare every call, its order and its arguments, and the count and the release of every handle. 66 deliberate errors in copies of the objects, 63 caught; the other 3 have no state a test could see: they concern the header block of the local cast map, its size and what is written into it right before it is freed.

**The calls of Fable.exe.** The same in each row, but for the places:

| Called | Home | 0x00D823A0 | 0x00E2A900 | 0x00EE2DB0 |
|---|---|---|---|---|
| `CBaseObject::CBaseObject` | 0x0099A380 | 0x00D823AD, 0x00D82500 | 0x00E2A90D, 0x00E2A9E0 | 0x00EE2DBD, 0x00EE2FF8 |
| `GetHero`, slot 70 | the game interface | 0x00D823D4 | 0x00E2A934 | 0x00EE2DE4 |
| `StartScriptingEntity`, slot 8 | the game interface | 0x00D823DE | 0x00E2A93E | 0x00EE2DEE |
| `malloc` | 0x00BFEA0E | 0x00D823E7 | no call | 0x00EE2DF7 |
| `CCharString::CCharString(const char*, long)` | 0x0099EBF0 | 0x00D82419, 0x00D82493, 0x00D82520 | 0x00E2A94C, 0x00E2AA00 | 0x00EE2E29, 0x00EE2EA3, 0x00EE2F17, 0x00EE2F8B, 0x00EE3018 |
| the cast map's `operator[]` | 0x00CD3D2E | 0x00D82427, 0x00D824A4 | 0x00E2A95B | 0x00EE2E37, 0x00EE2EB4, 0x00EE2F28, 0x00EE2F9C |
| `CBaseObject::operator=` | 0x0099A3B0 | 0x00D82435, 0x00D824AE | 0x00E2A969 | 0x00EE2E45, 0x00EE2EBE, 0x00EE2F32, 0x00EE2FA6 |
| the release function of a handle | +4 of the count block | 0x00D8245F, 0x00D824D4, 0x00D82605 | 0x00E2A997, 0x00E2AAB7 | 0x00EE2E6F, 0x00EE2EE4, 0x00EE2F58, 0x00EE2FCC, 0x00EE30FE |
| `operator delete` | 0x00BFE9BC | 0x00D82466, 0x00D824DB, 0x00D8260D | 0x00E2A99E, 0x00E2AABF | 0x00EE2E76, 0x00EE2EEB, 0x00EE2F5F, 0x00EE2FD3, 0x00EE3106 |
| `CCharString::~CCharString` | 0x0099EAE0 | 0x00D82483, 0x00D824F7, 0x00D8253E, 0x00D8262E | 0x00E2A9BE, 0x00E2AA1E, 0x00E2AAE4 | 0x00EE2E93, 0x00EE2F07, 0x00EE2F7B, 0x00EE2FEF, 0x00EE3036, 0x00EE3127 |
| `StartMovieSequence`, slot 370 | the game interface | 0x00D82534 | 0x00E2AA14 | 0x00EE302C |
| `PauseAllNonScriptedEntities`, slot 379 | the game interface | 0x00D8254C, 0x00D8258E | 0x00E2AA2C, 0x00E2AA4D | 0x00EE3044, 0x00EE3087 |
| `FixMovieSequenceCamera`, slot 371 | the game interface | 0x00D82559, 0x00D8257C | 0x00E2A9CA, 0x00E2AA8E | 0x00EE3051, 0x00EE3075 |
| `RunCutsceneMacro` | 0x00CBFB7D | 0x00D8256F | 0x00E2AA42, 0x00E2AA7F | 0x00EE306A |
| the argument map's `clear` | 0x009AACE0 | 0x00D82584 | 0x00E2AA96 | 0x00EE307D |
| `~CCountedPointer<CScriptGameResourceObjectMovieBase>` | 0x006E7AB0 | 0x00D82598 | 0x00E2AA57 | 0x00EE3091 |
| `CBaseObject::~CBaseObject` | 0x0099A430 | 0x00D825AA, 0x00D82625 | 0x00E2AA68, 0x00E2AADB | 0x00EE30A3, 0x00EE311E |
| the cast map's `_M_erase` | 0x00CD344A | 0x00D825C1 | no call | 0x00EE30BA |
| `free` | 0x00BFEA14 | 0x00D825E8 | no call | 0x00EE30E1 |
| the cast map's `clear` | 0x00CD3699 | no call | 0x00E2AA9D | no call |

The constants are the same too: "HERO" 0x01255174, "ROSE" 0x012CC604, "RIVAL" 0x012F4594, "GIRL" 0x012F458C, "BOY" 0x012F4588 and the empty text 0x0122D70E.

**The copy that was wrong at HEAD, checked against Fable.exe:**

| Copy at HEAD | In the rows | Fable.exe has there | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|---|
| deleting destructor of `CScriptGameResourceObjectMovieBase`, 46 bytes | all 3 | slot 0 of 0x01260EF4 holds 0x006E7BD0, 87 bytes; the rows do not call it | one | one, 0x006E7BD0 |

## 3. Not checked, and open work

- `SpeechMovie` and the local name `speech` are descriptive; no PDB has a scope there.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: three cut-scene players stand on the shared script handles, and their class tables are Fable.exe's (C_SCRIPTEDTHING_1)`
- Body: `PlayCutscene of CQ_HeroSoulsBriarScript, CQS_ScytheInfoScript and CV_TravellingHeroesScript had local class models: the table of the scripted thing had 2 slots, not 30. They use the shared headers now. Tables, used copies and functions are equal to Fable.exe. 3 rows change, no header. No function changes a byte.`
