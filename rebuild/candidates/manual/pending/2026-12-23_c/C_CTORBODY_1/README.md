# C_CTORBODY_1: nine empty default constructors are written out in the source

Account C link-first kit, 34 rows. 16 are edited. 3 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. 15 of the rows (0x004192B0 0x00AAB9A0 0x00AAC4F0 0x00AAC580 0x00AACEA0 0x00AACF70 0x00AAD0D0 0x00C3E4B0 0x00C3F640 0x00C564E0 0x00C56830 0x00C56850 0x00C568C0 0x00C568E0 0x00C596C0) are not edited: they include a file that is.

## Why

Nine landed default constructors are empty in the source, but their classes declared none: the compiler wrote them. The rule for pick-any functions (EXTRA_RULES.md) asks for a written body in such a row. The owner's ruling R1 (docs/HANDOFF.md), which leaves the constructor to the compiler, covers only classes with an `Alloc` factory, and none of these nine classes has one. For three of them both PDBs even say that the source had a constructor.

The kit gives each class `X() { }`. No class table and no byte of code changes. No wrong class table is corrected here: the tables that the rows write were right at HEAD and stay as they are.

## The nine constructors

| Row | Class | Written in | What the records say |
|---|---|---|---|
| 0x00415C10 | `CAFile` | engine/CAFile.h | Ego_r.pdb and FableWin.pdb: written, not compiler-generated |
| 0x0063EC80 | `CPlane` | engine/CPlane.h (was there) | Ego_r.pdb and FableWin.pdb: written, not compiler-generated |
| 0x00BED440 | `CCompositeSurfaceInfo` | engine/CCompositeSurfaceInfo.h | Ego_r.pdb and FableWin.pdb: written, not compiler-generated |
| 0x00AAB980 | `CASoundEmitter` | engine/CASoundEmitter.h | no record in the PDBs of the game |
| 0x00AACF40 | `CASoundReceiver` | engine/CSoundReceiverLH.h | no record in the PDBs of the game |
| 0x00C3F600 | `CSalSwVoice` | engine/CSalSwVoice.h | no record in the PDBs of the game; library: compiler-generated |
| 0x00C564C0 | `CSalOpenAL3DVoice` | engine/CSalOpenAL3DVoice.h | no record in the PDBs of the game; library: compiler-generated |
| 0x00C56810 | `CSalOpenAL2DVoice` | engine/CSalOpenAL2DVoice.h | no record in the PDBs of the game; library: compiler-generated |
| 0x00C596A0 | `CSalVoice` | engine/CSalVoice.h | no record in the PDBs of the game; library: compiler-generated |

**About the four voice classes.** The type records of the GameCODA library (CODAApiDbg.lib, read by account C) flag both constructors of each class as compiler-generated: `CSalSwVoice` in 4 objects, `CSalOpenAL3DVoice` in 3, `CSalOpenAL2DVoice` in 3 and `CSalVoice` in 56. That record alone is no proof that the project may leave a constructor to the compiler; the owner has to say so by name, and has not been asked. Account A agreed to the written body for all six classes without a PDB record (log, 2026-12-26 02:25 UTC). Both forms give the same object.

**The object files are the same.** Every row was compiled at HEAD and in the new form at the same path and compared section by section: code, relocations, class tables and unwind data are equal in all sixteen. Two kinds of difference are left, and neither is code: the name that the compiler gives to an unnamed namespace, in 0x00415C10 and 0x0063EC80, and the symbol number in `.sxdata` in the six rows of the voice classes 0x00C3F600, 0x00C3F760, 0x00C564C0, 0x00C56860, 0x00C56810 and 0x00C56CD0.

**The order of the functions in the object changes in 22 rows.** The compiler writes an undeclared constructor, and right after it the deleting destructor that its class table needs, where the constructor is first used. With a written constructor the deleting destructor comes later, after the functions that use the constructor; in the file of 0x00AAC530 the constructor and the two copies of `C3DVector` change places as well. Writing the body inside or outside the class makes no difference to this, and nothing else was found that keeps the old order. Only the order moves: the contents of every section are equal (compared at the same path, before and after).

- 11 rows of the kit: 0x00415C10, 0x00AAB980, 0x00AAC530, 0x00AACF40, 0x00AAD020, 0x00BECBA0, 0x00BED440, 0x00C3F600, 0x00C3F760, 0x00C596A0 and 0x00C59BA0; and the unwind row 0x01215220.
- Ten landed thin rows that the kit does not edit; they include one of these files: 0x004192B0 (0x00415C10), 0x00AAB9A0, 0x00AAC4F0, 0x00AAC580 and 0x00AACEA0 (0x00AAC530), 0x00AACF70 and 0x00AAD0D0 (0x00AAD020), 0x00C3E4B0 and 0x00C596C0 (0x00C59BA0) and 0x00C3F640 (0x00C3F760). In 0x00C3F640 the symbol number in `.sxdata` differs too, as in its file.

LEAFEQ.tsv has a line for each of these 22 rows: the own function under its unchanged name, equal to HEAD's.

**The seven units.** A constructor row that includes the unit of another function gets its constructor from there; the switch stands in that unit: 0x00AAC530 (for 0x00AAB980), 0x00AAD020 (0x00AACF40), 0x00BECBA0 (0x00BED440), 0x00C3F760 (0x00C3F600), 0x00C56860 (0x00C564C0), 0x00C56CD0 (0x00C56810) and 0x00C59BA0 (0x00C596A0).

**0x0063EC80 stands on engine/CPlane.h now.** It had a class `CPlane` of its own, and with it local models of `C2DBoxI` and `CWorldMap` that it did not use. The header has the empty constructor behind `FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22` already.

## Names

No name changes.

## Headers

Eight shared headers get one opt-in switch each, off by default: `FABLE_RETAIL_CAFILE_INLINE_CTOR`, `FABLE_RETAIL_CCOMPOSITESURFACEINFO_INLINE_CTOR`, `FABLE_RETAIL_CASOUNDEMITTER_INLINE_CTOR`, `FABLE_RETAIL_CASOUNDRECEIVER_INLINE_CTOR`, `FABLE_RETAIL_CSALSWVOICE_INLINE_CTOR`, `FABLE_RETAIL_CSALOPENAL3DVOICE_INLINE_CTOR`, `FABLE_RETAIL_CSALOPENAL2DVOICE_INLINE_CTOR` and `FABLE_RETAIL_CSALVOICE_INLINE_CTOR`. engine/CPlane.h is not edited.

## Compiler flags

No flags change.

## Callers

No callee changes its name.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00AAB980 of 0x00AAC530
- 0x00AACF40 of 0x00AAD020
- 0x00BED440 of 0x00BECBA0
- 0x00C3F600 of 0x00C3F760
- 0x00C564C0 of 0x00C56860
- 0x00C56810 of 0x00C56CD0
- 0x00C596A0 of 0x00C59BA0

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** No table changes. 33 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 unused copies differ from their home. It names one used copy that differs, in four rows of one file; it stands at HEAD too and is explained below.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 34 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 3622 landed rows outside the kit include one of the 8 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 16 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 34 rows proved.

**One copy that differs, as at HEAD.** In four rows, 0x00C3F600, 0x00C3F640, 0x00C3F760 and 0x01215220 (one file, 0x00C3F760), the check of used copies names `??_GCSalSw2DVoice@@UAEPAXI@Z`. It is the scalar deleting destructor that VC7.1 writes beside a class table; Fable.exe has the vector form at this place, `??_ECSalSw2DVoice@@UAEPAXI@Z` 0x00C3F6B0, in the row of its own. The class table of the object refers to the vector form by a weak name whose stand-in is the scalar one, so the linker takes 0x00C3F6B0 and the copy is left without a user. Name, bytes and references of the copy are the same as at HEAD; this kit does not touch the class.

**Open work.** The default constructors of definition classes that go back to the compiler's form under R1 are the work of other kits: C_DEFTAB_2F has landed, C_ALIGN_1 too, C_R1CTOR_1 comes later.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C a989040468; stage sha f6cc5f0ddd6d5c2108a71c301ee35ef9406fcef2.

## Landing

- Queue subject: land: nine empty default constructors are written out in the source, 34 rows
- Body: 34 rows, 16 of them edited. CAFile, CPlane, CCompositeSurfaceInfo, two sound interfaces and four GameCODA voice classes get their empty default constructor in the shared header, behind a switch. The rows left it to the compiler, which only classes with an Alloc factory may do. No byte and no name changes.
