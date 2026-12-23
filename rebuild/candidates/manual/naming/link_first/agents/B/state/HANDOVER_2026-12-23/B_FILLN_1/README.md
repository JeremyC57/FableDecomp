# B_FILLN_1: fourteen fill helpers, the C2DCoordI resize chain, the vectors of script object handles and other vector and deque parts take the names of their element types

Account B link-first kit (B7), from sheets FILL_N, COMBATACTION_VEC, CLOTHINGSUITPART_FIND and VECMEMBERS (28 rows), plans K3_7 (17 rows) and K3_7B (4 rows), and four rows that these need (0x00CD2AE2, 0x00CD3E7B, 0x00CDBC50, 0x00F37970). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_FILLN_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the CompilerFlags and Compiler entries of `CATALOG_EDITS.tsv` (never pushed, dropped after the build). Gated at __GATED__.

**Problem.** Each of these rows is one instance of an STLport (or, in libpk, a VC7.1) template, but the source used a stand-in: `Fill_n_unsigned_long`, `fill_C3DClothQuad`, `Uninit_copy`, `CArrayPair::resize` and others, several of them at up to six addresses. The callers bind the real instance, so a link finds no body for them, or one stand-in for all.

**Rows (53)**

| Row | Now | Source |
|---|---|---|
| 0x0046420B 0x00465A57 0x00466F54 0x00467445 0x004699C9 0x0046B81D 0x0046CCFC 0x00479875 0x0047A6E7 0x004E887D 0x004EA0E3 0x004EB5BB | `std::uninitialized_fill_n` of EWeaponClass, CDefString, CBrainUpdateZone, CBrainBehaviour, ECreatureGeneratorGenerateType, CMusicEntry, EActionRegisteredType, COpinionDeedReactionDef, CAbilityTrackDef, EVillageTaskType, NParticleAttachment::CParticleAttachmentInfo, CExplosionRing | the only caller of each, `_M_fill_insert` of that vector |
| 0x00513A00, 0x00B28F60 | `std::__uninitialized_fill_n` of CWorldMap::CPlayerPositionInfo, CCamera | the callers 0x00515720, 0x00B29840 |
| 0x0049D380 | `CCamera::CCamera(const CCamera&)`, name unchanged, compiler-generated form | see below |
| 0x00B82CC0, 0x00B95F60 | `std::__uninitialized_copy` of CCountedPointer<CParticleSimulation> and of the counted pointer of 0x00B97CB0 | their callers |
| 0x008B2140, 0x008B2580 | `std::__copy`, `std::__uninitialized_copy` of CCombatAction | 0x008B3180 |
| 0x008B3180 | `vector<CCombatAction>::operator=`, name unchanged; the two helpers are declared, not defined | |
| 0x005BA7F9, 0x005B43A2 | `std::find` of EClothingSuitPart; its caller CTCInventoryClothing::AddClothingToThing | the caller; the callee 0x005BA30D |
| 0x00656FAB, 0x00656A40 | `vector<C2DCoordI>::resize(n, x)`, `_M_fill_insert` | 0x00652F0A, 0x00657069; the callee 0x00618550 |
| 0x0059AB7C | `_Vector_base` constructor of the vector of CCountedPointer<NUISystem::CComponent> | 0x0059AE54 |
| 0x0040E130, 0x0040F470 | `_Deque_base<ETutorialCategory>::_M_destroy_nodes` and destructor | the landed 0x00412210 |
| 0x00C29580 | `vector<PKCHandleBasedMemoryPool::CHeader*>::_Ufill` | its only caller 0x00C295B0 |
| 0x00CD25E8, 0x00CD2613, 0x00CD26D7, 0x00CD2AFD, 0x00CD325F, 0x00CD3A79 | `std::__uninitialized_copy`, `__uninitialized_fill_n`, `uninitialized_fill_n`, `fill`, and `_M_clear` and `push_back` of `vector<CScriptGameResourceObjectScriptedThingBase>` | their callers 0x00CD36DF and 0x00CD378D of the same vector; `push_back`: Ego_r.pdb and FableWin.pdb |
| 0x00CD2E65, 0x00CD2E90, 0x00CD3D0B | `std::__uninitialized_copy`, `__uninitialized_fill_n`, and `_M_clear` of `vector<CScreenFilterSThingByPass>` | their caller 0x00CD3DCD |
| 0x00D34EC0 | `std::_Construct` of CFireHeartPatternDef | its caller 0x00D35020 |
| 0x00F37AD0 | `std::__uninitialized_fill_n` of CGPUScratchBufferTextureManager::CResourceEntry | its caller 0x00F381F0 |
| 0x00CD36DF, 0x00CD378D, 0x00CD3DCD, 0x00D35020, 0x00F381F0, 0x00CBFB7D | names unchanged: these callers ran copies of their own of the functions above that differ from retail's; they call the homes' names now and their copies are equal | |
| 0x00CD2AE2, 0x00F37970, 0x00CDBC50 | names unchanged, compiler-generated form: the copy constructors of `CScreenFilterSThingByPass` and `CGPUScratchBufferTextureManager::CResourceEntry`, and `~TeleportData` | see below |
| 0x00CD3E7B | `vector<CScreenFilterSThingByPass>::push_back`, name unchanged, on the shared headers: its own copy of 0x00CD2AE2 had 30 bytes (`optimize("y", off)`), now the home's 27 | |
| 0x00CDC000 | `std::__destroy_aux` of `CQ_AmbushTradersScript::TeleportData` | its caller 0x00CDD0D0 |
| 0x00CDD0D0, 0x00F0D600, 0x00F0C140 | names unchanged: `~vector` and `_M_clear` of `vector<TeleportData>` call 0x00CDC000 out of line on the shared headers (at HEAD each had a model and a copy of its own); `PhaseTwo` declares `~vector` (`extern template`), so its differing 49-byte copy goes | |

All but 0x0059AB7C, 0x005B43A2 and 0x008B3180 are explicit instantiations of the shared headers now (stlport/fable_containers.h, stlport/fable_deque.h, for 0x00C29580 the compiler's own <vector>).

**0x0049D380, compiler-generated copy constructor (rule of 2026-12-19, extended to copy constructors 2026-12-22).** The four conditions:
1. PDB flag. The type records of CCamera in Ego_r.pdb and in FableWin.pdb both read: `CCamera void (const CCamera&) [COMPGEN]`, and `[user]` for the other three constructors, `(const C3DVector&, const C3DVector&, const C3DVector&, float, float)`, `(const C3DVector&, const C3DVector&, float, bool)` and `()`.
2. Retail bytes: 97 bytes, a memberwise copy; no vftable is stored and nothing is called.
3. The implicit form from engine/CCamera.h is a MATCH; comdat_cmp calls it identical to HEAD's written body except for the selection.
4. The name is the PDBs'.
0x00B28F60 needs it: retail expands the constructor in the fill loop, so the class cannot declare it out of line, and the row's object then holds a copy.

**0x00CD2AE2, 0x00F37970 and 0x00CDBC50, compiler-generated (same rule).** The four conditions, for each:
1. PDB flag. The type records of the three classes in Ego_r.pdb and in FableWin.pdb both read `[COMPGEN]` for the function: `CScreenFilterSThingByPass void (const CScreenFilterSThingByPass&)`, `CResourceEntry void (const CGPUScratchBufferTextureManager::CResourceEntry&)`, `~TeleportData void ()`.
2. Retail bytes: a memberwise copy (27 bytes, and the eleven words of `CResourceEntry`) and a member-by-member destructor (64 bytes). None stores a vftable.
3. The implicit form matches retail; each row is a thin row of the row whose object emits it (0x00CD2E65, 0x00F37AD0, 0x00CDC000).
4. The names are the ones the rows had.
At HEAD each was written out and strong, which clashes with the copies that the rows above hold.

**Flags.** Seventeen rows get `/Gr` in the catalog: the helpers are `__fastcall` in retail, as their callers bind them. 0x00C29580 gets `/EHsc /Gr /MD` and `Compiler = rtm-vs2003`, as the landed 0x00C28E50 of the same vector has them: the `<vector>` of the lane's default toolset has a `_Ufill` that returns nothing.

**Headers.** Three add-only opt-ins, off by default, no layout change:
- engine/CFireHeartPatternDef.h, `FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY`: leaves the copy constructor undeclared, for 0x00D34EC0, which expands it.
- engine/CScriptGameResourceObjectScriptedThingBase.h, `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY`: the copy constructor 0x00905330 declared only, as 0x00CD25E8 and 0x00CD2613 call it.
- engine/CQ_AmbushTradersScript.h, `FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_TELEPORTDATA_IMPLICIT_DTOR`: leaves the destructor of `TeleportData` undeclared, for 0x00CDC000, which expands it.

**Class table.** 0x00D34EC0 stores the CFireHeartPatternDef table 0x012CCC50, so its copy of the deleting destructor (slot 0, 0x00D34F60, 30 bytes, equal to retail) is booked in `NOHOME_BOOK.tsv`.

**Home changes, strong -> pick-any (rule 3).** Thirty-three template instances and the four compiler-generated functions 0x0049D380, 0x00CD2AE2, 0x00CDBC50, 0x00F37970. Homes: 0x0040E130, 0x0040F470, 0x0046420B, 0x00465A57, 0x00466F54, 0x00467445, 0x004699C9, 0x0046B81D, 0x0046CCFC, 0x00479875, 0x0047A6E7, 0x0049D380, 0x004E887D, 0x004EA0E3, 0x004EB5BB, 0x00513A00, 0x005BA7F9, 0x00656FAB, 0x008B2140, 0x008B2580, 0x00B28F60, 0x00B82CC0, 0x00B95F60, 0x00CD25E8, 0x00CD2613, 0x00CD26D7, 0x00CD2AFD, 0x00CD2E65, 0x00CD2E90, 0x00CD325F, 0x00CD3A79, 0x00CD3D0B, 0x00D34EC0, 0x00CDC000, 0x00CD2AE2, 0x00CDBC50, 0x00F37970 (37).

**Order.** 0x00CBFB7D is in B_CALLERNAMES_4 too, which lands first: this text is that one plus the two `_M_clear` declarations.

**Copies.** `logs/ALLCOPIES.txt`. These copies differ from the retail body of their home (one.py's NEQ lines of every kit row); all are pick-any, stand at HEAD under the same names and are byte for byte HEAD's own:
- 0x005B43A2, called by its own code: `GetSubDef<CHeroSuitDef>` (24 bytes, home 0x005935C4), `GetSubDef<CAppearanceModifierDef>` (24, home 0x0057FF92), `GetDef<CThingBaseDef>` (24, home 0x0042AF3C), `LowerBound` of the interface map (61, home 0x0040F020). Not called: `_List_iterator_base::_M_incr` (7, home 0x0041C7A0) and `operator!=` (18, home 0x0041C7C0), `~CDefPointer<const CHeroSuitDef>` (23, home 0x004D99EF).
- 0x00656A40, called by its own code: `fill`, `__copy_backward`, `__uninitialized_fill_n`, `__uninitialized_copy` of C2DCoordI (33, 49, 38, 40 bytes; homes 0x00654E67, 0x00654EF4, 0x00612860, 0x00612830). The helpers must be visible in this unit, or the empty tag gets a stack slot of its own.
- 0x008B3180, called by its own code: `__destroy_aux` of CCombatAction (35, home 0x008B3010). Its two other helper copies are gone.
- 0x00CBFB7D: called 0x004038C0 (34), 0x00401400 (42), 0x004115A0 (20), 0x004BAA30 (20), 0x007ADAF0 (41), 0x007E70E0 (44), 0x00429950 (58), 0x008AC2A0 (50), 0x0042A990 (37), 0x007E72A0 (26), 0x007E74D0 (25), 0x004AA220 (17), 0x008AA8E0 (38), 0x00905330 (39), 0x0040F020 (61), 0x00CD2B86 (73), 0x007ACC90 (73), 0x00414EA0 (28), 0x008AB1E0 (23), 0x00433530 (181), 0x00CD36DF (183), 0x00CD3DCD (183), 0x00CD2A71 (95), 0x0042B467 (73), 0x009AB5D0 (73), 0x008ACA50 (38), 0x008ABD10 (33), 0x0044BFF0 (56), 0x0049B760 (39), 0x00410DE0 (31), 0x008AC970 (38), 0x007ADB30 (20), 0x007ADB50 (23), 0x008AC9D0 (57), 0x008AD5F0 (187), 0x004408A0 (142), 0x00CBF9DE (209), 0x00CBFACA (168), 0x00515700 (20), 0x00CD3D2E (119), 0x008ADF90 (56), 0x008AD5C0 (11), 0x00568850 (49), 0x007ADD10 (25), 0x008ADF10 (100), 0x00CD3A16 (103), 0x009EF360 (20), 0x0066E370 (190), 0x0066E630 (55), 0x00CD3228 (57); not called 0x006E70A0 (34), 0x007E7520 (28), 0x0042AAB3 (16), 0x00CD3699 (5), 0x004118C0 (8), 0x007ADD50 (5)
- 0x00F0C140: not called 0x004AB130 (30), 0x004115A0 (20)
No PK_DEBT line. __OUTSIDE__

**Names.** 0x0049D380 is in both PDBs. The others have DESCRIPTIVE lines (one source, the callers' binding): the PDB builds use another vector, so no PDB lists STLport's instances. The pointed-to class of 0x00B95F60 is not known; it keeps the placeholder that its landed callers use.

**Left.** The vector helpers of `NThingMap::CThingMapCell` (0x0085DE40, 0x0085E3E0, 0x0085E440, 0x0085EBB0 and four more) are not in this kit: 0x0085D180 calls its own copies of 0x0085E470 (74 bytes against 66) and 0x0085EBB0 (312 against 308), and a rewrite of 0x0085D180 that cures both makes seven other copies differ.

**EXPECTED_MOVES (__NM__).** __MOVES__

New local class: CElementName in 0x00513A00 only gives the element class, which is protected in CWorldMap, a name the instantiation can use; no object of it exists.

**Tests.** 0x0040E130, 0x004699C9 and 0x00656FAB: the tests at HEAD called the stand-in names; they make the same checks through the real ones. 0x0040E130 and 0x00656FAB use the shared headers, 0x004699C9 links the row's object. The other tests are unchanged.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_FILLN_1, the fill, copy and resize helpers of the vectors and deques take the names of their elements, 53 rows
- Body: 53 rows, three add-only opt-ins in shared headers; /Gr for 17 rows, the libpk row takes the compiler of its landed neighbour.
