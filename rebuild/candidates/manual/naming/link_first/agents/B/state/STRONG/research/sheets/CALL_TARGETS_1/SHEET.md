# CALL_TARGETS_1: calls that use a name standing for another address (lane B)

Source: link_first/CALL_TARGETS.tsv (29 lines). Lane B has 21 lines on 19 rows; 004d04f0 is left out (table line only, B7).
11 rows are drafted here with 6 helper rows; 7 rows stand in older sheets.
rows.tsv = names per row; tables.tsv = table lines; edits.patch + header.patch = the exact change; src/ test/ = whole files; alt/ = fallback forms.
READ = read in Fable.exe, a source or a PDB name list. INFERRED = concluded. Nothing here was compiled or run.
All 20 places of the list were read again in the exe: every one goes to the retail address the list names. The list is right on every line.

## Rows drafted here
| row | evidence (READ) | edit | risk |
|---|---|---|---|
| 004dce57 | base ctor 007f5370 stores vtable 01271DFC, RTTI CTCSoundAtmosphere; both PDBs spell both ctors with (CThing&) | local base renamed, argument CThing& ; self changes | none for bytes. Caller 004df1cc is drafted too (optional: its old name is a private stand-in) |
| 005359a0 | calls 005356a0, whose STLHOMES_1 name is _List_base<CCountedPointer<CAction> >::clear | shared STLport list in the form of landed 005357e0; self becomes ??_G of that std::list | LOW-MEDIUM: ~_List_base must be expanded. alt/ = local list with forced inline destructors, same shape as today |
| 0056cb40 | 004b73a0 is CQuestManager::CBoast's copy ctor; landed caller 0056ad40 already binds this row as make_pair<CMenuEntry*, CBoast> | shared CQuestManager.h (defines of 004b73a0) and an explicit instantiation; self becomes the name 0056ad40 binds | low; alt/ = local pair. The test keeps its shape with boast names |
| 0058301a | both places call 00429160 ReleaseData, not the 5-byte destructor 00429b72 | one define: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY | low: landed size TU 005cd074 uses it. ~CCountedPointer stays the right source text; its inline body is the call |
| 00715a70 | mov [edi],01237F1C; RTTI: CIntelligentPointer<CThing const> (01238C6C is <CThing>) | one member: CIntelligentPointer<const CThing> m_pLookAtThing | none; landed 00852d10 008534f0 007187c0 have the same member |
| 0074b770 | call is the const LowerBound 004365b0; FableWin has PeekTC<CTCShapeManager const> in tc_creature_generator.obj | GetTC -> PeekTC, and the member PExclusionArea becomes const CTCShapeManager* (header.patch) | see below |
| 0080eb40 0080ebe0 | call 00436ac0, self is vector<CThing*, allocator>::_M_insert_overflow (protected) | shared STLport vector and back_insert_iterator instead of the local ones; both selves gain the allocator parameter | LOW-MEDIUM: the tag slot depends on the visible overflow body. alt/ = local vector with allocator and protected, no codegen change |
| 00918150 | three callers are the deleting destructors of GazeOutside, GazeAtHome, GazeAtWork; 00918ee0 (Gaze) has the same calls; jmp goes to ~CBaseClass | the row becomes the implicit CAIStateGroup_Gaze::~CAIStateGroup_Gaze (FableWin.pdb, one PDB) | MEDIUM: see below. alt/ = callee names only |
| 009438f0 | 0074fae0 is vector<CThingObject*>::push_back (its callee 0074f900 is landed for CThingObject*) | exactly the landed twin 00938db0: class CThingObject, two type words, comments | none; the test is self-contained and stays |
| 0074fae0 (home of 009438f0) | called from 00938db0 and 009438f0, both vector<CThingObject*>; 50 bytes, equal to the landed 00436c80 (vector<CThing*>::push_back) apart from the call | explicit instantiation on the shared STLport header, the form of 00436c80; self becomes the push_back name that is bound already (witness 00938db0) | low: the same text gives the same code in 00436c80 |
| 0074f900 (optional) | overflow insert of the same vector: the self is right already. Equal to the landed 00436ac0 apart from the calls | text only: the form of 00436ac0 instead of the local std model, and the full Leaf | low. B_SELFLINES_1 wrote its self line; the draft gives exactly that name, so the line stays |
| 00a5e830 | 00a5e4d0 copies CVertexStreamFormat::DataElements (+8 of CStreamInfo) | real CVertexShaderInput.h with FABLE_RETAIL_STLP_VECTOR_ASSIGN | low; alt/ = local classes over std::vector |
| 00a5e4d0 00a5dde0 00a5dee0 | landed callees 00a5df30 and 00a5dee0 are already named for CDataElement | SElement8 -> CVertexStreamFormat::CDataElement; 00a5dde0 becomes std::__uninitialized_copy (its test links it: new test); 00a5dee0 gets one word, protected | none for bytes. 00a5dee0 is optional: only so that home and caller agree on access |

### 0074b770
- INFERRED: the member is const. No dump can show it (struct_layouts_egor.tsv drops every const), but the lookup is const and both users take it as const (GetValidPositions, IsPosInAnyShape).
- header.patch changes one line of the retail branch of engine/CTCCreatureGenerator.h. No layout change. Only 0074b770 and 0074b2b0 use the member. 23 sources and 3 tests define FABLE_RETAIL_CTCCREATUREGENERATOR and need the inert check.
- No header change wanted: alt/0074b770.cpp puts a const_cast in the row.

### 00918150
- READ: 008fd2ca and 008fd544 are the same kind of row (implicit destructors) and lie in the class's deleting-destructor unit.
- That does not work here: 00918ee0 expands the destructor. The draft has a small never-called function in size mode, so that the destructor is emitted.
- INFERRED: the destructor itself is generated in the mode at the end of the file (speed) and expands ~CAIStateGroupBase. If it comes out as a jump to 008fd288, take alt/.
- The callers keep their private names (alias, leave). File name and pass pattern stay.

### Copies under a home's name
- 009438f0 (as its landed twin 00938db0) holds its own short push_back body, now under the name of 0074fae0. The same is true of alt/0080eb40 and alt/0080ebe0 for 00436ac0. The link must take the home.
- STREAMINFO/src/00a5e9c0.cpp defines FABLE_RETAIL_STLP_VECTOR_C, so its object will hold a copy of vector<CDataElement>::operator=. After this sheet that is the name of 00a5e4d0: compare the two. STREAMINFO says there is no clash; that ends here.

## Rows of older sheets
| row | sheet | does its draft mend the target |
|---|---|---|
| 005359a0 | STLHOMES_1 | NO. It renames the home 005356a0 rightly but lists 005359a0 as "no edit": draft is here |
| 0056cb40 | QUESTBOAST_COPY | NO draft there, only named as a binder: draft is here |
| 0080eb40 | HOLYSITE | NO, listed as "nothing to edit": draft is here. With it 0080eb40 and 0080ebe0 stop defining the name of 0048d0d0 |
| 0080ebe0 | EXPLOSION_2 | NOT QUITE: allocator is added, but the member stays public (QAE); the home is protected (IAE). Use src/ or alt/ of this sheet there. Same new self |
| 005794c3 | TREE_ERASE_4 | yes, list<long>::insert 0042ab33 |
| 00662410 00662430 | THING_PEEKWORLD | yes, PeekWorld 004c7ab0 |
| 0076aae0 | SORT_PARTICLEVEC | yes, both 00768b30 and 00769420 (the latter is renamed in that sheet) |
| 007f7810 | POINTER_OWNERS | yes, 00436ac0 |
| 00f3f960 | CARRAYUSHORT_COPY | yes, vector<unsigned short> copy ctor 00a87090 |
| 006d7e10 | FIND_POINTER_PAIR | yes, std::__find 006bcc10. Now merged into DATA_VALUES_1/src/006d7e10.cpp: land it with, or after, FIND_POINTER_PAIR and do not build it twice |
| 00725b70 (lane A) | PLACEMENT_1 | NO, only listed as another definer; the call at 00725c14 stays wrong. A's row |

## Other findings
- One element type (READ, all references in the exe): 0074fae0 is called from 00938e44 and 00943984, 0074f900 from 0074e802 (0074e6e0), 0074fb0a (0074fae0), 0077ec95 (0077ec20) and 00910b05 (00910a90). Every one of these rows has vector<CThingObject*>; 009438f0 has it with the draft here, and only it had vector<CThing*>.
- The old spelling ?InsertGrow_0074f900@CRetailVector_dword@@... is bound by 0074fae0 alone and goes (tables.tsv). No row binds ?PushBack_dword_0074fae0@....
- Build 0074fae0 and 009438f0 together: 009438f0 then binds a name that has a home.
- A freed 0056cb40, 0058301a and 0074fae0 to B. They still stand in A_INFLIGHT_2026-12-21.tsv, and COORDINATION_CLAIMS.tsv at the commit below has no line for them.
- 00918150 and 00a5dee0 have no line in self_symbols.tsv today (corrected in tables.tsv).
- No source or header includes a file edited here.
- All other tests of these rows are self-contained: no edit.

STATUS: ready to build; 00918150, 0074b770, 005359a0, 0080eb40, 0080ebe0 first (the risky ones). Claims: in, see the note on the three freed rows
CHECKED AT a8fda4735463a64d68cfc38d5d52a67e4d42c59a
