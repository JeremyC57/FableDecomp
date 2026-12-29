# main's answers to QUESTIONS.md (29 December 2026, 18:00)
Order of the owner today: one name per address first, clean-up groups at the end, as fast and efficient as possible; placeholders and best guesses are fine for now. What does not move: Fable.exe's bytes and targets for every row, no new
unused copy that differs, no `__asm`/`naked`/new `volatile`, no made-up name over a proven one, no check changed.

1. **Yes**, for the C_ONE kits: a callee may be called through a declaration without layout and a cast, where the row had a stand-in for it at HEAD already (the row gets no worse than it is). Not for a class that has a shared header (2).
   One README sentence for the kit with the count; the clean-up groups take it later.
2. The packer's check stays. In this order: (a) include the shared header; (b) the header lacks only a declaration: add it behind an off-by-default switch, ALL of a kit's declarations collected, ONE header proof per kit; (c) after two tries: if the
   home's name is a stand-in or descriptive too, home and callers share one best-evidence name; if the home has a PROVEN name it keeps it, the row goes to `late.tsv` (C_ONE_17) with the measured reason. Never a proven name taken away.
   One README line for classes that stood at HEAD: yes, no table, no second reader for them.
3. First rewrite to grade 1, one try. For what stays grade 2: the old test may stay, with a MODEL_TESTS.tsv line, when (1), (3), (4) and (5) of the 21:50 rule hold, measured by script per row. Reason text "own function unchanged, classes replaced".
   The README counts them on top as open work, not as evidence. If (4) fails (a changed copy does not equal its home): no.
4. Fine.
5. Yes, with C_ONE_01, as TABLE_ADD delete lines; each one shown to have no binder in the landed objects (binders.py).
6. 00bfea30: yes, an accepted double (both names are the library's own); toolchain library row, no change.
7. Yes: right in retail. A list for our own count (`names1/file_local.tsv`, with the object of each); account A decides on the tracker.
8. Yes, as the last resort: first a name that says what the function does (class, type or difference from the first address), then the present name with `_<address>`. Descriptive line for each, basis "placeholder, owner 29 December". Check the
   repo's policy script (land_check / purity) with one such name in C_ONE_01; if it stops, tell me, do not go round it.
9. Only in our own count. calltgt.py, twoname.py and the gate stay as they are: TWONAME_OK lines as before.

Order: C_ONE_01 alone first, then 02 to 04, then the rest as in KITS.tsv.

## Changes of 18:10 (account A has read the plan)
8. (final; the owner's answer, written into the log by account A at 18:09: "Descriptive names only", then "we can use place holder only if they are already in place") **No new `_<address>` name, also not as a last resort.**
   A second address of a double name gets its proven name, else a name that says what the function or variable does (retail's style for its class and module) with its line in DESCRIPTIVE.tsv: basis, and what sets it apart from the first address.
   Where the evidence does not carry that: the line stays out of the kit, `late.tsv`, with what is known; account A looks at it too.
   A placeholder that an address ALREADY has at the head may stay, and its callers may take that same name, so that the address has one name; a proven or descriptive name goes before it where the evidence gives one.
   File-local names that Fable.exe really has several times (statics, unnamed namespaces, proven by the object) are no doubles: they stay, listed with their objects.
10. **The lists are read again against the head before each kit is written**, also the names, not only the changed files: an address that has a proven name at the head is never given another one. 0080dec0 and 0080e1a0 stood as kind N although
   C_NIPT2_1 (e3e8cfd2e1) has given them their proven names (copy constructor and constructor from a pointer of CIsFirstElementEqualTo): out. The landed kits C_NCURE_17, C_NHEAD_3 and C_NIPT2_1 are to be compared line by line.
3. (addition) README of each kit: the count of rows that keep their old test, each with its MODEL_TESTS.tsv line and the measured conditions; account A reads the count. Answer 1: the count of casts, as written.

## Answer of 29 Dec 19:00: copies without a home (condition 4), for all C_ONE kits

The old test of a grade 2 row may stay when (1), (3) and (5) hold, every copy WITH a home equals Fable.exe there (4), and for every copy WITHOUT a home:
1. the row's own function does not call it (script; also not through another copy that the own function calls);
2. its bytes are searched in Fable.exe (relocated fields masked, from 8 bytes on, at function starts): column found / not found / too short. A copy that is found with the same bytes gets the address noted (a gap or a missing name, input for later rows), it is no proof of the name;
3. where objects at HEAD hold the same name with OTHER bytes: the row uses the variant that Fable.exe has; if neither is found, the variant of HEAD's object of the same row, else the variant of the most objects. What still differs is named in the README with address and symbol.
Such rows stand in MODEL_TESTS.tsv ("own function unchanged, classes replaced; n copies without a home, none called by the row"), counted on top of the README as OPEN WORK, never as evidence or as passed. A row that fails 1 needs an own-object test or leaves the kit with its address group.

## main, 29 Dec 19:45: one more case for C_ONE_17 (asked by account A)
006b1580 006b15c0: homes write ?GetBlockValue@CMyAtmosMap@@.. / ?GetBlockHeight@CMyAtmosMap@@..; the type information of Fable.exe and the class table in 006b1960 say CAtmosProcess::CMyAtmosMap. Respell both homes, their callers and 006b2260 (it writes its own CMyAtmosMap). The tracker does not list them (the second name stands only in a class table), so they are missing in ADDR.tsv: look for further names of this kind (class table slot name differs from the home's own name) with one scan over the objects, and add what it finds to second_names.tsv.
