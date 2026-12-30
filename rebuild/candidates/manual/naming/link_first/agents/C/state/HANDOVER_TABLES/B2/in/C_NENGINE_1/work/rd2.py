p='SCRATCH/lanes/CB3/ne1/readme.txt'; t=open(p).read()
def rep(a,b):
    global t
    assert t.count(a)>=1,a[:80]; t=t.replace(a,b)
rep('| in total | 54 | 0 |','| in total | @UH@ | 4 |')
i=t.index('- **Three homes join:**'); j=t.index('- **Four rows get compiler flags**')
t=t[:i]+'''- **It lands after C_NCURE_6.** 0x005F64DD and 0x005F4B30 are rows of that kit. At HEAD they have copies of five members of `vector<CDefPointer<const CHeroAbilityDef> >` that differ from the homes 0x005F847F, 0x005F9F37, 0x005F9F5A, 0x005FA10A and 0x005FA3A5, which get their whole names here. The texts of C_NCURE_6 have the homes' bytes.
- **Fifteen rows join** because of names (section 2): three homes that rows of the kit call, and twelve rows whose copies differed from homes that get their real names, or that call one by the old name.
- **The four used copies that still differ are HEAD's,** all in 0x0075E4C0: its own strong `CPersistContext::Transfer` for float 0x00410620, long 0x00410BE0, CCharString 0x004109A0 and C3DVector 0x004859AD. The row joins only for `_M_insert_overflow` 0x0075F860. A kit for the whole Transfer family has to cure them.
'''+t[j:]
i=t.index('- **Four rows get compiler flags**'); j=t.index('- **41 names stand')
t=t[:i]+'''- **Four rows get compiler flags** (CATALOG_EDITS.tsv): 0x00A4B020, 0x00A4B1D0 and 0x006E54D0 `/Gr`, because without it 0x00A4B020 is not equal; 0x0070B240 `/d2inlT48`: Fable.exe expands the copy constructor of the blend list in the two helpers 0x0070AA50 and 0x0070AAF0 and calls it in 0x0070B240 itself. T46 and T50 give the same; without the flag 18 other forms gave either the function or its copies, not both.
'''+t[j:]
rep('for all 97 symbols','for all 106 symbols')
i=t.index('## 2. The three homes that join'); j=t.index('- **0x005F847F `std::__copy`**')
t=t[:i]+'''## 2. The rows that join, and one destructor

- **Three homes that rows of the kit call:** 0x005F847F, 0x0070AAF0, 0x00B2E830.
- **Eleven rows whose copies differed from a home that has its real name now.** Step 6b compares every copy of such a name. 0x00660B5D, 0x00660BD8 and 0x00660C53 take the one body of `RemoveThingFromTask` from the shared header; the six `find_if` 0x0065F9E0, 0x0065FA0A, 0x0065FA34, 0x0065FA5E, 0x0065FA88 and 0x0065FAB2 call `ReleaseData` by its name in their copy of `__find_if`; 0x0070B1C0 instantiates one member instead of the whole vector; 0x0075E4C0 only declares `_M_insert_overflow` of its two vectors.
- **0x0075F130 `std::__copy<CKeyCamera*, ..>`** calls `CKeyCamera::operator=` 0x0075EF00, whose class is nested now.
'''+t[j:]
rep('97 of 97 rows. *Behaves','106 of 106 rows. *Behaves'); rep('89 rows have a test that runs','98 rows have a test that runs'); rep("HEAD's 97 files define 564 classes, structs and enums of their own, now none is left","HEAD's 106 files define @LD@ classes, structs and enums of their own, now @LN@")
rep('473 of the 564','@LS@ of the @LD@')
rep('97 of 97 rows equal','106 of 106 rows equal'); rep('97 of 97 tests pass and none of the 89 new ones','106 of 106 tests pass and none of the 98 new ones'); rep('**Tests.** 89 rows','**Tests.** 98 rows'); rep('of the 89 tests,','of the 98 tests,'); rep('land: 97 rows','land: 106 rows')
rep('- 0x005BBB7D, 0x005EE0E7, 0x0075EF00','- 0x005EE0E7, 0x0075E4C0, 0x0075EF00')
rep('**Names of HEAD that were wrong or made up:**','**Names of HEAD that were wrong or made up,** among 53 that change:'); rep('`RBTree_FindNode_Dup` (0x005BACEC), ','')
t=t.replace('## 6. Not checked\n','''## 6. Left out, and not checked

- **0x005BBC4E, 0x005BBB7D and 0x005BACEC** (`operator[]`, `insert` and `_M_lower_bound` of `map<EClothingSuitPart, bool>`) stay as at HEAD, with short names. With its whole name 0x005BBC4E meets the copies in 0x005B76D1 and 0x005B8743, the two screens of the clothing inventory, which are 78 bytes long instead of 69 and are used. Each of these two rows has 14 more used copies that differ; they need a cure of their own first.
''')
open(p,'w').write(t)
