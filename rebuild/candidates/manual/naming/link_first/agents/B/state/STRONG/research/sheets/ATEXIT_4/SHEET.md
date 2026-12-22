# ATEXIT_4: atexit thunks whose static needs a small header opt-in (6 pairs)
Nothing was compiled. 14 rows edited: 6 thunks, 6 initializers, 2 callers (letters only); 4 headers get a guarded, add-only declaration (texts in tables.tsv).
| thunk / initializer | datum | static | sources |
|---|---|---|---|
| 01228F14 / 0121A8B5 | 013B8B40 | private CTCInventory::ContextSensitivePreferredItems | Ego_d exact; Ego_r initializer; 00591B7F binds it |
| 01229990 / 0121EC80 | 013BAD18 | private NTCScriptedControl::CActionTalkBase::DefaultCameraTags | Ego_d exact; Ego_r initializer; 007167E0 fills it |
| 01229AB0 / 0121EE20 | 013BAD80 | private CTCShapeManager::RegisteredInstantiations, vector<CTCShapeManager*> | Ego_d exact; Ego_r initializer; constructor 00762090 pushes `this`, destructor 00762110 removes it |
| 0122AAB0 / 012243C0 | 013D2D1C | private CPhysicsMesh::SingleInstanceCollisionSet | Ego_d exact; Ego_r; 00A6CBB0 binds it |
| 0122AAF0 / 01224420 | 013D2D48 | protected CIPhysicsFacesSegmentBase::LastSearchIndex, CArray<long> | Ego_d exact; Ego_r; 00A86EA0 grows it |
| 0122A660 / 01223EF0 | 013C5A88 | anonymous GFontPixelLookupTable, CArray<unsigned char> | DESCRIPTIVE, landed name kept (descriptive_names.tsv has the line; no PDB name found) |
## Edits
- As ATEXIT_3: real static in the initializer, thunk = Option S thin row, self `_$E2`. All six thunks are the 17-byte test-and-free of an inline ~vector.
- CTCInventory.h declares the static already (line 205). Use the include prelude of 00591B7F, without its size pragmas.
- 00716B30, 00716DE0: DefaultCameraTags goes to the private part of the local class (1V -> 0V).
## Decisions
- CArray<long> derives from std::vector<long> in engine/CArray.h; an inline empty ~CArray gives the same thunk (inferred).
- The anonymous-namespace hash follows the file path: write the table symbol as the compiled object spells it (BUILD_NOTES, `?A0x hashes`). If the static-pair tools stop on it, ship the other five pairs and leave this one.
- The remaining binders with local models are listed in rows.tsv and stay as they are.
- CTCShapeManager rename, who does what: THIS sheet adds the header opt-in FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS and defines the static (0121EE20, 01229AB0); sheet FIND_SHAPE renames `g_ShapeManagers` in the two functions that use it (00762090, 00762110); VECOVF_PTR does not touch it. Land ATEXIT_4 first; if FIND_SHAPE goes first it carries the same opt-in text.

STATUS: READY TO TRY (compile the six initializers; `_$E1` equal and `_$E2` = 17 bytes)
