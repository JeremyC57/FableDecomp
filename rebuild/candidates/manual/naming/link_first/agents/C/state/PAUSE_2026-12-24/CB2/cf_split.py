import os,re
L=os.environ['L']; p=L+'/extra/C_CHUNKEDFILE_1/README.md'; t=open(p).read()
def r(a,b):
    global t
    assert a in t,a; t=t.replace(a,b)
r("Account C kit (builder CB2): 86 rows, 2 shared headers, NAMES names. **Built from B's hand-over** (B_CHUNKEDFILE_1, 85 rows).","Account C kit (builder CB2): 73 rows, 1 shared header, NAMES names. **Built from B's hand-over** (B_CHUNKEDFILE_1, 85 rows). The other 13 rows of B's kit, which have no name in common with these, are C_CHUNKEDFILE_2.")
r("It needs no other open kit.\n","It needs no other open kit; C_CHUNKEDFILE_2 can land before or after it.\n")
r("Both definitions were strong. It includes 0x00AA8830 now and has no code of its own (69 bytes, equal to Fable.exe).","Both definitions were strong. It includes 0x00AA8830 now and has no code of its own (69 bytes, equal to Fable.exe). The two places in Fable.exe: 0x00AA897B to 0x00AA8A49, where _M_insert_overflow is expanded as well, and 0x00AA8B15 to 0x00AA8B4E, which calls it. Each begins with SetParent's store.")
r("so the row includes that file now (36 bytes, equal to Fable.exe).","so the row includes that file now (36 bytes, equal to Fable.exe). The address stands in slot 0 of the class table 0x0129E474 and nowhere else.\n\nAll three functions are in lib_chunked_file.obj in Ego_r and in FableWin.")
a=t.index("### C. Functions out of made-up helper classes"); b=t.index("**Left out.** 0x00AC5190"); partC=t[a:b]; t=t[:a]+t[b:]
r(", 0x00ABC7B0, 0x00ABC890. Landed",", 0x00ABC890. Landed")
r("- 0x00ABC7B0 and 0x00ABC890, the destructors of C3DMeshFileVerticesChunk and C3DMeshFileTrianglesChunk: none that differs (outdiff).","- 0x00ABC890, the destructor of C3DMeshFileTrianglesChunk: none that differs.")
i=t.index("Three parts: (A)"); j=t.index("\n",i); t=t[:i]+"Two parts: (A) the shared chunk classes, 20 rows; (B) the class tables of the other chunk classes, 53 rows."+t[j:]
r("**Home changes (HOME_CHANGE.tsv).** Five homes","**Home changes (HOME_CHANGE.tsv).** Four homes")
r("| 0x00ABC7B0 ~C3DMeshFileVerticesChunk | 0x00ABEE10 |\n","")
r("They take that owner's flags" if "They take that owner's flags" in t else "All five take that owner's flags","All five take that owner's flags")
r("; the owner's body needs it.","; the owner's body needs it, because ReadFromFile has the array `char chunktype[5]` on its stack, and Fable.exe has the guard there (0x00AA8B9E).")
print(re.findall(r"[^.]*owner's body needs it[^.]*\.",t))
C="00AA5B30 00AA6A60 00AA9E10 00AAA0C0 00ABC780 00ABC7B0 00ABC800 00ABD150 00ABEC70 00ABEE10 00AC2920 00AC2970 00AC29C0".split()
i=t.index("| Models | Rows |"); j=t.index("\n\n",i); tb=t[i:j].split('\n'); T1=tb[:2]; T2=tb[:2]
for l in tb[2:]:
    m,rows=[x.strip() for x in l.strip('|').split('|')]; rs=rows.split()
    x=[q for q in rs if q[2:] not in C]; y=[q for q in rs if q[2:] in C]
    if x: T1.append('| %s | %s |'%(m,' '.join(x)))
    if y: T2.append('| %s | %s |'%(m,' '.join(y)))
t=t[:i]+'\n'.join(T1)+t[j:]
i=t.index("**A second strong definition goes.**"); j=t.index("**Helpers without a home"); sd=t[i:j]; t=t[:i]+t[j:]
r("(NOHOME_BOOK.tsv, 10 lines).** The deleting destructors in slot 0 of ten class tables.","(NOHOME_BOOK.tsv, 8 lines).** The deleting destructors in slot 0 of eight class tables.")
r("0x00AA7370 0x00AAB110","0x00AAB110"); r(" 0x00AC1900 0x00AC3960."," 0x00AC1900.")
r("21 constructors and destructors","DEBT constructors and destructors"); r("HEAD has the same 21","HEAD has the same")
r("equal in all 86","equal in all 73"); r("86 PASS (`logs/kit_tests.log`). 0x00ABEC70 has a new test on the real class; all others stay.","73 PASS (`logs/kit_tests.log`). No test file changes.")
r("- INCLUDERS\n","- 147 landed rows include engine/CChunkedFileSuperChunk.h, or the header changed by C_CHUNKEDFILE_2. Their preprocessed text is the same with the headers of HEAD and with the changed ones (`equiv_check.py`, 0 differences).\n")
r("- Body: 86 rows, built","- Body: 73 rows, built"); r(" Six functions that stood in made-up helper classes are members of their own classes.","")
open(p,'w').write(t)
partC=partC.split('\n',2)[2]
u="""# C_CHUNKEDFILE_2: four mesh chunk classes have their own functions and right class tables

Account C kit (builder CB2): 13 rows, 1 shared header, NAMES names. **Built from B's hand-over** (part C of B_CHUNKEDFILE_1; the other rows are C_CHUNKEDFILE_1, and either kit can land first). Every row was compiled and compared again on the newest text; B's edits needed no correction. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

## 1. What changes, and why

"""+partC.rstrip('\n')+"""

**A home that turns pick-any (HOME_CHANGE.tsv).** 0x00ABC7B0, the destructor of C3DMeshFileVerticesChunk, is an inline function: Fable.exe has it expanded at 0x00ABEE10 (`inline_places.py`). The address is on the list of `home_change.py`.

"""+sd.rstrip('\n')+"""

## 2. Copies, tests, checks

**Copies that differ from retail and stay.** HEADNEQ

**Outside copies.** OUTSIDE

**One constructor with two definitions, as at HEAD.** 0x00ABC780, the constructor of C3DMeshFileVerticesChunk, is an ordinary function in its own row and a pick-any copy in 0x00ABC800, which creates the class. The bytes are equal. Step 6b counts it as debt of HEAD.

**Helpers without a home (NOHOME_BOOK.tsv, 2 lines).** The deleting destructors in slot 0 of the class tables 0x0129E3C0 and 0x0129EF4C. Each equals retail at its address, 0x00AA7370 and 0x00AC3960. Those rows are landed under private names. They can take `??_G<class>@@UAEPAXI@Z`, as the note of each line gives it.

**Models that stay in a row.** All are at HEAD already.

"""+'\n'.join(T2)+"""

**Class tables.** VTAB

**COMDAT selection.** SELECTION

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 13, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Build: BUILT. Behaviour tests: 13 PASS (`logs/kit_tests.log`). 0x00ABEC70 has a new test on the real class; all others stay.
- The landed rows that include engine/C3DMeshFilePartitionChunk.h have the same preprocessed text with the headers of HEAD and with those of the kit (`equiv_check.py`, 0 differences).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: four mesh chunk classes have their own functions and right class tables
- Body: 13 rows, built from B's hand-over. Six functions that stood in made-up helper classes get their PDB names as members of C3DMeshFileVerticesChunk, C3DMeshFileXUVTangentChunk, C3DMeshFileDummyObjectChunk and C3DMeshFilePartitionChunk. The rows that store these classes' tables declare the virtual functions as both PDBs have them, so every slot names the right function.
"""
open(L+'/extra/C_CHUNKEDFILE_2/README.md','w').write(u); print(len(t),len(u))
