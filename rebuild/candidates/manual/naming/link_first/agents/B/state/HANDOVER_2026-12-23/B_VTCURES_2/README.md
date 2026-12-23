# B_VTCURES_2: four deleting destructors in slot 0 of particle and stock item class tables get their names

Account B link-first kit (B7). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_VTCURES_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Four landed deleting destructors have private names, so the class tables that B_VTCURES_1 has made right cannot name them, and a link takes the constructors' own copies.

**Form.** Each row becomes a thin row (Option S) of the constructor whose object emits it. The compiler generates all four.

| Row | Name now | Slot of | Source |
|---|---|---|---|
| 0x00B05AD0 | deleting destructor of `NParticleEngine::CPSCRenderMesh`, in 0x00B012E0 | 0 | Ego_d.pdb (one PDB) |
| 0x00B1FFA0 | deleting destructor of `NParticleEngine::CPSCDecalRenderer`, in 0x00B1DFD0 | 0 | Ego_r.pdb (one PDB) |
| 0x00AFE5A0 | deleting destructor of `NParticleEngine::CPSCRenderSprite`, in 0x00AFB7C0 | 0 | Ego_d.pdb (one PDB) |
| 0x004DE431 | deleting destructor of `CTCStockItem`, in 0x004DC737 | 0 | Ego_d.pdb (one PDB) |

Only tables refer to these four. The other PDBs list the vector form (`??_E`) of the same class. The destructors they call are landed under their PDB names.

**Home changes, strong -> pick-any.** All four, now the compiler's own functions. Homes: 0x00B05AD0, 0x00B1FFA0, 0x00AFE5A0, 0x004DE431 (4).

**Copies.** `logs/ALLCOPIES.txt`. The objects are those of the constructors 0x00B012E0, 0x00B1DFD0, 0x00AFB7C0 and 0x004DC737, as landed: the copies of the CEnginePrimitiveHandle constructor (0x0041BE50, 0x005BB9E4) and destructor (0x0041C4A0) and of 0x00AF8D50 in them stand there already, beside strong homes. Lines "selection 1 2 DIFF" alone are copies with the same bytes. __OUTSIDE__

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The rows' landed tests, unchanged. None includes its row.

## Landing

- Queue subject: land: B_VTCURES_2, four deleting destructors of particle and stock item classes are emitted by their constructors' files under their PDB names
- Body: 4 thin rows, no header edit. After B_VTCURES_1.
