# LF21_CMESH_1: NUISystem::CMesh's getter and five setters take their PDB names from their retail vftable slots (142-147) and leave the shared ?Get@T / ?Set@T stand-ins and the GEN_B02 generated name

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_CMESH_1.tsv`, `logs/edits.patch`). Built at dddbfe3b8b. Gated at dddbfe3b8b: `KIT_LF21_CMESH_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x00550B90 `?SetMeshIndex@CMesh@NUISystem@@UAEXK@Z` (was `?Set@T@@QAEXH@Z`), 0x00550BA0 `?SetHeight@CMesh@NUISystem@@UAEXK@Z` (was `?Set@T@@QAEXH@Z`), 0x00550BB0 `?SetWidth@CMesh@NUISystem@@UAEXK@Z` (was `?Set@T@@QAEXH@Z`), 0x00550BC0 `?SetAnimationIndex@CMesh@NUISystem@@UAEXK@Z` (was `?Set@T@@QAEXH@Z`), 0x00550BD0 `?SetMeshType@CMesh@NUISystem@@UAEXW4EEngineGraphicType@@@Z` (was `?Set@T@@QAEXH@Z`), 0x00550B80 `?GetMeshIndex@CMesh@NUISystem@@UAEKXZ` (was `?NUISystem_CMesh_GetIntMember_00550b80@T@@QAEHXZ`).

**Headers.** none. Member definitions over the shared engine/NUISystem_CMesh.h (slots 142..148 declared there).

**Source.** GEN3 vftable_slot route (main 2026-12-21): retail CMesh vftable 0x01249F9C slots 142..147 matched to both PDBs' CMesh vftables. 0x00550B80 (slot 142 GetMeshIndex) is in GEN_B02 (GEN1.txt) and joins after it lands (its generated line becomes a replace).
**Rows.** All five grade MATCH (try at HEAD). Each body is `mov eax,[esp+4] ; mov [ecx+off],eax ; ret 4` with the header's member offset.
**Home changes:** none. **Header changes:** none.
**0x00550B80** joins after GEN_B02 landed (census refresh 35, 56dee04e95): proven PDB name replaces the generated stand-in; descriptive_names delete line (was: the generated symbol); predicted move generated_linkonly->agree_pdb.

**Link items cleared (6).** group 1 collision definer removed: ?Set@T@@QAEXH@Z loses 0x00550B90..0x00550BD0 (5 addresses). 0x00550B80 leaves its generated link-only name for the PDB one.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00550b80 generated_linkonly -> agree_pdb; 00550b90 standin -> agree_pdb; 00550ba0 standin -> agree_pdb; 00550bb0 standin -> agree_pdb; 00550bc0 standin -> agree_pdb; 00550bd0 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NUISystem::CMesh's getter and five setters take their PDB names from their retail vftable slots (142-147) and leave the shared ?Get@T / ?Set@T stand-ins and the GEN_B02 generated name, 6 rows, 6 tracker moves (LF3 kit LF21_CMESH_1)`
- Body: `Five UI mesh setters (mesh index, height, width, animation index, mesh type) take their real names from the game's own virtual table. Built at dddbfe3b8b: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
