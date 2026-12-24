# C_MOVIEDTOR_1: 22 script rows no longer hide the destructor of the movie pointer

Account C kit (builder CB3). 22 landed rows, one line less in each; no shared header, no switch, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.

## 1. What changes, and why

Each row had the line `template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();`. It declares the pointer's destructor (0x006E7AB0) without a body, so that the compiler has to call it. The line goes.
In 0x00D52E90, 0x00E2FF00, 0x00E6BC50, 0x00E84B80 and 0x00EB7B00 the forward declaration `class CScriptGameResourceObjectMovieBase;` directly above it goes too; it was there for that line only, and the header after it declares the class.

**Why the line was there.** Retail's quest scripts destroy a movie object in three ways: the whole destructor written out in place, written out with a call to the pointer's destructor 0x006E7AB0, or a call to the movie destructor 0x006E7B80. The line forces the
second form where VC7.1 would choose the first. It is needed in the rows whose own function has that form.

**Why these 22 rows do not need it.** Their own functions only call the movie destructor 0x006E7B80 (read from Fable.exe through the call census: each calls 0x006E7B80, none calls 0x006E7AB0). VC7.1 makes the same choice without the line.

**What was wrong with it.** The object of each row also holds copies of the class's other functions, and with the line these came out in a form that Fable.exe does not have:

| Function | Home | With the line | Without |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 25 bytes, calls 0x006E7AB0 | equals Fable.exe (66 bytes, the pointer's release in place) |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 46 bytes, calls 0x006E7AB0 | equals Fable.exe |
| `??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` | 0x006E7AB0 | no copy | a copy that equals Fable.exe |

The first two are used in the object: the row's own function calls the first, and the second stands in slot 0 of the class table. (0x00EB7B00 has no class table and no copy of the second.)

**Effect, measured on the objects before and after** (every section except debug data):
EFFECT

## 2. Evidence

- **Copies**: gate step 5 (`pk_all`) compares every copy with its home; run before the gate: PKLINE. Trial on all rows before the build: own function the same in 22 of 22, all copies in the table equal in 22 of 22.
- **Gate steps run before the gate**, with the kit applied at PREBASE: STEPS
- **Class tables**: gate step 6: STEP6
- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- `name_risk/research/used_copies/USED_COPIES.tsv`, home 0x006E7B80: **22** of 111 used copies that Fable.exe does not have.

## 4. Not checked, and left out

- 0x00DE8370 has the same wrong copy but not this line; its flags (`/d2inlS13 /d2inlT29`) give it. It stays open.
- 88 more rows have the wrong copy and call both 0x006E7B80 and 0x006E7AB0 in their own function. There the own function changes without the line. They stay open.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 22 script rows make retail's own copies of the movie destructor (C_MOVIEDTOR_1)`
- Body: `The rows declared the destructor of the movie pointer without a body, so their copies of ~CScriptGameResourceObjectMovieBase and its deleting destructor called it, which retail's do not. Their own functions never needed the line. It goes; the copies equal Fable.exe at 0x006E7B80, 0x006E7BD0 and 0x006E7AB0, and no own function changes.`
