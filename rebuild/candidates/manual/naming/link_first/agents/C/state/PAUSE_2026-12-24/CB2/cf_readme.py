import os,re
L=os.environ['L']; t=open(L+'/ho/b/B_CHUNKEDFILE_1/README.md').read()
def r(a,b,n=1):
    global t
    assert t.count(a)>=1,a; t=t.replace(a,b)
def cut(a,b,new):
    global t
    i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
cut("# B_CHUNKEDFILE_1","Homes that go from strong","""# C_CHUNKEDFILE_1: the chunked file classes have right class tables and one name per function

Account C kit (builder CB2): 86 rows, 2 shared headers, NAMES names. **Built from B's hand-over** (B_CHUNKEDFILE_1, 85 rows). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

**What differs from B's patch.** Every row was compiled and compared again on the newest text, and all checks in section 2 are new. Two rows have another text:

- 0x00AA84F0, CChunkedFileSuperChunk::AddSubChunk, was not in B's kit. It had a full text of its own, and 0x00AA8830 defines the same function as well: retail has it expanded twice there. Both definitions were strong. It includes 0x00AA8830 now and has no code of its own (69 bytes, equal to Fable.exe).
- 0x00AA8D50, the deleting destructor of CChunkedFileChunk. B's text built an object of a made-up derived class, because CChunkedFileChunk is abstract, and that class had a function table with no counterpart in Fable.exe. The object of 0x00AA8830 holds the function already, so the row includes that file now (36 bytes, equal to Fable.exe).

""")
r("Landed objects outside the kit with a copy of them:","Landed objects outside the kit with a copy of them (OUTSIDE):")
r("## 1. What changes\n\nThree parts: (A) the shared chunk classes, 19 rows; (B) the class tables of the other chunk classes, 53 rows;","## 1. What changes\n\nThree parts: (A) the shared chunk classes, 20 rows; (B) the class tables of the other chunk classes, 53 rows;")
r("**Rows (19).** 0x00AA7710","**Rows (20).** 0x00AA84F0 0x00AA7710")
r("**Names closed: 6, 2 of them on the original lists**: 0x00AA7590","**Names closed: 6**: 0x00AA7590")
r("**Thin rows and flags.** 0x00AA7590, 0x00AA75C0 and 0x00AA76D0 include the source of 0x00AA8830, which defines all three bodies strongly at HEAD already. They are `inline` there now, as retail expands them in several callers, so each address has one body in one source. They take that owner's flags","**Thin rows and flags.** 0x00AA7590, 0x00AA75C0, 0x00AA76D0, 0x00AA84F0 and 0x00AA8D50 include the source of 0x00AA8830, which defines the first four bodies strongly at HEAD already. The first three are `inline` there now, as retail expands them in several callers, so each address has one body in one source. AddSubChunk stays an ordinary function. All five take that owner's flags")
r(" (`inline_places.py`: FOUND, all nine)"," (`inline_places.py`)")
r("The method and the texts come from account A's research (RS3, chunked file classes); every slot","The method and the texts come from research on the chunked file classes (RS3); every slot")
r("**Rows (53).**","**Rows (53, with 0x00AA8D50 as a thin row).**")
i=t.index("## 2. Copies, tests, checks"); models=t[t.index("| Models | Rows |"):t.index("**Tests.** 0x00ABEC70")]
models=re.sub(r' 0x00AA8D50','',models)
t=t[:i]+"""## 2. Copies, tests, checks

**Copies that differ from retail and stay.** HEADNEQ

**Outside copies.** OUTSIDE2

**Two definitions of one constructor or destructor, as at HEAD.** 21 constructors and destructors of the chunk classes are ordinary functions in their own row and pick-any copies in a neighbour that creates or destroys the class. The bytes are equal, and HEAD has the same 21. Step 6b counts them as debt of HEAD. A later kit can make one unit of each pair.

**A second strong definition goes.** At HEAD 0x00ABEC70 defined CCharString::CCharString(const char*, long) itself, a stand-in, beside the strong home 0x0099EBF0. It is gone. Copies of this constructor in 0x0099F690, 0x0099F9B0, 0x004FE630, 0x005ACEDA and 0x00B05A90 are not changed by this kit.

**Helpers without a home (NOHOME_BOOK.tsv, 10 lines).** The deleting destructors in slot 0 of ten class tables. Each equals retail at its address: 0x00AA7370 0x00AAB110 0x00AAEE70 0x00AAEEB0 0x00AAEED0 0x00AAFFF0 0x00AB0A10 0x00ABEEB0 0x00AC1900 0x00AC3960. Those rows are landed under private names. They can take `??_G<class>@@UAEPAXI@Z`, as the note of each line gives it.

**Models that stay in a row.** All are at HEAD already.

"""+models+"""**Class tables.** VTAB

**COMDAT selection.** SELECTION

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 86, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Build: BUILT. Behaviour tests: 86 PASS (`logs/kit_tests.log`). 0x00ABEC70 has a new test on the real class; all others stay.
- INCLUDERS
- For the build the catalog lines (six rows take /GS) were one local commit, which was dropped afterwards. Pre-check and gate run on plain FullDecomp.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the chunked file classes have right class tables and one name per function
- Body: 86 rows, built from B's hand-over. The rows that store the class table of a chunk class declare its virtual functions as both PDBs have them, in the slot order of Fable.exe, so a virtual call reaches the right function. The constructor of CChunkedFileChunk and the destructor of CChunkedFileSuperChunk have one name each. Six functions that stood in made-up helper classes are members of their own classes.
"""
open(L+'/extra/C_CHUNKEDFILE_1/README.md','w').write(t); print(len(t)); print(re.findall(r'__\w+__|B_\w+|account [AB]',t))
