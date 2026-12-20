# LF5_PMESHOBJ_1: Two CPhysicsMeshObject Mesh forwarders define their PDB names instead of the shared Run@T stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_PMESHOBJ_1.tsv`, `logs/edits.patch`). Built at 0341fc64ff. Gated at 0341fc64ff: `KIT_LF5_PMESHOBJ_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A11750 `?GetNoHelperPoints@CPhysicsMeshObject@@QBEJABVCCharString@@@Z` (was `?Run_00a6c5a0@Sub@@QAEXXZ`), 0x00A11800 `?GetNoDummyObjects@CPhysicsMeshObject@@QBEJABVCCharString@@@Z` (was `?Run_00a6c5f0@Sub@@QAEXXZ`).

**Headers.** Guarded add-only declaration opt-ins: engine/CPhysicsMeshObject.h FABLE_RETAIL_CPHYSICSMESHOBJECT_GETNOHELPERS (GetNoHelperPoints / GetNoDummyObjects, public) and engine/CPhysicsMesh.h FABLE_RETAIL_CPHYSICSMESH_GETNOHELPERS (the landed callees 0x00A6C5A0 / 0x00A6C5F0, Ego_r 0x00B4D9B0 / 0x00B4D9F0 + FableWin). No layout change.

**Rows.** CPhysicsMeshObject::GetNoHelperPoints 0x00A11750 and GetNoDummyObjects 0x00A11800: `mov ecx,[ecx+4] ; jmp` to the same-named CPhysicsMesh method (landed 0x00A6C5A0 / 0x00A6C5F0 with those PDB spellings), written as `return Mesh->X(name);` with the include set of the landed sibling 0x00A11820. Both RELOCATION_MATCH.
**Names.** Ego_r's CPhysicsMeshObject run GetNoHelperPoints 0x00B7F1F0, GetHelperPointPositionStatic 0x00B7F200, GetNoDummyObjects 0x00B7F2A0, GetAllDummyObjectNames 0x00B7F2B0, GetAllHelperPointNames 0x00B7F2C0 lines up with retail 0x00A11750, 0x00A11760 (landed, P1), 0x00A11800, 0x00A11810, 0x00A11820 (landed, P1): the same gaps (0x10, 0xA0, 0x10, 0x10); the callees are the same-named CPhysicsMesh methods.
**Left.** 0x00A11810 CPhysicsMeshObject::GetAllDummyObjectNames (same evidence) needs its callee 0x00A6D090 CPhysicsMesh::GetAllDummyObjectNames respelt first (it defines a made-up CCharStringVector spelling on a local model); not in this kit.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (2).** both are group-1 collisions (C_strong, C_shared_spelling_head) on the made-up stand-in ?Run@T@@QAEXXZ: each stops defining it and defines its own PDB spelling; their callee bindings move from ?Run_<addr>@Sub@@QAEXXZ to the CPhysicsMesh PDB spellings the callee rows define (HAND_ADD, 2 lines).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00a11750 standin -> agree_pdb; 00a11800 standin -> agree_pdb; 00a6c5a0 split_fixable -> agree_pdb; 00a6c5f0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Two CPhysicsMeshObject Mesh forwarders define their PDB names instead of the shared Run@T stand-in, 2 rows, 4 tracker moves (LF3 kit LF5_PMESHOBJ_1)`
- Body: `Two CPhysicsMeshObject forwarders (helper-point and dummy-object counts) take their PDB names. Built at 0341fc64ff: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
