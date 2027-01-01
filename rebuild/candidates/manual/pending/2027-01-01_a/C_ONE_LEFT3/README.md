# C_ONE_LEFT3: ten more addresses get their one name, and CodaContext.cpp becomes one unit

Third part of the leftovers after C_ONE_12. 52 rows, all proven by the builder (52): 39 with new text, 6 where only the test changes, and 4 whose row text stays but whose object changes, because they include a file of the kit (0x0059B79A 0x00C33100 0x00C3CEA0 0x00C3D970). Three more rows come in unchanged, unwind rows (below). Every own function keeps its bytes and its call targets. No new row, no asm, no volatile, no new inline control in a row's own text, no selection change of a home. Two rows get the compiler flags of their unit (below). Four shared headers change; all additions are off by default.

**On top: what needs reading**

- **CodaContext.cpp is one unit now.** 0x00C3D090 `CCodaContext::SetError` is an ordinary function and had a second name (`CAudioSystem::SetError(long)`). The seven functions behind it in Fable.exe have it in place, which the compiler does by itself when its body stands before them in the same file. The text stands in the file of 0x00C3DFD0 `Create`; 0x00C3D090 0x00C3DA00 0x00C3DA60 0x00C3DB80 0x00C3DCD0 0x00C3DDE0 0x00C3DF10 are thin rows over it. All eight functions are equal to Fable.exe, and so are the four vector deleting destructors that `Create` makes the compiler write (0x00C3D8B0 0x00C3D910 0x00C3D9A0 0x00C3D0F0). SetError stays a strong function; no MAY line.
  - **20 rows stand on this unit** (every row that includes one of its files, through any number of steps, searched in the whole tree by include line: logs/unitrows.log): the eight above, and
    - 0x00C33100, 0x00C3CEA0, 0x00C3D970, thin rows at HEAD already. Their text stays; they include a row that is thin itself now. Their functions are equal to Fable.exe in the new object, bytes and call targets.
    - the unwind rows 0x01215080, 0x0121508B, 0x01215096 and 0x012150A1 of `Create`. Their `// Leaf:` line held a number of the compiler ($L1205 to $L1208), which is another one in the larger unit. It has the function's name now, as in the other unwind rows; nothing else changes in them. They are one block of 54 bytes in the object and in Fable.exe, at 0x01215080, +0, +0xB, +0x16 and +0x21.
    - 0x01215000 (below).
    - **four unwind rows whose text does not change**, because it has the function's name already: 0x01214FE0, 0x01215020, 0x01215040, 0x01215060. Their object changes, so they are rows of this kit (rows.txt, OPTION_S.tsv, LEAFEQ.tsv). 0x01215020 also gets a new test (below). All four are RELOCATION_MATCH with a passing test in the strict step on the built kit (logs/strict_leaf.log), and equal by address in logs/unitrows.log. logs/unchanged_unwind.log has one.py on them with their own flags: every copy in the objects is EQ. Its line `grade DIFFER(282v21)` is no verdict on the row: one.py compares the whole parent function with the 11 or 21 bytes of the unwind row, and prints that for HEAD's rows as well (reloc_audit.tsv).
  - **Compiler flags:** 0x00C3D090 and 0x00C3DA00 had none in the catalog; they get `/O2 /Oy /W3 /EHsc`, the flags of 0x00C3DFD0, because the unit has functions with exception states (CATALOG_EDITS.tsv, two lines written by hand). The builder ran on a local commit that holds only these two lines; everything after the build ran on the real head.
  - **Name:** the GameCODA SDK 2.10 (lib/Win32/CODAApi.lib, object CodaContext.obj) has `?SetError@CCodaContext@@QAEXH@Z`. Ours is the same letter by letter, and the landed callers outside this kit use it already. The SDK's body is the same but for one offset: its callback member stands at +0x84, in Fable.exe at +0x7C.
  - engine/CCodaListener.h and engine/CodaEnvironment.h declared the same constructor twice when two of their switches were on together; the older declaration now stands back when the newer switch is set.
- **0x0051C110 `vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow`** and its caller 0x0051C800 `push_back` had two spellings, one of them public and one without the allocator. Both are instances of the shared containers now. 0x00518C00 0x00518C90 0x00AFE4B0 0x00AFE5C0 use the same containers, so that `vector<long>`'s copy constructor 0x00514160 has one name.
- **17 copies in another form stay, by decision of account A, 2027-01-01, under the owner's rule of 2026-12-23 ("harmless copies may stay").** No check is changed for it. Two functions get their real name as their own, 0x00477428 and 0x0051C110, and step 6b now compares copies that 17 other rows hold at HEAD already under these names. The kit does not touch these rows. Both facts belong together: **the copies are used by other copies in the same object, but no row's own function and no data reaches them** (logs/reach.txt, every reference followed upwards).
  - 16 rows, `vector<float>`'s copy constructor, 95 bytes for 56: used by the copies of `CArray<float>`'s and `CIDrawEnvironmentTextureSet`'s copy constructors, which nothing uses. All 16 have the same bytes and the same two call targets, malloc and memmove. Emulator: same in 120 runs, 15 of 17 mistakes found (logs/emu_vector_copy.py, .log).
  - 1 row, 0x00507070, 231 bytes for the 224 of 0x0051C110: used by the copy of `push_back`, which nothing uses. Emulator: same in 200 runs, 54 of 58 mistakes found (logs/emu_sea_overflow.py, .log).
  - DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt have a line for each, with the reason for each mistake that was not found; `harmless_copy.py check()` accepts all 17 with the texts of this kit in the tree (logs/dccheck.log).
  - **For the coordinator: one line for rebuild/oracles/link_order_first.tsv**, so that the home stands first (logs/link_order_first.add.tsv): `0051c110`, `00507070`, the symbol, `same`, `True`. The kit does not edit that file. The 16 pairs of 0x00477428 stand right already.
  - 6b named 19 rows at first. 0x0088A410 0x0088A440 0x0088A700 are cured here: the constructor declared only (`FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY`) takes the copy and 29 other unused helpers out and changes no function. An older full object set (4390cc42b0) has 30 holders of the 95-byte form: these 19, seven with a copy that nothing refers to, which 6b lists as OUTSIDE (0x0078A690 0x0078B7C0 0x008185B0 0x00879680 0x00879900 0x0087AA10 0x0087AFF0), 0x00678760, whose copy is identical to the home today, and 0x006B6B30 0x0088A5E0 0x0088AA30, which hold none at this head.
- **0x01215000** is the unwind row of 0x00C3DB80. A comment stood behind its #include, so 6b did not see a row without code and read its object as a second definition of `Create3DSource`. The comment has a line of its own now; nothing else changes.
- **Used copies in another form that this kit cures:** `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound`, both the plain and the const one, in 0x005A04F7 (and 0x0059B79A, which includes it): 61 bytes at HEAD, now as their homes 0x0040F020 and 0x004365B0. The own function of 0x005A04F7 is as at HEAD.
- **0x00429CFB and 0x004292C0 left the kit.** They were in the order for it. Under its right name 0x00429CFB is the home of `operator++` over `map<unsigned long, NUISystem::CUIState>`, and step 6b then shows that the own function of 0x005FF190 reaches a copy in another form (62 bytes) through `operator[]` and `insert_unique`. That copy does the same as Fable.exe's function: emulator, 296 runs over 24 trees, all 22 mistakes found (logs/emu_increment.py, .log). The other members of that chain were not run; they differ from their homes too, at HEAD already. Curing one member alone gives another one a new form, so the chain gets a kit of its own, C_UISTATE_1 (LEFT.tsv).
- **Five tests whose own `CPlayerManager::GetPlayer` returned a pointer** return a reference now, as the function does (0x0066FC90 0x00449D90 0x00449F90 0x0083C800 0x0083CA90). Their rows are not changed. 17 more tests of that kind are in LEFT.tsv.
- **LEFT.tsv is long on purpose (165 lines).** First the next kit's rows 0x00AFCC30 0x00B03CA0 0x00B1F200 with what was measured, then used copies in another form, then the three findings of the particle and vertex shader group where nothing is to be cured, and last the unused copies that C_ONE_LEFT1 and C_ONE_LEFT2 did not list.

## Names

| Address | Name that stays | Name that goes | Basis |
|---|---|---|---|
| 0x0040F020 | `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` | `CInterfaceMap::LowerBound` | engine/CVectorMap.h; the landed callers |
| 0x00450E3A, 0x00477428, 0x0045EFE5 | `_Vector_base<float>`, `vector<float>` copy constructor, `__uninitialized_copy<const float*, float*>` | the same over `void*`; `COpinionSet`, `CRetailLayerVector_00477428` | STLport 4.6; `SpacingFromLayer` is a vector<float> in the PDB layout of CEngineLocalDetailLayerDef |
| 0x0067BF90 | `COpinionSet` copy constructor; **inferred**, see below | the same name stood at 0x00477428 (table line of 0x0045702E), which is `vector<float>`'s | below |
| 0x004774D6 | `vector<CEngineLocalDetailObjectDef>` copy constructor | `CRetailObjectDefVector_004774d6` | STLport 4.6; the own name of the landed row |
| 0x00514160 | `vector<long>` copy constructor | the same without the allocator | STLport 4.6 |
| 0x0051C110 | `vector<CSeaBodyDesc>::_M_insert_overflow`, protected | the same without the allocator; public | STLport 4.6 |
| 0x0059299D | `_Rb_tree_iterator<pair<const long, long>, ..>::operator++` | `_Rb_tree_iterator::operator++` of a local class | the own name of the landed row. The three callers expand the function now and name it no more |
| 0x005BAF28 | `__uninitialized_copy<const CCompositeBlendDesc*, CCompositeBlendDesc*>` | the same without template | only an old table line went: its witness 0x006CB170, compiled at this head, has the template's name |
| 0x00C3D090 | `CCodaContext::SetError(int)` | `CAudioSystem::SetError(long)` | GameCODA SDK 2.10 |
| 0x012D613C | class table of `CSpawnedFunc1<NScript::CQ_HobbeCaveScript, CScriptThing>` (a line more in reloc_bindings.tsv, witness 0x00D95910) | none | the constructor stores it at 0x00D95A92, the only place in .text that holds the address; slot 0 is 0x00D973A0, slot 4 0x00D97360, and all seven slots are as in the object of 0x00D95910. Fable.exe has no RTTI locator for it |

**0x0067BF90 is an inferred choice between two equal functions.** Fable.exe has this function twice, at 0x0067BCA0 and 0x0067BF90: 19 bytes, both call 0x00477428, and nothing calls them or stores their address. The copies in 0x00678760, 0x0067C2F0 and 0x0067C330 have the same bytes. FableWin.pdb has two names that fit in this unit, the copy constructors of `COpinionSet` and of `CArray<float>`. A swapped choice would not change what the code does. Evidence for the choice (logs/order_opinion.txt):

- For it: in our three objects of this unit, made by the compiler of Fable.exe, `CArray<float>`'s stands first, then `COpinionSet`'s, then the constructor of `CReactionMatch_Sphere` that uses them. In Fable.exe both stand before that constructor too (0x0067C2F0), so the first address is `CArray<float>`'s.
- Against it, on its face: in FableWin.pdb's opinion_reaction_manager_def.obj `COpinionSet`'s (50) stands before `CArray<float>`'s (52). That debug object has the opposite order in general: a caller stands before what it calls (the `CReactionMatch_Sphere` constructor is 47, before both; `push_back` is 58 and the `_Insert` that it calls 76). In this unit of Fable.exe the called function stands first in 52 of 65 pairs, among them `insert` before `push_back`. So the debug order is no evidence against the choice.
- What stays open: 12 of the 13 other pairs belong to the implicit `operator=` of COpinionReactionManagerDef, and one is an implicit destructor. Functions that the compiler makes by itself can therefore stand behind their caller, and these two constructors may be such functions.

**Table lines written by script (logs/tab.py):** 4 delete lines: `??E_Rb_tree_iterator@@QAEAAU0@XZ` 0x0059299D, `?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z` 0x0040F020, `?__uninitialized_copy@std@@YIPAVCCompositeBlendDesc@@PBV2...` 0x005BAF28, `??0COpinionSet@@QAE@ABV0@@Z` 0x00477428. The older object set (logs/stalebind.txt) has seven more rows that held two of these spellings, 0x0059299D in 0x006E75C0 0x007340B0 0x00733F70 and 0x0040F020 in 0x0092A220 0x00952E80 0x006412B0 0x0092A0C0; compiled at this head none of them does. The line that gave 0x00477428 to the copy constructor of `COpinionSet` is replaced, see Names. The other deletes are the builder's. Two lines more: the copy constructor of COpinionSet at 0x0067BF90 and the class table 0x012D613C.

**Lines of RESIDUAL_OK.tsv that are mine, not the builder's (logs/resid.py):** 3 lines. Each says what the text search hit and what was read.

**Shared headers:** the builder read 19149 includers of the four; the text after preprocessing differs in 22 rows, all of them in the kit. 10367 more rows reach one of them over more than the three include levels that the builder follows; I compared them with the gate's own equiv_check.py: 0 differ. With a marker line put into the four headers the same check sees 2 rows (logs/HEADERS_DEEP.txt).

- engine/CCombatManager.h `FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERPRONGASINVALID`: `SetAttackerProngAsInvalid(CThingCreatureBase&)` 0x006E9D10, declaration only; Ego_r.pdb and FableWin.pdb
- engine/CScriptConversationManager.h `FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_FRAMEUPDATE`: `FrameUpdate()` 0x006E60F0, declaration only; Ego_r.pdb and FableWin.pdb
- engine/CCodaListener.h, engine/CodaEnvironment.h: two conditions narrowed (above), no new switch

## Inline controls

No row gets a new one in its own text. These go, and the function stays as Fable.exe:

| Row | At HEAD | Now |
|---|---|---|
| 0x006D6870 | `auto_inline(off)` three times, `noinline` on two helper functions that the row does not need | gone with the helpers |
| 0x0051C110 | `__declspec(noinline)` on local copies of `__uninitialized_copy`, `__uninitialized_fill_n` and `__destroy_aux` | the switches of stlport/fable_containers.h that say the same: `_UNINIT_COPY`, `_UNINIT_FILL_N`, `_DESTROY_AUX_NOINLINE` |
| 0x00911D90 0x0093E090 0x009357F0 | forced inline on a local `GetInterface`; in 0x009357F0 also on LowerBound and IS_THING_ALIVE | the members of engine/CThing.h and engine/ThingAlive.h behind their switches (`_CTHING_GETTC_EXPANDED`, `_CVECTORMAP_INLINE_LOWERBOUND`, `_IS_THING_ALIVE`) |
| 0x0051F070 0x0051FBA0 | forced inline on a local `operator==` for strings that nothing called | gone |
| 0x005A04F7 | none for LowerBound | `_CVECTORMAP_LOWERBOUND_SPEED_OWNER`, `_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27` of engine/CVectorMap.h: both are written in a speed region; this file is a size file |
| 0x00477428 | `FABLE_FORCEINLINE` on `uninitialized_copy` | the same, as a template |

Sizes without the controls that stay were not measured.

## Tests

52 rows pass (logs/kit_tests.log). 29 run on their own object, 26 of them new. 0x006D8580 keeps HEAD's test, which runs on the object. Two more, of 0x0088A410 and 0x0088A440, did so at HEAD; their object calls the copy constructor 0x008899C0 now, so the test has it instantiated (one line). The new ones:

- the thirteen rows with new text 0x00477428 0x004773F1 0x0051C110 0x0051C800 0x00518C00 0x00518C90 0x00AFE4B0 0x00AFE5C0 0x0055E7F0 0x006D6870 0x006E60F0 0x007334F0 0x00C3D090, the three creature scripts 0x00911D90 0x0093E090 0x009357F0, the seven others of CodaContext.cpp, and the constructors 0x00C3CEA0 and 0x00C3D970. The last new one is that of the unwind row 0x01215020. The scripts are driven by 3,000 to 5,000 random courses each, and what they do is compared with a plan that the test works out for itself.
- **HEAD's tests of 0x00C3CEA0 and 0x00C3D970 do not link any more:** they include the row's file, which brings in the whole unit now, and they define only what `CreateEnvironment` and `Create3DSource` call. The new ones check what the old ones checked (the base once and first, then the class's own table; every other byte of the object; the last member 0 in 0x00C3CEA0; no allocation), and also the bytes before and behind the object and a base constructor that fails.
- **HEAD's test of 0x01215020 does not link any more** for the same reason: it runs the row's own object, and 25 names that the other functions of the unit use (24 functions and the data `g_SalCaps`) were not bound. The new test is HEAD's with these 25 names bound to one function that ends the test with an error; the row does not get to any of them. It also checks that an empty list is no error; HEAD's test did not find that mistake.
- The constructors, the array of `Create` and `new` in the CodaContext functions are also tested with a constructor that fails: what was built goes, and the block goes back.
- **Wrong variants: 96 variants over 26 rows, each compiles, runs and fails** (logs/WRONG_VARIANTS.txt).
- **OPEN WORK: 15 rows are in MODEL_TESTS.tsv.** Their own function is as at HEAD; their tests hold a copy of the function of their own and are not evidence for the row. The same holds for the tests of 0x01214FE0, 0x01215040 and 0x01215060, which are not in that file because the kit changes nothing in them: 18 rows together. For those three the evidence is the strict grade, logs/unitrows.log and the new tests of their parent functions, which let the constructor fail.

## Copies

- Read with logs/landed.py and logs/own.py, which take a function's home from self_symbols.tsv and, since this kit, also from reloc_bindings.tsv. Before, a function without a line of its own in self_symbols.tsv was printed as "without home". C_ONE_LEFT1 and C_ONE_LEFT2 were read with the old form; both were read again at 4fdec938f6 and the lines that were missing are in LEFT.tsv. They brought in no copy in another form apart from the two of 0x007A3BC0 that C_ONE_LEFT2 names.
- logs/differing_copies.txt lists every copy in the new objects that differs from a home, with the state at HEAD. None is new.
- **Used copies in another form that were there at HEAD and stay:** in 0x005A04F7 and 0x0059B79A three `map<NUISystem::CComponent*, ..>::operator[]` of 78, 78 and 110 bytes (homes 0x0042D1B7 0x005B3076 0x005B3100). Declared only, they would go, but the own function changes.
- **What the reader can not judge: 232 copies in 29 rows have neither a line in self_symbols.tsv nor one in reloc_bindings.tsv** (logs/COPY_NOHOME.tsv). They are not counted as right. 2 of them are in use: `??$__destroy_aux@PAVCEngineLocalDetailObjectDef@@@std@@YAXPAVCEngineLo` in 0x004773F1, `??$_Destroy@PAVCEngineLocalDetailObjectDef@@@std@@YAXPAVCEngineLocalDe` in 0x004773F1. Both are equal to every other copy of theirs in the full object set (logs/COPY_FULL.tsv). In the full object set of 4390cc42b0 157 equal every other copy, 54 equal a landed form while others differ, 12 have no other copy, 2 differ from every other copy. The two that differ from every other copy are in 0x0045702E, unused, and as at HEAD: the copy constructors of `CArray<float>` and `COpinionSet`, 18 bytes for 19.

### Cures tried for the 17 copies that stay

Cures tried for 0x006B6010 0x00477428: the copy constructor declared only (its body taken out of the row's own vector): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x006B6010 291 to 103 bytes.

Cures tried for 0x006B6990 0x00477428: the copy constructor declared only (its body taken out of the row's own vector): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x006B6010 291 to 103 bytes.

Cures tried for 0x008884D0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x008886E0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x00888A60 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes, 0x0088A860 324 to 326 bytes, 0x0088AA30 50 to 80 bytes, 0x00888A60 289 to 306 bytes.

Cures tried for 0x008894A0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x00889700 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x00889880 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x00889CB0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x00889F00 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x0088A070 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x0088A350 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x0088A490 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x0088A5B0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes.

Cures tried for 0x0088A860 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes, 0x0088A860 324 to 326 bytes.

Cures tried for 0x0088A9C0 0x00477428: the copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: 0x008894A0 301 to 104 bytes, 0x0088A860 324 to 326 bytes.

Cures tried for 0x00507070 0x0051C110: the function declared only: the own function goes from 1432 to 1234 bytes. FABLE_STLP_OUTOFLINE_UNINIT_FILL_N: 228 bytes for 224. The same and a switch in engine/CStaticMapGenerationVisibiilityInfo.h that leaves __uninitialized_copy its body: 224 of 224 and the own function as it was, but then the object has used copies of 0x00518C00 with 58 bytes for 142 and of 0x00518C90 with 54 for 140; explicit instances in front or behind, two more switches, and leaving out the switches of the row one at a time left them so.

## Two corrections to C_ONE_LEFT1 and C_ONE_LEFT2

- Their table notes said that only the HEAD object of the row held a deleted spelling. That was not counted: the script printed 0 without reading other objects. It is counted now (logs/stalebind.py prints NOT COUNTED otherwise). In the older full object set (4390cc42b0) 28 other rows hold one of eight of the twelve deleted names. All 28 compiled at this head: none holds any of the twelve (logs/stalebind_left12.txt). Nothing has to be changed.
- I had told the coordinator that the 95-byte copies of `vector<long>`'s copy constructor were in another form than their home. They are not: 0x00514160 itself has 95 bytes, and all 20 copies read are equal to it, bytes and call targets. They are not in LEFT.tsv.

- **An old name that stays as text elsewhere.** `std::__uninitialized_copy` (0x0045EFE5) is a word that 440 landed rows outside the kit have in their text. All of them are measured at HEAD with their own flags: none defines or refers to the deleted spelling (logs/census_hits.txt).
- 0x00518C00 and 0x00518C90 are compiled without /Gr, as at HEAD; each free function that the own function calls or copies has the name and the target of HEAD's object. The shared vector adds three unused helpers to both objects (`__destroy_aux`, `__destroy`, `_Destroy` over `long*`).

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py). 16 lines: 7 to agree_descriptive, 5 to agree_pdb, 4 to agree_unverified. The pre-check measures exactly these 16. The builder predicted five. Eleven lines are given to the script by hand, after the tracker had measured them:

- 0x00477428, 0x0040F020, 0x0059299D, 0x005BAF28: the second name of the address goes with its table line, one name stays.
- 0x0067BF90 and 0x012D613C: new table lines, no state before. **The tracker counts 0x0067BF90 as agree_pdb, because the name is in a PDB; the choice of the address is inferred all the same (Names).** It has no line in descriptive_names.tsv; whether it gets one is a question for the coordinator.
- 0x00C3D090: agree_descriptive, not agree_unverified as the builder's tracker step prints, because of its line in DESCRIPTIVE.tsv (SDK name).
- 0x01215080, 0x0121508B, 0x01215096, 0x012150A1: measured for the first time under their function's name.

## Checks

`order_link.py --thin` with the texts of the kit in the tree: 0 pairs in the wrong order. The lines of the seven new thin rows are still to be taken out of link_order.txt after the landing (`--thin --write`); `--write 0051c110:00507070` puts the home of 0x0051C110 first (logs/dccheck.log).

Head `b806cadb10` (FullDecomp). Stage hash (sha1 over path and sha1 of FILES.tsv): `d7c1833bfb1db9b9518b069de9590635e179b7ef`, 76 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
KIT_TESTS C_ONE_LEFT3 52 rows, 0 not PASS
OWNLINK C_ONE_LEFT3: 52 owner objects: new rc=145 LNK2005/LNK1169 lines=155; HEAD rc=145 LNK2005/LNK1169 lines=18; gained 2
strong-definition pre-check: 52 row objects, 313 self hits compiled, 0 clashes, 1 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_LEFT3: 1069 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 9 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 23 objects, 0 bad
PKGATE C_ONE_LEFT3 PASS
vthead C_ONE_LEFT3: 23 objects, 0 refused
56778 rows read; orphans: 1
KIT_C_ONE_LEFT3_PRECHECK_PASS
```

Strict step (logs/strict_leaf.log, 52 rows with the rows that include them): `strict leaf + headers: 52 / 52 MATCH or RELOCATION_MATCH with PASS`. 22 rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.

The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_LEFT3: 52 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=18; gained 0`. The 7b line of finish.log links one object per row.

6b, read with the texts of this kit in the tree (logs/newself_scan.log):

```
strong-definition pre-check: 52 row objects, 313 self hits compiled, 0 clashes, 1 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
selection-change check (tools02g): 0 symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves
new-self check (S2_CST-2): 3 new selves (0 homes define no copy, 0 anonymous-namespace), 186 candidate objects read (52 landed compiled, 0 not compilable), 29 define the self: 5 identical pick-any copies, 0 T3 pick-any debt, 24 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
```

`orphans: 1` in finish.log comes from orph.py, which reads the shared cache of older objects: 0x0092A220 held `CInterfaceMap::LowerBound` there. Its object at this head does not, and the gate's own orphan_check.py, which compiles the rows, ends with 0 (logs/orphan_check.txt).

After the build C_ONE_LEFT4 (1a566b6d20) and C_USED_1 (2096d0f2d3) landed. Neither shares a stage file with this kit; C_USED_1 shares no row and no header. The checks above ran at b806cadb10. The 41 row texts that changed since then were compiled at 2096d0f2d3, with and without the kit's four headers: no object differs, and none defines or names one of the deleted spellings or one of this kit's names (logs/new41.py, .log).

## Not checked

- The full gate was not run.
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the rows in MODEL_TESTS.tsv. The game was not run.
- Nothing but the 41 objects was read at 2096d0f2d3: no 6b, no link, no header proof there.
- The full object set is from 4390cc42b0, older than this head.

## Landing

- Queue subject: `land: CodaContext.cpp is one unit, and ten more addresses end with one name`
- Body: `CCodaContext::SetError and the seven functions that have it in place stand in one file, as in the sound library. vector<float>'s copy constructor, two growth functions of sea body lists and seven helpers have one name each, and the copy constructor of COpinionSet no longer shares an address with that of vector<float>. Seventeen copies that no own function reaches keep another form that does the same. No own function changes a byte.`
