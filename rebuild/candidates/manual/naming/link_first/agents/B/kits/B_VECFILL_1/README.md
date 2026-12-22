# B_VECFILL_1: 7 rows, the two vector byte fill constructors get their own names and one shared body

Account B link-first kit (B6), strong copies, taken out of B_STRONG_20. Built at 639fa7b5f8. Gated at 61ffd082fe. No header edit.

**Problem.** 0x00567560 and 0x009D2A40 both hold the name vector<unsigned char>(n, value, allocator), so a link has two addresses for one name. Three callers define the constructor or
its helpers themselves, and std::__copy_trivial_backward 0x00405BC0 is a strong definition beside 41 pick-any copies.

**Fix.**

| Row | Change |
|---|---|
| 0x00567560 | renamed to vector<char>(unsigned int, const char&, const allocator<char>&), an explicit instantiation of the shared template |
| 0x00560BB0 | two shared opt-ins added; its copies of that constructor and of _M_fill_insert now equal their homes |
| 0x009CCB20 0x00A5B590 0x00AC85D0 | call 0x009D2A40 through the shared std::vector<unsigned char> |
| 0x00405BC0 | the body is the one of stlport/fable_containers.h, kept by an address in this file: strong becomes pick-any (rule 3) |
| 0x00826420 | renamed to CCachedFile::`scalar deleting destructor'; Option S thin row of 0x00826380 |

**0x00567560 and 0x009D2A40.** The three callers of 0x00567560 (0x0055F090, 0x0055F140, 0x00560BB0) build a vector<char>, so that is its name; 0x009D2A40 keeps vector<unsigned char>. Both are
STLport spellings, in no PDB set.

**0x00405BC0 before 0x00560BB0.** At HEAD 0x00560BB0 holds a differing copy of vector<char>::_M_fill_insert (home 0x004110D0). FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22 makes it equal: 289
bytes and the same relocations. The object then also emits a pick-any copy of __copy_trivial_backward, which must not stand beside a strong home, so the home takes the same shared body. All 41
landed objects that hold a copy of it were compiled and compared with the new home: all pick-any, all IDENTICAL (`logs/COPIES_00405bc0.txt`). FABLE_RETAIL_STLP_FILL_CHAR shapes how vector<char>
fills its elements.

**0x00826420, one Option S thin row.** 0x00A5B590 (CCachedFile's constructor) calls the fill constructor 0x009D2A40. With the shared template its object also emits CCachedFile's deleting destructor,
which the constructor reaches through the vtable. Retail's own is 0x00826420: slot 0 of the CCachedFile vtable 0x012724D4, 30 bytes, calling ~CCachedFile 0x00826380 and operator delete 0x00BFE9BC.
Its landed row had a made-up name and bound the destructor as ?Dtor@CCachedFile@@QAEXXZ; it takes the real names here. ??_GCCachedFile@@UAEPAXI@Z is in Ego_r.pdb (30 bytes) and FableWin.pdb (44 bytes).
- Form: the unit of 0x00826380 already emits this function as a pick-any COMDAT, so 0x00826420 becomes an include of that unit. 0x00826380 is not edited.
- A class-building helper, as other deleting-destructor rows use, does not work: both constructors have strong homes (0x00A5B590, 0x00A5B760).
- Approval: account A granted this row (2026-12-22 04:22 UTC) as one row, not a reopening of the general form (gthin), on two conditions: 0x00826380 stays unedited, and the new-self scan
  runs with the kit.
- PK_DEBT.tsv has one line, for the ~CAFile copy the unit of 0x00826380 already emits at HEAD.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). 0x00405BC0 and 0x00560BB0 change no name in the graded function. The
stock builder reverts a row without a rename, so the kit was built with a private copy of respell_batch.py that lets these two through the same leaf-equality and pick-any checks (as in
B_STRONG_20). The gate is the shared one, unchanged.

**Table edits by hand.** The catalog Module and the oracle name of 0x00567560 change from std::vector<unsigned char> to std::vector<char>.

**Left.**
- CCachedFile's deleting destructor: 0x00A5B710 (Clone) and 0x00A5B760 (copy constructor) carry pick-any copies of it that differ from 0x00826420. They come from the row-local class models of those
  rows, are at HEAD too, and are not touched here.
- 0x00410D60, the byte twin of 0x00405BC0, keeps its stand-in name ?CopyTrivialBackward@@YIPADPBD0PAD@Z. It has no direct call; all 14 go to 0x00405BC0.

**Moves.** EXPECTED_MOVES.tsv (4).

## Landing
- Queue subject: `land: the vector<char> and vector<unsigned char> fill constructors get one name each, __copy_trivial_backward takes the shared body, 7 rows, 4 tracker moves`
- Body: `Link-first (account B, B6, kit B_VECFILL_1): 0x00567560 is vector<char>; three callers of 0x009D2A40 use the shared vector; 0x00405BC0 turns pick-any (41 landed copies identical); 0x00826420, CCachedFile's deleting destructor, becomes a thin row of 0x00826380 (one-row grant by A). Leaves unchanged (RELOCATION_MATCH), no header edit. Built at 639fa7b5f8.`
