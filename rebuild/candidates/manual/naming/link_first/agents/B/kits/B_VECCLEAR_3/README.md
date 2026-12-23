# B_VECCLEAR_3: fourteen more vector<T>::_M_clear, the twelve assignments that call or resemble them, and the five defs that copy those vectors

Account B link-first kit (B4). Built with a copy of `respell_batch.py prep / build` (see Builder; hand row edits; `logs/B_VECCLEAR_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 0e063804ecd. Gated at 4ccf3150e8. It follows B_VECCLEAR_1 and needs no other open kit.

**Problem.** Fourteen functions are landed as CActiveFile::OnReadFinished, FreeStorage_ or ReleaseFirstMember_. Each is std::vector<T>::_M_clear, the protected STLport member that destroys the elements and frees the block. The rows that call them use the vector's name, or a made-up vector class of their own, so a link leaves the calls open.

**_M_clear (14 homes).** Retail reaches each body from operator= or _M_insert_overflow of one vector, and from nowhere else (all direct calls and all stored addresses in the file were read). ~vector has the same bytes, but only destructors call it. Every element type has its vector in the PDB name sets.

| Home | Element T | Called by |
|---|---|---|
| 0x004545CA | CDegradableInfo | operator= 0x00454467 |
| 0x00456389 | CTextureReplacementDef::CEntry | operator= 0x00456263 |
| 0x0045BBB7 | CRGBColour | operator= 0x0045BAAA |
| 0x00460EA7 | CMusicEntry | operator= 0x00460D75 |
| 0x00461009 | CMusicSetEntry | operator= 0x00460EB5 |
| 0x0046117A | CReverbEnvironmentEntry | operator= 0x00461017 |
| 0x0046324A | pair<EReactionSpeechType, long> | operator= 0x00463169 |
| 0x00471DF4 | COpinionDeedReactionDef | operator= 0x00471CC5, _M_insert_overflow 0x0047978D |
| 0x004940E3 | CSubtitleRenderer::CEmbeddedHighlight | _M_insert_overflow 0x004941F2 |
| 0x004E3088 | CExplosionRing | operator= 0x004E2F56 |
| 0x004E60CA | CEngineGraphic | operator= 0x004E5F70 |
| 0x004E70C1 | pair<EHeroMorphType, CTextureMorphEntry> | operator= 0x004E6F74 |
| 0x004E740F | pair<unsigned long, CSkeletalMorphs::CEntry> | operator= 0x004E72C8 |
| 0x004F962F | pair<EAttackHistoryType, EDamageAttribute> | operator= 0x004F9508 |

0x00456263, 0x00463169, 0x0047978D, 0x004941F2 and 0x004F9508 use the right names already and are not in the kit.

**The two hero morph pairs.** Nobody had named the elements of 0x004E70C1 and 0x004E740F. CHeroMorphDef::operator= 0x004E6F0B assigns +0x28 and +0x38 with their two assignments, and Ego_r.pdb has TextureMorphs and SkeletalMorphs there. The element sizes read in the exe are 24 and 12, each copied as a first word and a rest. That fits pair<EHeroMorphType, CTextureMorphEntry> and pair<unsigned long, CSkeletalMorphs::CEntry>, whose vectors are in the PDB name sets, and with those types the shared template gives the retail bytes.

**operator= (12 rows).** 0x00454467, 0x0045BAAA, 0x00460ACA, 0x00460D75, 0x00460EB5, 0x00461017, 0x00471CC5, 0x004E2F56, 0x004E5F70, 0x004E6F74, 0x004E72C8 and 0x004E711E were written out on a made-up vector class, eleven of them with a copy of the STLport helpers in the row. They are explicit instantiations of the shared std::vector<T>::operator= on the element's shared header; the local classes go.
0x004E711E is the third morph vector's assignment, pair<EHeroMorphType, CParticleMorphs::CEntry> (40 bytes); it was `Assign` of Vector<Record40_004e711e>, and its _M_clear 0x004E726B is landed under this vector already.
0x00460ACA was `Assign` of Vector<Record20_00460aca>, with the element left open. CSoundDef::operator= 0x00460A61, its only caller, assigns SoundBankEntries with it (Ego_r.pdb), a vector<CSoundBankEntry> of 20-byte elements. The _M_clear it calls, 0x00460C33, is landed under this vector already.
0x00460D75 and 0x00460EB5 are the next two assignments of the same function: MusicEntries, vector<CMusicEntry>, and MusicSetEntries, vector<CMusicSetEntry>.
They now call _M_allocate_and_copy by its STLport name, the member template; those twelve homes keep their own names and are not in the kit.

**The five functions that call the assignments.** 0x00460A61 CSoundDef::operator=, 0x00471A77 COpinionDeedEffectsDef::operator=, 0x004E2ECF CExplosionDef::operator= and 0x004E6F0B CHeroMorphDef::operator= had local models of their classes with made-up vector members. They use the shared class headers now; the statements are as at HEAD.
0x004E5F51 was a free function CReplaceableMeshDef_Copy. It is CReplaceableMeshDef::Copy (Ego_r.pdb), slot 19 of the class table 0x012430BC. Its body is one assignment of the class; the compiler expands it to the two calls retail has.

**Shared headers** (four, one add-only opt-in each, off by default, no size or offset change; every assert below the new lines is pinned to its HEAD line).

| Header | Opt-in | Users | What it adds |
|---|---|---|---|
| engine/CExplosionDef.h | FABLE_RETAIL_CEXPLOSIONDEF_ASSIGN_DECL | 0x004E2ECF | RumbleStrength +0x68 and RumbleLength +0x6C (Ego_r.pdb) in place of nine padding bytes; operator= |
| engine/CTCHeroMorph.h | FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL | 0x004E6F0B | CHeroMorphDef::operator=; the assignments of CTextureMorphs and CParticleMorphs, expanded at the call |
| engine/CSkeletalMorphs.h | the same | 0x004E6F0B | the assignment of CSkeletalMorphs, expanded at the call |
| engine/COpinionDeedReactionDef.h | FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS | 0x00471CC5 | the copy constructor 0x00471F60 and operator= 0x00471E17, both landed as strong definitions |

The three expanded assignments are what 0x004E6F0B had in its own model. Left to the compiler, they are called out of line there, and retail has no such functions; FABLE_RETAIL_CVECTORMAP_ASSIGN is the same thing for the map. Without the two declarations in COpinionDeedReactionDef.h, the object of 0x00471CC5 holds pick-any copies of two strong homes (LNK2005).

**Compiler flags** (one change in CATALOG_EDITS.tsv). 0x004E711E loses its trailing `/O1 /Oy-` and gets the default `/O2 /Oy /W3`, as its two sisters have. With `/O1 /Oy-` the shared text gives 278 bytes against retail's 333: the pair's copy constructor is called out of line, where retail expands it and has two calls only.

**Copies.** `logs/copies.txt`, `logs/strongdef.log`.

**Tests.** All 31 rows have new tests that link with the row's object; the pass lines are unchanged. The old ones declared the stand-in names or tested a copy of the text. `logs/kit_tests.log`.

**Builder.** The kit was built with a copy of respell_batch.py that treats a gained SHARED_HEADER_AVAILABLE warning of a test as a note, as step G1 of the gate does (kit/hdr_gate.py: the policy covers row sources, tests model fixtures). For row sources the copy is as strict as the original, and no row source of the kit gains a warning.
Five tests gain one: 0x00456389 (CTextureReplacementDef), 0x004940E3 (CSubtitleRenderer), 0x004E5F51 (CDefClassBase), 0x004E72C8 and 0x004E740F (CSkeletalMorphs). Each declares only the class name, or the element's size, for a vector whose private members the test reads; the real headers bring the whole vector template along, and with it a copy of the function under test.

**Link order.** The fourteen _M_clear, 0x00454467, 0x0045BAAA, 0x00460ACA, 0x00471CC5, 0x004E5F70, 0x004E711E and 0x004E5F51 are in LINK_BREAKING_OPEN. The other ten are here because they call one of these under a made-up name.

**Left.** The twelve homes of _M_allocate_and_copy keep the names they are landed under.
0x00471B73, the assignment of Effects in COpinionDeedEffectsDef, is std::list<COpinionTransientOffset>::operator=. Its caller 0x00471A77 uses that name now; the row keeps its made-up class CRetailList_00471b73, because the element has no shared header yet. EXPECTED_MOVES.tsv has it as split_unknown to split_fixable.
0x0046916B, _M_insert_overflow of vector<CRGBColour>, still has a vector template of its own with an inline _M_clear, so the table line of that spelling at 0x0045BBB7 stays.
All of them go into the next vector kit.

**Homes that change from strong to pick-any.** Template members are pick-any COMDATs.
Homes: 0x00454467, 0x004545CA, 0x00456389, 0x0045BBB7, 0x00460D75, 0x00460EA7, 0x00460EB5, 0x00461009, 0x00461017, 0x0046117A, 0x0046324A, 0x00471CC5, 0x00471DF4, 0x004940E3, 0x004E2F56, 0x004E3088, 0x004E5F70, 0x004E60CA, 0x004E6F74, 0x004E70C1, 0x004E72C8, 0x004E740F, 0x004F962F

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_VECCLEAR_3, fourteen vector _M_clear functions and twelve vector assignments get their STLport names, five defs use their shared headers
- Body: 31 rows. The functions landed as CActiveFile::OnReadFinished, FreeStorage_ and ReleaseFirstMember_ are std::vector<T>::_M_clear of fourteen element types; the made-up vector classes of their callers go. CReplaceableMeshDef::Copy gets its PDB name.
