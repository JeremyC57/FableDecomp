# C_CTORBODY_1: nine empty default constructors are written out in the source

Account C link-first kit, 19 rows. 16 are edited. 3 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

Nine landed default constructors are empty in the source, but their classes declared none: the compiler wrote them. The rule for pick-any functions (EXTRA_RULES.md) asks for a written body in such a row. The owner's ruling R1 (docs/HANDOFF.md), which leaves the constructor to the compiler, covers only classes with an `Alloc` factory, and none of these nine classes has one. For three of them both PDBs even say that the source had a constructor.

The kit gives each class `X() { }`. No class table and no byte of code changes.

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
- **Tables.** No table changes. @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** The default constructors of definition classes that go back to the compiler's form under R1 are the work of other kits (C_DEFTAB_2F and a later one).

**Not checked.** The game was not run.

## Landing

- Queue subject: land: nine empty default constructors are written out in the source, 19 rows
- Body: 19 rows, 16 of them edited. CAFile, CPlane, CCompositeSurfaceInfo, two sound interfaces and four GameCODA voice classes get their empty default constructor in the shared header, behind a switch. The rows left it to the compiler, which only classes with an Alloc factory may do. No byte and no name changes.
