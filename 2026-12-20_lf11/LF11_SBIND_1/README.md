# LF11_SBIND_1: CScriptBase::AddEntityScriptBinding's local count-block model retires onto the shared CCountedPointer header, so it stores DeleteData<CEntityScriptBindingBase> under its PDB spelling

LF11 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF11_SBIND_1.tsv`, `logs/edits.patch`). Built at e3b693e683. Gated at e3b693e683: `KIT_LF11_SBIND_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00CB8D30 `?DeleteData@?$CCountedPointer@VCEntityScriptBindingBase@@@@SIXPAX@Z` (was `?`).

**Headers.** None changed. The row includes engine/CCountedPointer.h with no opt-in (the default (T*) constructor).

**Lead** (LF6 hand-back): 0x00CB8230 kept a local CCountedPointer / SCountBlock model. Its deleter was a made-up member function, ?DeleteData@CEntityScriptBindingBase@@QAEXXZ, which no landed object defines (group 2: the census pair names 0x00CB8D30).
**Edit.** The local SCountBlock / CCountedPointer templates and the made-up member declaration go, and the row includes engine/CCountedPointer.h. The leaf stays RELOCATION_MATCH (189 bytes, the HEAD grade), and its count-block store now names DeleteData's PDB spelling.
**Object.** The local ??0?$SCountBlock@VCEntityScriptBindingBase@@@@... helper leaves, and the header's ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z and an EQ pick-any copy of DeleteData (0x00CB8D30, 8 bytes) come in. The (T*) constructor copy ??0?$CCountedPointer@VCEntityScriptBindingBase@@@@QAE@PAVCEntityScriptBindingBase@@@Z changes from the local model's 62 bytes to the header body's 78. It has no retail address, because retail inlines it.
**Left.** The vector push_back call 0x00CBD310 keeps its local spelling ?push_back@CBindingVector@@QAEXABUSBindingEntry@@@Z. That address is one body that several element types share: C3DAnimFile::AddNamedChunk 0x00CBD670 binds it as CNamedChunkVector::push_back, and the row is landed as CScriptThingVector::push_back. It stays split_unknown.
**Tests.** The row keeps its HEAD test (a standalone host model).
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 1, NOADDR 7); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x00CB8230; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2: the made-up, unresolved ?DeleteData@CEntityScriptBindingBase@@QAEXXZ leaves; 0x00CB8230 binds the PDB spelling the row 0x00CB8D30 defines.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00cb8d30 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CScriptBase::AddEntityScriptBinding's local count-block model retires onto the shared CCountedPointer header, so it stores DeleteData<CEntityScriptBindingBase> under its PDB spelling, 1 rows, 1 tracker moves (LF11 kit LF11_SBIND_1)`
- Body: `Link-first (LF6 hand-back): CScriptBase::AddEntityScriptBinding 0x00CB8230 modelled CCountedPointer<CEntityScriptBindingBase> locally and stored its deleter 0x00CB8D30 under a made-up member spelling. It now uses engine/CCountedPointer.h and binds DeleteData's PDB spelling. Built at e3b693e683: 1 moves expected (split_fixable -> agree_pdb).`
