TITLE='nine empty default constructors are written out in the source'
WHY='''Nine landed default constructors are empty in the source, but their classes declared none: the compiler wrote them. The rule for pick-any functions (EXTRA_RULES.md) asks for a written body in such a row. The owner's ruling R1 (docs/HANDOFF.md), which leaves the constructor to the compiler, covers only classes with an `Alloc` factory, and none of these nine classes has one. For three of them both PDBs even say that the source had a constructor.

The kit gives each class `X() { }`. No class table and no byte of code changes.'''
ITEMS=['''## The nine constructors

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

**About the four voice classes.** The type records of the GameCODA library (CODAApiDbg.lib, read by account C) flag both constructors of each class as compiler-generated: `CSalSwVoice` in 4 objects, `CSalOpenAL3DVoice` in 3, `CSalOpenAL2DVoice` in 3 and `CSalVoice` in 56. That record alone is no proof that the project may leave a constructor to the compiler; the owner has to say so by name, and has not been asked. Account A agreed to the written body for all six classes without a PDB record (log, 2026-12-26 02:25 UTC). Both forms give the same object.''',
'''**The object files are the same.** Every row was compiled at HEAD and in the new form at the same path and compared section by section: code, relocations, class tables and unwind data are equal in all sixteen. Two kinds of difference are left, and neither is code: the name that the compiler gives to an unnamed namespace, in 0x00415C10 and 0x0063EC80, and the symbol number in `.sxdata` in the six rows of the voice classes 0x00C3F600, 0x00C3F760, 0x00C564C0, 0x00C56860, 0x00C56810 and 0x00C56CD0.''',
'''**The seven units.** A constructor row that includes the unit of another function gets its constructor from there; the switch stands in that unit: 0x00AAC530 (for 0x00AAB980), 0x00AAD020 (0x00AACF40), 0x00BECBA0 (0x00BED440), 0x00C3F760 (0x00C3F600), 0x00C56860 (0x00C564C0), 0x00C56CD0 (0x00C56810) and 0x00C59BA0 (0x00C596A0).''',
'''**0x0063EC80 stands on engine/CPlane.h now.** It had a class `CPlane` of its own, and with it local models of `C2DBoxI` and `CWorldMap` that it did not use. The header has the empty constructor behind `FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22` already.''']
OUTTEXT=''
NAMETEXT='''No name changes.'''
HDRTEXT='''Eight shared headers get one opt-in switch each, off by default: `FABLE_RETAIL_CAFILE_INLINE_CTOR`, `FABLE_RETAIL_CCOMPOSITESURFACEINFO_INLINE_CTOR`, `FABLE_RETAIL_CASOUNDEMITTER_INLINE_CTOR`, `FABLE_RETAIL_CASOUNDRECEIVER_INLINE_CTOR`, `FABLE_RETAIL_CSALSWVOICE_INLINE_CTOR`, `FABLE_RETAIL_CSALOPENAL3DVOICE_INLINE_CTOR`, `FABLE_RETAIL_CSALOPENAL2DVOICE_INLINE_CTOR` and `FABLE_RETAIL_CSALVOICE_INLINE_CTOR`. engine/CPlane.h is not edited.'''
FLAGTEXT='''No flags change.'''
CALLERS='''No callee changes its name.'''
OPEN='''The default constructors of definition classes that go back to the compiler's form under R1 are the work of other kits: C_DEFTAB_2F has landed, C_ALIGN_1 waits for its landing, C_R1CTOR_1 comes later.'''
SUBJECT='nine empty default constructors are written out in the source'
BODY='CAFile, CPlane, CCompositeSurfaceInfo, two sound interfaces and four GameCODA voice classes get their empty default constructor in the shared header, behind a switch. The rows left it to the compiler, which only classes with an Alloc factory may do. No byte and no name changes.'
MORE=[]
TN={}
LEN={}
