# C_PARSERCTOR_1: the string parser's inline constructor and its user, 2 rows

Account C link-first kit, from the shared addresses that had more than one name. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **One address keeps two names for one kit more: 0x0129AAF4, `CCharString::NullChar`.** Three names at HEAD, two with this kit; 0x005DCF70 takes the last one away in C_ANIMENTRY_1. This is the one line of TWONAME_OK.txt, for this kit only.
- **One home goes from strong to pick-any**, 0x00404720, with the proof in HOME_CHANGE.tsv and in the paragraph on it below.
- **Two rows of the plan are not here.** 0x005DCF70 (CAnimationSet::Remove) and 0x00471A09 (the assignment of CAnimationEntry) follow in C_ANIMENTRY_1. With 0x00471A09 as pick-any, nine landed objects would keep a copy of it that differs from the home; that kit cures them.

## 1. What changes

2 rows. 0 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe:

| Target | Name | Rows |
|---|---|---|
| 0x0099A2D0 | `CBaseClass::CBaseClass(void)` | 0x00404720 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x00404720 |

**Not a plain rename.** 0x00404720 stood on hand-written classes and gave the shared address of `CCharString::NullChar` (0x0129AAF4) a name of its own. The constructor was a strong function although it stands in a header, and 0x00AE8D50 brought a second strong one. The kit has 2 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D874 | `CStringParser` | 1 | 1 | 0, 1 | 1 | 0 | 0x00404720 0x00AE8D50 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00404720 | CBase CCharString CCharStringData CCommentList CStringParser SCommentNode | none |

**The constructor of CStringParser is an inline function.** FableWin.pdb has it at 0x01871F40 on line 134 of lib_string_parser.hpp; lines 132 and 133 are the default constructor (0x01AB0330) and the one with a const char* (0x01912510). So 0x00404720 goes from strong to pick-any, with a line in HOME_CHANGE.tsv, and 0x00AE8D50 (CParticleEmitterDatabase::Load) uses the header's constructor instead of its own strong one. The copies in 0x004959E0, 0x005248B0, 0x0083E1F0, 0x009BBCC0, 0x00AF4900 and 0x00AE8D50 equal the new home (comdat_cmp.py).

**Helpers that Fable.exe does not have.** An inline function is written out only where something uses it. 0x00404720 has two templates in an unnamed namespace for that, `construct` and `destroy`. `destroy` is there because the file also writes the deleting destructor of the class: with the destructor used once it gets the form of 0x004047D0, as in the landed file of that row.

**Tests.** Both tests are written anew and link the row's object: they call the function by an alternate linker name and stop at any call that is not expected. The old ones were models that did not link the row. Fifteen controls were run, each with one error in the function or in the shared header that holds its body, and the tests failed on every one of them. Two of them call operator delete where the function must not.

**Comments.** The head comments name the PDBs, the callees by their shared names, and the helpers.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00404720.
- Slot names against the homes: all 2 slots of the 1 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0099A2D0: 0x00891610; 0x0129AAF4: 0x005DCF70.
- 0x0129AAF4, `CCharString::NullChar`, keeps its second name in 0x005DCF70 until C_ANIMENTRY_1. The README of C_NULLCHAR_1 names this kit for it; that is no longer so.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 2.
- Behaviour tests (`logs/kit_tests.log`): 2 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 2 rows pass, 0 stop.
- Call targets (step 4c): C_PARSERCTOR_1: 72 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PARSERCTOR_1: 2 rows read, 8 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 2 row objects, 0 clashes; 3 new self names, 12 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PARSERCTOR_1 renamed homes 2 call sites 62 groups to look at 1
- Local classes (`local_models.py`): 2 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 74 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00404720, go from strong to pick-any: 1 with the reason in HOME_CHANGE.tsv (0x00404720).
- Full gate, all steps, on this stage: GATES_PASS on dc2102d357 (`logs/land_check.log`). The head has moved to 5eb9a6a18c since (C_LOCALDETAIL_1): none of the four files of this kit and none of the headers they include, directly or through others, changed between the two.

## Landing

- Queue subject: land: the inline constructor of CStringParser and its user CParticleEmitterDatabase::Load (2 rows)
- Body: The constructor of CStringParser is the inline one of its header now, in its own row 0x00404720 and in 0x00AE8D50, which had written it out a second time.
