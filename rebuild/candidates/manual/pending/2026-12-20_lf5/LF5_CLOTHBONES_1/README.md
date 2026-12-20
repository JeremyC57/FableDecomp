# LF5_CLOTHBONES_1: C3DClothPrimitive::GetUsedBones defines its PDB name instead of the shared Run@T stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_CLOTHBONES_1.tsv`, `logs/edits.patch`). Built at 3600766b02. Gated at 3600766b02: `KIT_LF5_CLOTHBONES_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00AC3AE0 `?GetUsedBones@C3DClothPrimitive@@QBEXAAV?$CArray@_N@@@Z` (was `?Run_00ae15d0@Sub@@QAEXXZ`).

**Headers.** Guarded add-only declaration opt-ins: engine/C3DClothPrimitive.h FABLE_RETAIL_C3DCLOTHPRIMITIVE_GETUSEDBONES and engine/CParticleProgram.h FABLE_RETAIL_CPARTICLEPROGRAM_GETUSEDBONES_PUBLIC (the landed callee 0x00AE15D0, Ego_r 0x00BED880 + FableWin 0x03337180). No layout change.

**Row.** C3DClothPrimitive::GetUsedBones 0x00AC3AE0: `mov ecx,[ecx+4] ; jmp` to CParticleProgram::GetUsedBones (landed 0x00AE15D0, that PDB spelling), written as `ParticleProgram->GetUsedBones(used);` with the include set of the landed sibling 0x00AC3AF0 (RemapBoneIndices). RELOCATION_MATCH.
**Left split (MOVES_ADD).** 0x00AC3AE0 goes split_unknown -> split_fixable, not agree: the landed caller 0x00A8FCF0 binds it with the made-up ?GetUsedBones@C3DClothPrimitive@@QAEXAAUCBoolArray@@@Z (a local CBoolArray model); respelling that binder is binding-lane work (LF6). The manifest name Forward_GetUsedBones_via0x4_00AC3AE0 is relabelled (RELABEL).
**Name.** Ego_r's C3DClothPrimitive run GetUsedBones 0x00C4B600, RemapBoneIndices 0x00C4B610, SaveBinary 0x00C4B620, ~C3DClothPrimitive 0x00C4B6A0 lines up with retail 0x00AC3AE0, 0x00AC3AF0, 0x00AC3B00, 0x00AC3B80 (same gaps 0x10, 0x10, 0x80).
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (1).** a group-1 collision (C_strong, C_shared_spelling_head) on the made-up stand-in ?Run@T@@QAEXXZ: it stops defining it and defines its PDB spelling; its callee binding moves from ?Run_00ae15d0@Sub@@QAEXXZ to the PDB spelling the callee row defines (HAND_ADD, 1 line).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00ae15d0 split_fixable -> agree_pdb; 00ac3ae0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: C3DClothPrimitive::GetUsedBones defines its PDB name instead of the shared Run@T stand-in, 1 rows, 2 tracker moves (LF3 kit LF5_CLOTHBONES_1)`
- Body: `The cloth primitive's used-bones forwarder takes its PDB name. Built at 3600766b02: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
