# B_CALLTARGETS_1: rows that called a function by the name of another address, or were called by one, take the real names

Account B link-first kit (B7), from sheets CALL_TARGETS_1, EXPLOSION_2 and CARRAYUSHORT_COPY. Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CALLTARGETS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 1b6a05c27c. Gated at bfafb86bb4.

**Problem.** Retail's call goes to one address, the landed row spells the name of another, or a stand-in. The bytes match, but a link binds the wrong function.

**Wrong targets (read in Fable.exe again).**

| Row | HEAD's name | Its home | Retail's target | Kit |
|---|---|---|---|---|
| 0x0058301A (two places) | `~CCountedPointer<CAction>` | 0x00429B72, 5 bytes | 0x00429160 | `ReleaseData`, declared only |
| 0x00715A70 | vftable of `CIntelligentPointer<CThing>` | 0x01238C6C | 0x01237F1C | the member is `CIntelligentPointer<const CThing>` |
| 0x0074B770 | the non-const `LowerBound` | 0x0040F020 | 0x004365B0 | the const one, through a `const_cast` in the row |
| 0x00918150 | `~CCharString` | 0x0099EAE0 | 0x0099A2E0 | `~CBaseClass` |
| 0x009438F0 | `vector<CThing*>::push_back` | 0x00436C80 | 0x0074FAE0 | `vector<CThingObject*>::push_back` |
| 0x0056CB40 | `CAnimationEntry(const CAnimationEntry&)` | another class | 0x004B73A0 | `CQuestManager::CBoast(const CBoast&)` |
| 0x004DCE57 | `CComponentContainer(long)` | another class | 0x007F5370 | `CTCSoundAtmosphere(CThing&)` |
| 0x0080EB40, 0x0080EBE0 | `_M_insert_overflow` of a vector without an allocator argument | no home | 0x00436AC0 | the shared STLport vector |
| 0x00A5E830 | `SVector::operator=` | no home | 0x00A5E4D0 | `vector<CVertexStreamFormat::CDataElement>::operator=` |
| 0x00F3F960, 0x00F3FAA0 | copy constructors of `CArray` and a stand-in | no home | 0x00A87090 | `vector<unsigned short>` copy constructor |

The other rows are homes and callers of these: 0x004DF1CC, 0x0074FAE0, 0x0074F900 (text only), 0x00938DB0, 0x00A5E4D0, 0x00A5DDE0, 0x0080C590, 0x0080D750, 0x0080E530, 0x0080E5D0. 0x004DCE88 and 0x007F50B0 come in for the class table (below).

**Wrong behaviour cured.** 0x00938DB0 and 0x009438F0 each held a 23-byte stand-in body of `push_back`: when the vector is full the new seat is lost; retail 0x0074FAE0 has 50 bytes and grows. At HEAD 0x00938DB0 emits it under the home's real name, so a link could take it. Now both include the shared STLport body, visible but out of line. That is also why they match: VC7.1 sees that the element's address does not escape.

**0x004DCE57 is a thin row of 0x004DCE88 (Option S).** The deleting destructor 0x004DCE88 has the class with this constructor inline and emits a copy of it. With its right name the row would have been a second, strong definition of that constructor. Now both objects hold the same 24 bytes.
Both also emit the class table, so the table had to be right: 0x004DCE88 declares the overrides of slots 6, 8 and 9 and the new slot 28 (GetGain), with their names from Ego_r.pdb and FableWin.pdb; its code is unchanged. Slot 6 is 0x007F50B0, landed as `vfunc_6`. It takes its own name `OnInitialActivate` and becomes virtual (both PDBs); its code is unchanged too.

**0x00918150 becomes compiler-generated.** The four conditions: (1) `~CAIStateGroup_Gaze` has the compiler-generated flag in all three PDBs; (2) the retail body stores no vftable: ~CIntelligentPointer (+0x14), ~CCharString (+0x0C), tail jump to ~CBaseClass; (3) it matches; (4) `??1CAIStateGroup_Gaze@@UAE@XZ` is the FableWin.pdb spelling (one PDB). One never-called function in an unnamed namespace makes the object emit it (marked as scaffolding).
Its three callers, the deleting destructors 0x00918F30, 0x00918F70 and 0x00918F90, keep their private names for it; not in this kit. That is why the address reads split_fixable after the kit and not agree_pdb (split_unknown at HEAD, under a stand-in).

**Headers.** No header edit. Local models gone: the vectors of 0x0080EB40, 0x0080EBE0, 0x0080C590, 0x0074FAE0, 0x0074F900, 0x00A5E4D0, 0x00F3FAA0, 0x00938DB0 and 0x009438F0; the intelligent pointer of 0x0080EBE0; the vertex stream classes of 0x00A5E830. 0x00A5DDE0 and 0x00A5E4D0 use engine/CVertexStreamFormat.h, 0x00F3FAA0 uses engine/CArray.h.
0x00A5E830 and 0x00F3FAA0 lose a `// Flags: /Gr` line that the catalog never had; they match without it.
New local classes, because no shared header defines them: CIsFirstElementEqualTo (0x0080D750), and the functors of the explosion file in 0x0080C590: CApplyAdditionalExplosiveImpulseIfInsideSmearedLine and CThingFilter_IsThrownByExplosion (file-local in Ego_r.pdb). The ring functor and CGetThingFromIntelligentPointer there are the shared ones.

**Copies.** `logs/ALLCOPIES.txt` lists the pick-any copies of landed homes that the kit adds or changes; the list below comes from one.py's NEQ lines of every kit row. These copies differ from the retail body of their home. All are pick-any and have the same size as at HEAD; none is new:
- 0x00F3F960, called by its own code: `__uninitialized_fill_n` of `CArray<unsigned short>` (42 bytes, home 0x00F3B7D0 122 bytes) and `__uninitialized_copy` (46 bytes, home 0x00F3B760 110 bytes). In the first only the callee's name is corrected.
- 0x00715A70, called by its own code: `CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, ...>` (725 bytes, home 0x007197C0 570 bytes). Not called: the `C2DBoxI(const C2DCoordI&, long)` constructor (45 bytes, home 0x00434740 44 bytes).
- 0x0058301A, called by its own code: `CCountedPointer<NUISystem::CAction>::DeleteData` (8 bytes, home 0x00429F43), its constructor from a pointer (65 bytes, home 0x0042AA29 62 bytes), `list<CActionParam*>::insert` (38 bytes, home 0x0042AADC 37 bytes) and `list<CEditBox*>::insert` (38 bytes, home 0x005931B5). Not called: placement `operator new` (8 bytes, home 0x00405C10 5 bytes) and the `_List_iterator_base` constructor (14 bytes, home 0x0041C780 11 bytes).
- 0x00938DB0 and 0x009438F0, not called: `CIntelligentPointer<CThing>::GetPItem` (5 bytes, home 0x00A01B50 54 bytes).

Step 6b also finds three landed objects outside the kit with a differing copy of `??1CAIStateGroup_Gaze@@UAE@XZ` (12 bytes, home 0x00918150): 0x00918230, 0x009182D0 and 0x00927C00, unreferenced and as at HEAD (`DIFFCOPY_OK.txt`). The home comes first in catalog order.

One name besides:
- `CScriptModuleGoToLookAt`'s constructor in 0x00715A70 has the bytes of the home 0x007187C0. The copy binds the class table 0x01237F1C by its right name now, `CIntelligentPointer<const CThing>`, which is also the address in the exe at 0x007187DF; the home has a local class without template argument, as at HEAD.

Step 6b compares 16 landed copies outside the kit: 13 are IDENTICAL to their homes; 3 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Home changes, strong -> pick-any (rule 3).** Three template instances, one compiler-generated destructor and one inline constructor. Homes: 0x004DCE57, 0x0074FAE0, 0x00918150, 0x00A5DDE0, 0x00F3FAA0 (5).

**Names.** One PDB: 0x004DCE57, 0x0074FAE0, 0x00918150 and 0x00A5E4D0 (FableWin.pdb). 0x0080E530 and 0x0080E5D0: Ego_r.pdb has the instance with the debug iterator; its filter is a class, HEAD had a struct. Descriptive (DESCRIPTIVE.tsv): 0x0056CB40, 0x00A5DDE0, 0x00F3FAA0 (STLport instances, from callers and callees).

**Class tables.** 0x00715A70 emits the table of `CIntelligentPointer<const CThing>` 0x01237F1C instead of the one of `CIntelligentPointer<CThing>` 0x01238C6C; VT_GONE.tsv names 0x004A9710, which emits that one. Its second table has another ??_G copy in the slot, word for word as at HEAD. 0x004DCE57 emits the whole table of CTCSoundAtmosphereVillage now, 29 slots, at HEAD a short one. 0x004DCE88 emits the same table; at HEAD three of its slots were wrong and slot 28 was missing.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**EXPECTED_MOVES (16).**
- split_unknown to agree_pdb: 0x004DCE57.
- split_unknown to agree_descriptive: 0x0056CB40, 0x00A5DDE0.
- split_unknown to agree_std: 0x0074F900, 0x0080E2F0, 0x0080EBE0, 0x00A5DF30, 0x00F3F890.
- split_fixable to agree_pdb: 0x0074FAE0, 0x00A87090.
- agree_unverified to agree_pdb: 0x007F50B0.
- split_unknown to agree_unverified: 0x0080E530, 0x0080E5D0.
- split_unknown to split_fixable: 0x00918150.
- agree_std to agree_pdb: 0x00A5E4D0.
- standin to agree_descriptive: 0x00F3FAA0.

**Tests.** Four edited with their rows: 0x007F50B0 (the new name, virtual; checks unchanged), 0x0056CB40 (same model, boast fields; checks one field more), 0x00918150 (order and offsets of the three destructor calls; before only the order), 0x00A5DDE0 (links the row's object under its new name through the shared headers; checks both fields of all three elements). The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_CALLTARGETS_1, calls that a link would bind to the wrong function get the name of retail's target, 24 rows
- Body: 24 rows, no header edit. Two rows stop emitting a push_back that drops the element of a full vector. No order with other kits.
