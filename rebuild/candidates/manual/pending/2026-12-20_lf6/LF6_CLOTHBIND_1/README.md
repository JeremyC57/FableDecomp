# LF6_CLOTHBIND_1: C3DPrimitive2::GetUsedBones calls C3DClothPrimitive::GetUsedBones under its PDB spelling on the shared header

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CLOTHBIND_1.tsv`, `logs/edits.patch`). Built at 9455807334. Gated at 9455807334: `KIT_LF6_CLOTHBIND_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00AC3AE0 `?GetUsedBones@C3DClothPrimitive@@QBEXAAV?$CArray@_N@@@Z` (was `?`).

**Headers.** None changed. The row defines LF5_CLOTHBONES_1's guarded opt-in FABLE_RETAIL_C3DCLOTHPRIMITIVE_GETUSEDBONES (engine/C3DClothPrimitive.h, declaration only) and includes engine/CArray.h for its parameter type.

**Lead** (coordinator, from LF5_CLOTHBONES_1): 0x00A8FCF0 bound the made-up ?GetUsedBones@C3DClothPrimitive@@QAEXAAUCBoolArray@@@Z (local class model, non-const, CBoolArray view) at 0x00AC3AE0, whose row now defines its PDB name.
**Edit.** The local C3DClothPrimitive model is replaced by engine/C3DClothPrimitive.h (the cloth array's element pointer now names the shared class); the call passes the local CBoolArray view as CArray<bool>& (same reference). OBJEQ_RENAME PASS (1 map line, 4 sections, 5 symbols): the object differs only in that relocation name.
**Self.** 0x00A8FCF0 keeps its CBoolArray self spelling and the 0x00A8EF50 callee spelling (out of this lead's scope).
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 2); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 0 expected 0.

**Link items cleared (1).** group 3 / 2: the made-up spelling ?GetUsedBones@C3DClothPrimitive@@QAEXAAUCBoolArray@@@Z leaves; 0x00A8FCF0 binds the PDB spelling 0x00AC3AE0 defines (LF5_CLOTHBONES_1's left split split_fixable closes).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 1 lines (LEFT.tsv).

## Landing
- Queue subject: `land: C3DPrimitive2::GetUsedBones calls C3DClothPrimitive::GetUsedBones under its PDB spelling on the shared header, 1 rows, 0 tracker moves (LF6 kit LF6_CLOTHBIND_1)`
- Body: `Link-first: after LF5_CLOTHBONES_1 gave 0x00AC3AE0 its PDB name, C3DPrimitive2::GetUsedBones 0x00A8FCF0 still called it under a made-up local-model spelling. It now calls the shared header's declaration; the object differs only in that relocation name. Built at 9455807334: 0 moves expected (none).`
