# C_ONEFILE_2: CWideString in one file, 28 rows

Account C link-first kit, from A's list of double definitions. 28 rows, three declaration switches in one shared header, one inline control, one compiler flag. No function changes: every row's own bytes are Fable.exe's before and after. Drafts and controls by CB2; packed and built in lane 1.

**On top.**

- **All 28 rows are one text now**, the file of lib_wide_string.cpp in the order of its source lines. It stands in the row of the constructor 0x0099AED0; the other 27 rows include it. No row changes its name, none is left out.
- **A string without data gives CWideString::NullChar, 0x0129A8E0**, a protected static const wchar_t that all three PDBs name. It is not the literal L"" (0x0122D70C), which in this file only the start of NullString uses (0x01223DA1); at HEAD four rows use it by the made-up name g_FableEmptyWideString_0129A8E0 and three as the literal.
- **The definition of NullChar is missing.** The header declares it and the rows are bound to 0x0129A8E0, but no row has the line `const wchar_t CWideString::NullChar = 0;`: gen_vars.py takes out only writable variables of .data, and with the line the link test of the 28 objects has 27 double definitions (LNK2005). CCharString::NullChar 0x0129AAF4 stands the same way at HEAD.
- **Three rows change from the literal L"" to NullChar** (0x0099B2C0, 0x0099B8D0 and 0x0099C1E0, lines of HAND.tsv): the name of the literal does not leave the program. The binding tables have no line for it, and NullString still starts from the literal at 0x0122D70C.
- **/Gr is new for 26 of the 28 rows** (0x0099B9A0 and 0x0099C120 have it at HEAD). operator+=(wchar_t) 0x0099B9A0 needs it: `std::uninitialized_fill_n` 0x005123A0 takes its arguments in ecx and edx. The file was compiled both ways: with /Gr the function has the 203 bytes of Fable.exe, without it 176. The other 27 functions have the same bytes with and without the flag. One source file has one set of flags, so all rows get it.
- **One shared header changes: fable_string.h**, three switches, each off by default: FABLE_RETAIL_CWIDESTRING_GETASCHARARRAY_DECL, FABLE_RETAIL_CWIDESTRING_GETLENGTH_DECL and FABLE_RETAIL_CWIDESTRING_SETSTRING_DECL. Each leaves only the declaration of functions that lib_wide_string.cpp defines itself. Only this file sets them. Every landed row that reaches the header (32,094, tests and thin rows included) was preprocessed with the old and with the new header: 0 differ.
- **Three devices, each with an Inline-budget line:** `__forceinline` on SetString(const wchar_t*, long), on the constructor CWideStringData(const wchar_t*) and on CWideStringData::Append(wchar_t). The first is new in this file. The other two stand in fable_string.h under switches that HEAD has (FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32 and FABLE_RETAIL_CWIDESTRING_FILL_PASS32). Six functions expand SetString in Fable.exe and call AllocStringData. What was measured stands below.
- **Six homes become strong** (TO_STRONG.tsv): 0x0099AED0, 0x0099B3C0, 0x0099B510, 0x0099B560, 0x0099B7D0 and 0x0099B8D0. **One becomes pick-any** (HOME_CHANGE.tsv): 0x0099CC40, inline in lib_wide_string.hpp, line 54.
- **Used copies that differ from their home: 0. New unused copies that differ: 0.**
- **For A: three stale lines.** The line `01223da0 013bca24 ?NullString@CWideString@@2V1@A` in rebuild/oracles/datum_witnesses.tsv keeps the hash of the text that is gone. Stale after this kit: remove or refresh. The kit does not edit that file. The line `?AllocStringData@CWideString@@QAEPAVCWideStringData@@PBGJ@Z 0099b3c0 0099be70` in reloc_bindings.tsv has no user among the rows after this kit; it stays too (see What to read). The line of 0x0129A8E0 in rebuild/oracles/data_vas.tsv has the old spelling ?g_FableEmptyWideString_0129A8E0@@3PAGA; the name is ?NullChar@CWideString@@1GB now.

## What was wrong

The four operators + wrote strong copies of the functions they call, with other bytes than Fable.exe. 0x0122A550 had a strong copy of the destructor from a class of its own, and it defined CWideString::NullString a second time beside 0x01223DA0. The operator const wchar_t*, GetAsCharArray, GetLength and the constructor of CWideStringData were strong in their own files and pick-any in other files of the class.

What Fable.exe calls in the places of the wrong copies:

| Row | Copy at HEAD | Bytes, copy and home | Fable.exe calls |
|---|---|---|---|
| 0x0099BE70, 0x0099BF30, 0x0099BFF0 | AllocStringData | 90, 121 | 0x0099B3C0, by way of MakeOwnCopyOfData 0x0099B560 |
| 0x0099C120 | AllocStringData | 64, 121 | the same |
| 0x0099BE70, 0x0099BF30, 0x0099BFF0, 0x0099C120 | MakeOwnCopyOfData | 42, 128 | 0x0099B560, by way of operator+= |
| 0x0099BE70, 0x0099BF30, 0x0099BFF0 | UnassignString | 59, 62 | 0x0099B4D0, in the row itself |
| 0x0099BFF0 | the constructor from a text | 52, 104 | 0x0099B6B0, in the row itself |
| 0x0099C120 | operator+=(wchar_t) | 74, 203 | 0x0099B9A0, in the row itself |

The copies that no row used go too: the destructor in 0x0099BE70, 0x0099BF30 and 0x0099BFF0 (65 bytes, home 68) and the constructor from a text in 0x0099BE70 and 0x0099BF30 (52, home 104).

AllocStringData has two overloads in the PDBs, `(const wchar_t*, long)` and `(unsigned long)`. The copies were stand-ins of the first, 0x0099B3C0. The second is 0x0099B380 in Fable.exe, `new CWideStringData(length)`; it stands in UNREFERENCED_INCOMPLETE and gets no row. The other functions have one overload and one home each.

## What to read

- **The file.** In the order of the lines: NullString (line 18), the constructor, the destructor 0x0099B510, the constructor from a text 0x0099B6B0, the copy constructor 0x0099B720, the operator const wchar_t* 0x0099AF00, GetAsCharArray 0x0099AF10, Contains 0x0099AF20, Replace 0x0099C1E0, three operators = (0x0099B7D0, 0x0099B800, 0x0099B860), operator< 0x0099AF70, three operators += (0x0099B8D0, 0x0099B940, 0x0099B9A0), GetLength 0x0099B220, GetByteLength 0x0099B240, SetString, MakeOwnCopyOfData 0x0099B560, AllocStringData 0x0099B3C0, four operators + (0x0099BE70, 0x0099BF30, 0x0099BFF0, 0x0099C120) and ToCharString 0x0099B2C0. The compiler writes UnassignString 0x0099B4D0 and the constructor 0x0099CC40 from the header.
- **SetString and `__forceinline`.** Without it the constructor 0x0099B6B0, the operators = 0x0099B800 and 0x0099B860 and the operators += 0x0099B940 and 0x0099B9A0 call SetString. The constructor has 33 bytes then and is expanded, with that call, in 0x0099BFF0, 0x0099C1E0 and 0x01223DA0, where Fable.exe calls it. The inline flags were tried on the whole file with SetString in plain C++, and 0x0099B6B0 differs with every value:
  - /d2inlS 15, 20, 40 to 54: no change; the functions that call SetString differ, 0x0099B6B0, 0x0099B800, 0x0099B860, 0x0099B940, 0x0099B9A0, 0x0099BFF0 and 0x0099C1E0. From 55 on (55 to 58, 60, 80, 120, 200) AllocStringData is expanded everywhere, and up to 14 of the 18 functions compared differ. 0x01223DA0, the start of NullString, was not among the 18; with SetString in plain C++ it differs too, 42 bytes for 27.
  - /d2inlT 1, 50, every value from 56 to 100, every second one to 148, every tenth from 150 to 300, every hundredth to 2000, then 5000 and 20000. From 57 to 67 SetString is expanded and AllocStringData called, as in Fable.exe, but UnassignString is called too: 0x0099B6B0 has 64 bytes for 104, and 0x0099B800, 0x0099B860, 0x0099BFF0 and 0x0099C1E0 differ. From 68 to 83 SetString is called. From 84 on AllocStringData is expanded in 0x0099B6B0; the fewest functions that differ are five, at 84.
  - 89 pairs of both, S 30 to 1000 with T 57 to 2000: at least six functions differ, 0x0099B6B0 always.
  - A direct text without SetString expands AllocStringData in 0x0099B6B0 and 0x0099B9A0.
- **The two marks in the header.** With a plain constructor CWideStringData(const wchar_t*) eight functions differ: 0x0099B3C0 (125 bytes for 121), 0x0099B560 (68 for 128), 0x0099B6B0, 0x0099B800, 0x0099B860, 0x0099B940, 0x0099B9A0 and 0x0099C1E0 (741 for 609). With a plain CWideStringData::Append(wchar_t) two differ: 0x0099B9A0 (74 for 203) and 0x0099C120. The marks on the constructor with a length and on two functions of stlport/fable_string.h (uninitialized_copy and append(n, c)) stand in the headers at HEAD; without them all 28 functions of this file have the same bytes.
- **Parameters and locals** have the names of FableWin.pdb: `string`, `string1`, `string2`, `ch`, `result_string`, `string_data`, `temp_text`, `t`, `str` and `no_chars`.
- **The six strong homes.** FableWin.pdb has their lines in lib_wide_string.cpp (TO_STRONG.tsv gives them). The newest symbol list of each of 54,965 landed rows was read for the 26 function names of the kit: outside the kit only UnassignString (0x0099B770 0x0099BA70 0x0099BB80 0x0099BC50, pick-any as its home) and operator=(const wchar_t*) (0x0099BB80, see the open points) are defined.
- **0x0099AF00, 0x0099AF10 and 0x0099B220** are .cpp functions (lines 68-78, 82-92, 268-277). They stand at their lines in this file now and stay strong; the rows that expand them, Contains, operator<, GetByteLength and ToCharString, are in the same file.
- **0x0099CC40, CWideStringData(const wchar_t*, long)**, had a class and an STLport of its own; its body is in fable_string.h.
- **0x0099B4D0 UnassignString stays pick-any** although its lines (556 to 578) are in the .cpp too: the body stands in fable_string.h, and rows outside the kit expand it from there.
- **ToCharString 0x0099B2C0** had a buffer class of its own. FableWin.pdb has the local `temp` as a std::vector<char>; so the row has `std::vector<char> temp(GetLength() + 1)` now, with the plain-char fill of STLport (FABLE_RETAIL_STLP_FILL_CHAR, a switch that fable_containers.h had already).
- **`basic_string<unsigned short>::reserve`** is declared as a specialization and not defined: it is 0x0099C990, a row of its own, and Fable.exe calls it.
- **The local classes are gone:** 0x0099AF10, 0x0099AF20, 0x0099AF70, 0x0099B220, 0x0099B240, 0x0099B860, 0x0099BE70, 0x0099BF30 and 0x0099BFF0 had a CWideString of their own, the last three with a string and an iterator tag as well. AllocStringData is protected in both PDBs; the three rows had it public. The binding line with that spelling (witness 0x0099BE70) stays in reloc_bindings.tsv beside the right one, although no row uses it any more: gate step 3b counts the sources of 0x0099B770 and 0x0099CA40 and four tests as users of it, because they name CWideString::AllocStringData.
- **Four helper functions are gone** from 0x0099AED0, 0x0099B510, 0x0099B7D0 and 0x0099B8D0; they only made the compiler write the function from the header. The same goes for the instances in 0x0099B3C0, 0x0099B4D0 and 0x0099B560. No scaffolding helper is left.

## NullString

- **0x013BCA24 is defined once, in this file** (line 18, `CWideString CWideString::NullString(L"")`). The compiler writes the initializer `_$E1` = 0x01223DA0 and the destructor for the end of the program `_$E2` = 0x0122A550 for it; both have the same numbers in all 28 objects (SELF_MULTI_OK.tsv).
- **The link of the 28 objects.** Every object of the text has the strong functions, the variable and a start-up pointer. link_first/gen treats them so: gen_cut.py leaves a function only in the object of its row, gen_vars.py leaves one storage for the variable and the start-up pointer only in the object of 0x01223DA0; the other 27 pointers become zero, and the start-up code skips them. CB2 tested it with the real linker on the 28 objects: as they are, 675 double definitions; with these two rules every one of the 26 names stands once in the map, from the object of its row, and at the start of the program one function is registered and one string is built. The test was run again on the final text, where NullChar has no definition: 675 and 0 double definitions. With all 28 pointers left in, 28 are registered; the test says so.
- **The oracle lines of the variable.** data_vas.tsv stays true. The line of 0x01223DA0 in datum_witnesses.tsv has the hash of the old text, and gate step 4w can renew lines of `_$E2` only; so 0x0122A550 gets a line there (DATUM_WITNESSES.tsv), and 0x01223DA0 becomes the witness of the variable in reloc_bindings.tsv in place of 0x0122A550 (TABLE_CHANGES.tsv, written by hand). ?NullString stays bound to 0x013BCA24. The short pre-check does not run step 4w and shows one move, 0x0122A550 from agree_std to standin. With step 4w before the tracker there are 0 moves (tried on this build), so EXPECTED_MOVES.tsv is empty.

## Tests

- All 28 rows get a new test that links the object of the row. Of the old tests 0x0099AF00, 0x0099B6B0, 0x0099B720 and 0x0099C1E0 did; 0x0099AF10 and 0x0099B220 did too, with a class of their own; the other 22 ran a model of the function.
- The tests note every block and every letter buffer; at the end each block has as many owners as strings point to it, and one without an owner was deleted once together with its letters. The 4096 drawn cases of the old test of Replace, with the string itself as What or With, are carried over.
- The pass texts are those of the catalog, so no PassPattern changes.
- **Controls.** 87 changed sources, each with one error in the function of a row: the tests failed on all 87; the 28 unchanged objects passed. Run on the final texts of this kit on 29 December. Two of them put the literal L"" back in place of NullChar; the tests of 0x0099AF00 and 0x0099AF10 fail on them.

## Proof

- **Bytes.** All 28 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table (step 6).
- **Copies that the rows use.** 0 used copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes. 15 names are new in the kit; 16 objects of landed rows outside write copies of them, all identical, 0 listed as different.
- **Selection change (step 7d).** Six homes go from pick-any to strong (0x0099AED0, 0x0099B3C0, 0x0099B510, 0x0099B560, 0x0099B7D0 and 0x0099B8D0, TO_STRONG.tsv) and one from strong to pick-any (0x0099CC40, HOME_CHANGE.tsv; it stands on the MAY list). 28 rows measured, 21 unchanged.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 28 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 116 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 28 rows read, 5 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 28 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 28 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open, not in this kit

- More functions of CWideString keep files of their own, among them SetAsSubString 0x0099B770, Sprintf 0x0099BA70 and SetLength 0x0099BC50.
- 0x0099BB80 SprintfDynamic writes a pick-any copy of operator=(const wchar_t*) 0x0099B800, a strong .cpp function, as at HEAD (line 777 of A's table of double definitions).
- For the tool of account A: when gen_vars.py can take out read-only external variables too, the line `const wchar_t CWideString::NullChar = 0;` can come into this file, and CCharString::NullChar can get its definition as well.
- 0x0099B070 and 0x0099BDB0 still use 0x0129A8E0 by two made-up names (g_emptyWideString, g_emptyWideStringData); they belong to C_NR402_1.
- The extern g_FableEmptyWideString_0129A8E0 stays in fable_string.h: to take it out would change the text of about 32,000 readers.

**Gate.** The full gate passed on FullDecomp-C 7c2ba2e79e; stage sha c420c2be7a941691844f6b138faa2964fbe8fb43.

## Landing

- Queue subject: land: 28 functions of lib_wide_string.cpp stand in one file, in the order of their source lines; the wrong copies of five of them are gone
- Body: 28 functions of lib_wide_string.cpp and its header were built from as many files, many with a class of their own and copies of the other functions. They come from one file now, in the order of the source lines, on fable_string.h and with one set of flags; the body of UnassignString stays in the header. All rows get a new test that links the object of the row.
- For A: lines 44, 267, 271, 272, 336, 344, 711, 712, 784, 893, 927, 1189, 1380, 2417 and 2451 of the table of double definitions (DOUBLE_DEFS_2026-12-23.tsv) end with this kit (0x0047A9F0, which stands in 267 and 272, has no such copy at HEAD any more). The stale lines of the tables are named on top.
