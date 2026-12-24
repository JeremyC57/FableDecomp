# C_CMHOMES_1: two functions that the compiler wrote are pick-any, as in retail

Account C kit (builder CB2): 2 rows, 1 shared header, no name. Built with `respell_batch.py prep / build` (identity lines in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 9794328cde. It needs no other open kit.

## 1. What changes, and why

**Problem.** 0x00A32960 (copy assignment of C3DMeshVolume) and 0x00A97850 (~CTriangleList) are functions that nobody wrote by hand: both PDBs flag them compgen=1. Retail holds such functions as pick-any copies. Our rows defined them as ordinary, strong functions.

**0x00A32960, C3DMeshVolume::operator=.** The body stands in the class now, in engine/C3DMeshVolume.h behind FABLE_RETAIL_C3DMESHVOLUME_ASSIGN (new, off by default). The row includes the header, its own models of CCharString and C3DMeshVolume are gone, and a file-local helper that nothing calls makes the compiler write the function. `HOME_CHANGE.tsv` has its line. The body stays written out, because the owner's rule on implicit forms names destructors and copy constructors only.
- PDB type records of C3DMeshVolume (Ego_r 0xAA6E, FableWin 0xA6D2): `operator=` attr=103 compgen=1 in both.
- All 140 rows that name the class, or stood in an older clash list of this function, were compiled at HEAD (605d3a0ba5 or later). 26 objects have a copy that is identical to the new home. One differs, 0x00A71910, see below.

**0x00A97850, N3DPrimitive::CTriangleList::~CTriangleList.** It falls under the owner's rule of 2026-12-19:
1. compgen=1 in both PDBs. Type record of N3DPrimitive::CTriangleList: `~CTriangleList` attr=107 compgen=1 in Ego_r (0xA2CC) and in FableWin (0x9F28).
2. In Fable.exe its body stores only the table of the base, 0x012354D0 CIVCountedPointeeBase.
3. The class declares no destructor, and the compiler's own has retail's 43 bytes and the same references.
4. It has the PDB spelling ??1CTriangleList@N3DPrimitive@@UAE@XZ (FableWin's function list; Ego_r has the class record only). Its only caller is 0x00A97830, slot 0 of the class table 0x0129DF7C.

The row's file has the class with its real members now, CArray<C3DTriangle2> and CArray<unsigned short>, on the shared headers. Its older model with `__declspec(novtable)` and made-up member names is gone. A file-local helper that nothing calls makes the compiler write the class table and the destructor. The table 0x0129DF7C is right in both slots (`vtgate2.py`), and the object has no copy that differs from a landed row.

0x00A90900, CDeviceIndependent::AddTriangleList, creates the class. It is not in the kit: it still declares the destructor and calls it from outside, which a link resolves with this home. It was tried first to make 0x00A97850 a thin row of it. That object has four copies that differ from their landed rows, all reached from AddTriangleList: ?_M_fill_insert of vector<unsigned short> (289 bytes, row 0x005149F0 269), ?_M_insert_overflow of vector<C3DTriangle2> (225, row 0x00A71550 279), ?_M_fill_insert of the same (292, row 0x00A96F00 311) and ?_M_insert_overflow of vector<CIVCountedPointer<CTriangleList>> (255, row 0x00A97BE0 245). They are the same at HEAD and are open work of 0x00A90900. The first is solved: with FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22, FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY and FABLE_RETAIL_STLP_FILL_FASTCALL it has the 269 bytes of its row, and 0x00A90900 still matches.

**One differing copy stays, unused: 0x00A71910.** Its object has the assignment 0x00A32960 with 33 bytes instead of 80: the counted pointer's assignment is called there and expanded in the home. Nothing in that object uses the copy. It is the copy of HEAD, unchanged, and the row is not in the kit. Proof in `DIFFCOPY_OK.txt` and `DIFFCOPY_REF.tsv`.

Cures tried for 0x00A71910 0x00A32960: (1) a larger inline budget: the row matches only at /d2inlT66 and below (sweep in its header), and there the counted pointer's assignment is not expanded; (2) the assignment only declared: the row still matches, but its used copy of swap 0x00A70490, which has 137 bytes for 174 already, becomes another wrong form of 112 bytes; (3) seven pragma settings at the end of the file: none keeps the row and changes the copy to 80 bytes. With `optimize("w", on)` and `optimize("a", on)` the swap gets its 174 bytes, but the row loses its match (174 for 110). So the swap stays open.

**The two helpers.** Each row has one small function in an unnamed namespace that nothing calls: `EmitC3DMeshVolumeAssign` in 0x00A32960 and `EmitTriangleListDestructor` in 0x00A97850. They are not retail's. A compiler-written function only appears in an object that uses it, so without the helper the object would be empty. For the destructor this is the form that the owner's rule of 2026-12-19 describes: "reproduces it as the implicit destructor (the class declares no destructor; an emission harness, as for the landed siblings ...)" (chunk_pool/EXTRA_RULES.md, line 1159), under the four conditions listed above. For 0x00A32960 the body itself is written out in the class, and the row is on the list of `home_change.py`; the coordinator of account C agreed to the helper there. Both carry a comment that says they are scaffolding.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in both.
- Copies that differ from their landed row: one, unused and the same as at HEAD: ?ReleaseData@?$CCountedPointer@VCContainmentVolume@@@@QAEXXZ in 0x00A32960 (53 bytes, row 0x00824390 also 53; pick-any; nothing in the object refers to it).
- Outside copies: 27 landed objects outside the kit define the assignment 0x00A32960. 26 are identical to the home, 1 is the unused copy of 0x00A71910 described above. No landed object outside the kit defines ~CTriangleList.
- Class table 0x0129DF7C in 0x00A97850: wrong at HEAD, right with the kit (`vtgate2.py`). No other table is in the two objects.
- Names against the PDBs' signatures (`pdb_sig_check.py`): both agree.
- Local classes (`local_models.py`): the tool asks to look at CTriangleList in 0x00A97850. The row described this class at HEAD already, with made-up members; now it has its real members and the shared CArray. No shared header describes it yet.
- The other rows that include engine/C3DMeshVolume.h read the same text as before.

**COMDAT selection.** 0x00A32960 and 0x00A97850 turn pick-any.

## 3. Checks

- Build: 2 rows proven, 0 lines left. Behaviour tests: 2 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: C3DMeshVolume's assignment and ~CTriangleList are pick-any, as the compiler wrote them
- Body: both PDBs flag 0x00A32960 and 0x00A97850 as compiler-generated. The assignment stands in the shared class now, and the class of ~CTriangleList declares no destructor, so the compiler writes it. No byte and no name changes.
