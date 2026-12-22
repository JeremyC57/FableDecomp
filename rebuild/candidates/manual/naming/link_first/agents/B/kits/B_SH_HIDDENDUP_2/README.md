# B_SH_HIDDENDUP_2: 19 rows stop emitting wrong copies of STL helpers, and 11 homes get their self line

Account B link-first kit (B7), second part of the duplicates that B_SELFLINES_1 left out (it added the other self lines; both kits add self lines, no address is in both). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_SH_HIDDENDUP_2.tsv`, `logs/edits.patch`). Built at dde5512fc5. Gated at 7bc4b27ffb.

**Problem.** Eleven homes define a helper under its right full name, pick-any, but the self table lacks the line, because the Leaf comment is cut short. Adding the line alone fails in step 6b: other landed rows emit a copy of the same
name with other bytes. The linker keeps one of the copies, so a wrong one could win.

**Change.** The rows that emit a differing copy now emit the home's body. The homes are not edited.

| Home(s) | Row(s) edited | What was wrong |
|---|---|---|
| 0x00673700 | 0x00674300 | `__copy_ptrs` called `__copy`; retail has the loop in it: `__copy` forced inline, as the home has it |
| 0x00A535F0 | 0x00A54BB0 | same |
| 0x00A7E930 | 0x00A81690 | same; engine/C2DVector.h in place of the local class |
| 0x00BDB670 | 0x00BDB9F0 0x00BDBB70 | same |
| 0x00AB13D0 | 0x00AB2E40 | the same with `__copy_backward` |
| 0x00B7AF60 | 0x00B7CAB0 | same |
| 0x0081A710 | 0x0081D200 | same; `_M_insert_overflow` 0x0081C360 is declared only, as in its siblings 0x00AB2E40 and 0x00B7CAB0 |
| 0x00A74840 | 0x00A74AC0 | `copy()` was a hand-written loop; now STLport's chain copy, `__copy_ptrs`, `__copy`; the local C2DVector gives way to engine/C2DVector.h |
| 0x00A74AC0 0x00A748E0 0x00A74940 | 0x00A74EA0 | it calls all three and held short stand-ins of them (69 bytes for `_M_range_insert`, retail has 376); now STLport's bodies, equal to the homes |
| 0x00A13490 | 0x00A74940 | its copy of `__uninitialized_copy` copied words; engine/C2DVector.h in place of the local class |
| 0x00568150 | 0x00560720 | `_M_insert_overflow` becomes STLport's POD body with `fill_n` |
| 0x0074CD10 | 0x0074D600 | the element class's copy constructor holds the item in a local, as the home has it, so `__uninitialized_fill_n` keeps x and n in retail's registers |
| 0x007B6D70 | 0x007B6EF0 | same |
| 0x004AA190 0x007B8230 0x007AF940 | 0x004AC940 0x007B99E0 0x007AFD10 | same, for homes that already have a self line |
| 0x007AF940 | itself | `__false_type` moves into `std`, so its name is the PDB form |
| 0x0074CD10 | 0x00799CD0 | calls the home by its real name |

**Copies.** All 25 copies of landed homes that change against HEAD are IDENTICAL to their home (bytes, relocation names, selection; `logs/ALLCOPIES.txt`). Besides the homes above, this settles the copies of 0x004408A0 in 0x00560720,
0x00A13490 in 0x00A74AC0 and 0x00A7F9B0 in 0x00A81690; 0x0081D200 no longer emits one of 0x0081C360. The other copies are as at HEAD: 0x00674300 keeps its `__uninitialized_copy`, and the rows with CIntelligentPointer keep their
deleting destructors, two of which (0x0065D863 in 0x007B6EF0, 0x0065D7BA in 0x007B99E0) differ from the home and are reached only through the class's vftable.

**What step 6b showed.** The first pre-check, with 17 rows, stopped on 0x00A74EA0 against 0x00A74AC0: with its self line in the table, 0x00A74AC0 `_M_range_insert` met a differing pick-any copy, called by 0x00A74EA0. No research
sheet had it. 0x00A74EA0 held three wrong copies at HEAD, of all three functions it calls (0x00A74AC0, 0x00A748E0 `erase`, 0x00A74940 `reserve`); all three are now equal to their homes. That added 0x00A74EA0 and 0x00A74940 to the kit.

**No declared destructor in the element class.** The homes declare `virtual ~CIntelligentPointer() { }`. In 0x004AC940 0x0074D600 0x007AFD10 0x007B6EF0 0x007B99E0 that line would change the emitted deleting destructor to 36 bytes, which
differs from its home (0x004A9710 0x004D6915 0x004D6931 0x0065D863 0x0065D7BA). These five rows therefore take only the copy constructor's form; `__uninitialized_fill_n` equals the home without it, and the deleting destructors stay as at HEAD.

**EXPECTED_MOVES (1).**
- split_unknown to agree_std: 0x0074CD10.
Nothing gets worse.

**Rows without a respelt symbol.** All edited rows but 0x00799CD0 and 0x007AF940 (its object now defines the name that its self line and its caller already have) change text or copies only; their names stay (`logs/HAND.tsv`).

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_SH_HIDDENDUP_2, 19 rows stop emitting wrong copies of STL helpers and 11 homes get their self line, 1 tracker move
- Body: 19 rows. 0x00A74EA0 no longer holds short stand-ins of the three functions it calls. __copy, __copy_backward, fill_n and uninitialized_fill_n copies now equal their homes, so the homes' self lines can stand. No header edit. No order with other kits.
