# B_CALLTARGETS_1: rows that called a function by the name of another address, or were called by one, take the real names

Account B link-first kit (B7), from sheets CALL_TARGETS_1, EXPLOSION_2 and CARRAYUSHORT_COPY, with 0x00C5C130. Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CALLTARGETS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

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

The other rows are homes and callers of these: 0x004DF1CC, 0x0074FAE0, 0x0074F900 (text only), 0x00938DB0, 0x00A5E4D0, 0x00A5DDE0, 0x0080C590, 0x0080D750, 0x0080E530, 0x0080E5D0.

**Wrong behaviour cured.** 0x00938DB0 and 0x009438F0 each held a 23-byte stand-in body of `push_back`: when the vector is full the new seat is lost; retail 0x0074FAE0 has 50 bytes and grows. At HEAD 0x00938DB0 emits it under the home's real name, so a link could take it. Now both include the shared STLport body, visible but out of line. That is also why they match: VC7.1 sees that the element's address does not escape.

**0x00918150 becomes compiler-generated.** The four conditions: (1) `~CAIStateGroup_Gaze` has the compiler-generated flag in all three PDBs; (2) the retail body stores no vftable: ~CIntelligentPointer (+0x14), ~CCharString (+0x0C), tail jump to ~CBaseClass; (3) it matches; (4) `??1CAIStateGroup_Gaze@@UAE@XZ` is the FableWin.pdb spelling (one PDB). One never-called function in an unnamed namespace makes the object emit it (marked as scaffolding).
Its three callers, the deleting destructors 0x00918F30, 0x00918F70 and 0x00918F90, keep their private names for it; not in this kit.

**0x00C5C130** is the 2D voice file's own static `sal_levelToGain`: SalSw2DVoice.obj of the SDK's CODAApi.lib has one, and its only binder 0x00C5CA60 is that object's `CalcParams`. It becomes a thin row of 0x00C5CA60 (Option S; owner text not changed; same source file likely, not proven, since libpk has no PDB). It goes from an external function to a static, so it does not clash with 0x00C54AE0, the 3D voice file's copy.
`descriptive_check.py` prints two known FAIL lines for a name at two addresses; they stop nothing.
Its move split_unknown to agree_descriptive is entered in EXPECTED_MOVES.tsv by hand: the builder's prediction does not know a static self.

**Headers.** No header edit. Local models gone: the vectors of 0x0080EB40, 0x0080EBE0, 0x0080C590, 0x0074FAE0, 0x0074F900, 0x00A5E4D0, 0x00F3FAA0, 0x00938DB0 and 0x009438F0; the intelligent pointer of 0x0080EBE0; the vertex stream classes of 0x00A5E830. 0x00A5DDE0 and 0x00A5E4D0 use engine/CVertexStreamFormat.h, 0x00F3FAA0 uses engine/CArray.h.
0x00A5E830 and 0x00F3FAA0 lose a `// Flags: /Gr` line that the catalog never had; they match without it.
New local classes, because no shared header defines them: CTCSoundAtmosphere (0x004DCE57), CIsFirstElementEqualTo (0x0080D750), and the functors of the explosion file in 0x0080C590: CApplyAdditionalExplosiveImpulseIfInsideSmearedLine and CThingFilter_IsThrownByExplosion (file-local in Ego_r.pdb). The ring functor and CGetThingFromIntelligentPointer there are the shared ones.

**Copies.** `logs/ALLCOPIES.txt` lists every pick-any copy of a landed home. Three differ from their home, inside kit rows:
- `__uninitialized_fill_n` of `CArray<unsigned short>` in 0x00F3F960: 42 bytes, home 0x00F3B7D0 122 bytes. The row's own `_M_fill_insert` copy calls it. As at HEAD; only the callee's name in it is corrected.
- `CScriptModuleGoToLookAt`'s constructor in 0x00715A70: the bytes of the home 0x007187C0. The copy binds the class table 0x01237F1C by its right name now, `CIntelligentPointer<const CThing>`, which is also the address in the exe at 0x007187DF; the home has a local class without template argument, as at HEAD.
- `sal_levelToGain`: the home 0x00C5C130 is file static now, 0x00C54AE0 is another file's own function. No shared symbol.

__OUTSIDE__

**Home changes, strong -> pick-any (rule 3).** Three template instances and one compiler-generated destructor. 0x00C5C130 changes from external to file static. Homes: 0x0074FAE0, 0x00918150, 0x00A5DDE0, 0x00F3FAA0 (4).

**Names.** One PDB: 0x004DCE57, 0x0074FAE0, 0x00918150 and 0x00A5E4D0 (FableWin.pdb). 0x0080E530 and 0x0080E5D0: Ego_r.pdb has the instance with the debug iterator; its filter is a class, HEAD had a struct. Descriptive (DESCRIPTIVE.tsv): 0x0056CB40, 0x0080EB40, 0x00A5DDE0, 0x00F3FAA0 (STLport instances, from callers and callees), 0x00C5C130 (SDK).

**Class tables.** 0x00715A70 emits the table of `CIntelligentPointer<const CThing>` 0x01237F1C instead of the one of `CIntelligentPointer<CThing>` 0x01238C6C; VT_GONE.tsv names 0x004A9710, which emits that one. Its second table, and the one of 0x004DCE57, are short or have another ??_G copy in the slot, word for word as at HEAD.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Three edited with their rows: 0x0056CB40 (same model, boast fields; checks one field more), 0x00918150 (order and offsets of the three destructor calls; before only the order), 0x00A5DDE0 (links the row's object under its new name through the shared headers; checks both fields of all three elements). The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_CALLTARGETS_1, calls that a link would bind to the wrong function get the name of retail's target, 23 rows
- Body: 23 rows, no header edit. Two rows stop emitting a push_back that drops the element of a full vector. 0x00C5C130 is the first file-static home through the builder. No order with other kits.
