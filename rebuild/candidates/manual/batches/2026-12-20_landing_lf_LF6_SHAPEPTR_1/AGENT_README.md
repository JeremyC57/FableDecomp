# LF6_SHAPEPTR_1: CTCShapeManager::InitialiseFrom's local count-block model retires onto the shared CCountedPointer header, so it binds DeleteData and AddNewShape under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_SHAPEPTR_1.tsv`, `logs/edits.patch`). Built at cbd8d6bd1b. Gated at cbd8d6bd1b: `KIT_LF6_SHAPEPTR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00763A10 `?DeleteData@?$CCountedPointer@VCShape@NShape@@@@SIXPAX@Z` (was `?`).

**Headers.** None changed. The row includes engine/CCountedPointer.h with the existing opt-ins FABLE_RETAIL_CCOUNTEDPOINTER (the raw-pointer constructor tests the stored member), _DELETEDATA_DECL_ONLY, _COPY_DECL_ONLY and _DTOR_DECL_ONLY (as the local model declared them).

**Was.** 0x00762AB0 modelled CCountedPointer<NShape::CShape> as a local CShapePointer with a local CCPPointerInfo whose constructor stored the made-up ?Destroy_00763a10@@YIXPAX@Z, which no landed object defines. AddNewShape took the local struct, so it was spelt ?AddNewShape@CTCShapeManager@@QAEXUCShapePointer@@@Z.
**Edit.** Both local classes and the made-up declaration go. CShapePointer is now a typedef of the header's CCountedPointer<NShape::CShape>. The leaf stays RELOCATION_MATCH (230 bytes, the HEAD grade); its relocations now name DeleteData and AddNewShape under their PDB spellings (KIT binder line, HAND callee pair, LEAFEQ).
**Object.** The local ??0CCPPointerInfo@@QAE@PAX@Z and ??0CShapePointer@@QAE@PAVCShape@NShape@@@Z helpers leave. The header's ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z and ??0?$CCountedPointer@VCShape@NShape@@@@QAE@PAVCShape@NShape@@@Z come in. Neither has a self row: the constructor's FableWin name has no retail address, since retail inlines it. The two NEQ_AMBIG ~CShape pick-any copies (0x00761BD0 / 0x00765050) are the same at HEAD and are unchanged.
**Left.** 0x00762580 keeps 0x00762E10's ?AddNewShape@CTCShapeManager@@QAEXUCShapePointer@@@Z, from that row's own local model; it stays split_fixable.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 7); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x00762AB0; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2 / 3: the made-up, unresolved ?Destroy_00763a10@@YIXPAX@Z leaves, and 0x00762AB0 binds the PDB spellings that the rows 0x00763A10 (DeleteData) and 0x00762580 (AddNewShape) define.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00763a10 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCShapeManager::InitialiseFrom's local count-block model retires onto the shared CCountedPointer header, so it binds DeleteData and AddNewShape under their PDB spellings, 1 rows, 1 tracker moves (LF6 kit LF6_SHAPEPTR_1)`
- Body: `Link-first: CTCShapeManager::InitialiseFrom 0x00762AB0 had a local count-block model of CCountedPointer<NShape::CShape>, so it named the deleter 0x00763A10 by a made-up spelling and AddNewShape 0x00762580 by its local type. It now uses engine/CCountedPointer.h, and both bind their PDB spellings. Built at cbd8d6bd1b: 1 moves expected (split_fixable -> agree_pdb).`
