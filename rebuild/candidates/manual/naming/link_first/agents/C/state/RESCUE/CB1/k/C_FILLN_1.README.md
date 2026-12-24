# C_FILLN_1: fourteen fill helpers, the C2DCoordI resize chain, the vectors of script object handles and other vector and deque parts take the names of their element types

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_FILLN_1). Every row was graded again on the newest text. 0x005BA7F9 and 0x005B43A2 of the draft are account A's and are not in this kit.

**Problem.** Each of these rows is one instance of an STLport (or, in libpk, a VC7.1) template, but the source used a stand-in: `Fill_n_unsigned_long`, `fill_C3DClothQuad`, `Uninit_copy`, `CArrayPair::resize` and others, several of them at up to six addresses. The callers bind the real instance, so a link finds no body for them, or one stand-in for all.

**Rows (50)**

| Row | Now | Source |
|---|---|---|
| 0x0046420B 0x00465A57 0x00466F54 0x00467445 0x004699C9 0x0046B81D 0x0046CCFC 0x00479875 0x0047A6E7 0x004E887D 0x004EA0E3 0x004EB5BB | `std::uninitialized_fill_n` of EWeaponClass, CDefString, CBrainUpdateZone, CBrainBehaviour, ECreatureGeneratorGenerateType, CMusicEntry, EActionRegisteredType, COpinionDeedReactionDef, CAbilityTrackDef, EVillageTaskType, NParticleAttachment::CParticleAttachmentInfo, CExplosionRing | the only caller of each, `_M_fill_insert` of that vector |
| 0x00513A00, 0x00B28F60 | `std::__uninitialized_fill_n` of CWorldMap::CPlayerPositionInfo, CCamera | the callers 0x00515720, 0x00B29840 |
| 0x0049D380 | `CCamera::CCamera(const CCamera&)`, name unchanged, compiler-generated form | see below |
| 0x00B82CC0 | `std::__uninitialized_copy` of CCountedPointer<CParticleSimulation> | its callers |
| 0x008B2140, 0x008B2580 | `std::__copy`, `std::__uninitialized_copy` of CCombatAction | 0x008B3180 |
| 0x008B3180 | `vector<CCombatAction>::operator=`, name unchanged, on the shared headers now; its local vector is gone | |
| 0x00656FAB, 0x00656A40 | `vector<C2DCoordI>::resize(n, x)`, `_M_fill_insert` | 0x00652F0A, 0x00657069; the callee 0x00618550 |
| 0x0059AB7C | `_Vector_base` constructor of the vector of CCountedPointer<NUISystem::CComponent> | 0x0059AE54 |
| 0x0040E130, 0x0040F470 | `_Deque_base<ETutorialCategory>::_M_destroy_nodes` and destructor | the landed 0x00412210 |
| 0x00C29580 | `vector<PKCHandleBasedMemoryPool::CHeader*>::_Ufill` | its only caller 0x00C295B0 |
| 0x00CD25E8, 0x00CD2613, 0x00CD26D7, 0x00CD2AFD, 0x00CD325F, 0x00CD3A79 | `std::__uninitialized_copy`, `__uninitialized_fill_n`, `uninitialized_fill_n`, `fill`, and `_M_clear` and `push_back` of `vector<CScriptGameResourceObjectScriptedThingBase>` | their callers 0x00CD36DF and 0x00CD378D of the same vector; `push_back`: Ego_r.pdb and FableWin.pdb |
| 0x00CD2E65, 0x00CD2E90, 0x00CD3D0B | `std::__uninitialized_copy`, `__uninitialized_fill_n`, and `_M_clear` of `vector<CScreenFilterSThingByPass>` | their caller 0x00CD3DCD |
| 0x00D34EC0 | `std::_Construct` of CFireHeartPatternDef | its caller 0x00D35020 |
| 0x00F37AD0 | `std::__uninitialized_fill_n` of CGPUScratchBufferTextureManager::CResourceEntry | its caller 0x00F381F0 |
| 0x00CD36DF, 0x00CD378D, 0x00CD3DCD, 0x00D35020, 0x00F381F0 | names unchanged: these callers ran copies of their own of the functions above that differ from retail's; they call the homes' names now | |
| 0x00CD2AE2, 0x00F37970, 0x00CDBC50 | names unchanged, compiler-generated form: the copy constructors of `CScreenFilterSThingByPass` and `CGPUScratchBufferTextureManager::CResourceEntry`, and `~TeleportData` | see below |
| 0x00CD3E7B | `vector<CScreenFilterSThingByPass>::push_back`, name unchanged, on the shared headers: its own copy of 0x00CD2AE2 had 30 bytes (`optimize("y", off)`), now the home's 27 | |
| 0x00CBFB7D | `RunCutsceneMacro`, name unchanged: declares `_M_clear` of the two vectors of 0x00CD325F and 0x00CD3D0B, so that it holds no differing copies of them | see "Used copies" and "Open work" |
| 0x00CDC000 | `std::__destroy_aux` of `CQ_AmbushTradersScript::TeleportData` | its caller 0x00CDD0D0 |
| 0x00CDD0D0, 0x00F0D600, 0x00F0C140 | names unchanged: `~vector` and `_M_clear` of `vector<TeleportData>` call 0x00CDC000 out of line on the shared headers (at HEAD each had a model and a copy of its own); `PhaseTwo` declares `~vector` (`extern template`), so its differing 49-byte copy goes | |

All but 0x0059AB7C are explicit instantiations of the shared headers now (stlport/fable_containers.h, stlport/fable_deque.h, for 0x00C29580 the compiler's own <vector>).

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

**Flags.** Sixteen rows get `/Gr` in the catalog: the helpers are `__fastcall` in retail, as their callers bind them. 0x00C29580 gets `/EHsc /Gr /MD` and `Compiler = rtm-vs2003`, as the landed 0x00C28E50 of the same vector has them (for the build one local commit held these flag lines, because the builder reads flags from the committed catalog; it was never pushed and is dropped, and pre-check and gate ran on plain FullDecomp-C): the `<vector>` of the lane's default toolset has a `_Ufill` that returns nothing.

**Headers.** Three add-only opt-ins, off by default, no layout change. The edits keep each header's line count, because the shared asserts have line numbers in their names; so no row outside the kit compiles to a different text:
- engine/CFireHeartPatternDef.h, `FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY`: leaves the copy constructor undeclared, for 0x00D34EC0, which expands it. The type records of the class in Ego_r.pdb and in FableWin.pdb both flag both constructors, the destructor and `operator=` as made by the compiler (attribute 0x103, 0x107 for the virtual destructor).
- engine/CScriptGameResourceObjectScriptedThingBase.h, `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY`: the copy constructor 0x00905330 declared only, as 0x00CD25E8 and 0x00CD2613 call it. It is not left undeclared: the header has the same switch for the constructor, the destructor and the assignment.
- engine/CQ_AmbushTradersScript.h, `FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_TELEPORTDATA_IMPLICIT_DTOR`: leaves the destructor of `TeleportData` undeclared, for 0x00CDC000, which expands it. Both PDBs flag it, both constructors and `operator=` as made by the compiler (0x103).

**Class table.** 0x00D34EC0 stores the CFireHeartPatternDef table 0x012CCC50, so its copy of the deleting destructor (slot 0, 0x00D34F60, 30 bytes, equal to retail) is booked in `NOHOME_BOOK.tsv`.

**Home changes, strong -> pick-any (rule 3).** Thirty-one template instances and the four compiler-generated functions 0x0049D380, 0x00CD2AE2, 0x00CDBC50, 0x00F37970. Homes: 0x0040E130, 0x0040F470, 0x0046420B, 0x00465A57, 0x00466F54, 0x00467445, 0x004699C9, 0x0046B81D, 0x0046CCFC, 0x00479875, 0x0047A6E7, 0x0049D380, 0x004E887D, 0x004EA0E3, 0x004EB5BB, 0x00513A00, 0x00656FAB, 0x008B2140, 0x008B2580, 0x00B28F60, 0x00B82CC0, 0x00CD25E8, 0x00CD2613, 0x00CD26D7, 0x00CD2AFD, 0x00CD2E65, 0x00CD2E90, 0x00CD325F, 0x00CD3A79, 0x00CD3D0B, 0x00D34EC0, 0x00CDC000, 0x00CD2AE2, 0x00CDBC50, 0x00F37970 (35).

**Used copies that differed at HEAD or in B's draft, and their cures.** The rule: a used copy stays only when Fable.exe has that form.

| Row | Copies | Cure |
|---|---|---|
| 0x00656A40 `vector<C2DCoordI>::_M_fill_insert` | `fill`, `__copy_backward`, `__uninitialized_fill_n`, `__uninitialized_copy` of C2DCoordI (33, 49, 38, 40 bytes; homes 0x00654E67, 0x00654EF4, 0x00612860, 0x00612830) | the four bodies stand in the row as explicit specializations, each under the optimize setting of its home. They are scaffolding and marked so: the bodies are STLport's, and as templates they would follow the setting at the end of the file. They must be visible in this unit, or the empty tag gets a stack slot of its own |
| 0x008B3180 `vector<CCombatAction>::operator=` | `__destroy_aux` of CCombatAction (35 bytes, home 0x008B3010) | the shared headers with existing opt-ins, as the landed 0x006F3C20 has them |
| 0x00CBFB7D `RunCutsceneMacro` | `_M_clear` of the vectors of CScriptGameResourceObjectScriptedThingBase and CScreenFilterSThingByPass (38 and 28 bytes, homes 0x00CD325F and 0x00CD3D0B with 35); the `_M_insert_overflow` copies of the row call them. The homes get these names with this kit, so the copies count from now on | two declarations (`template<> void std::vector<X>::_M_clear();`) beside those that the row already has for `~vector` of the same classes. The row's own function stays identical (comdat_cmp) |
| 0x00F0C140 `CQ_AmbushTradersScript::PhaseTwo` | `~vector` of `vector<TeleportData>` (49 bytes, home 0x00CDD0D0) | declared only (`extern template`), so the row calls the home |

The other used copy that 0x00F0C140 had, `CScriptThing::IsAlive`, was cured by the landed kit C_STHINGDTOR_2; this kit is made on that text.
NONAME lines of the used-copies check for the kit's own rows: two, both in 0x00CBFB7D and at HEAD already, open: its copies of 0x0043019F and 0x00CD365E call tree constructors whose homes 0x00430022 and 0x00CD2D61 still have stand-in names. No other row has one. At HEAD 0x00CD3A79 called a name without a home for 0x00CD325F; the kit gives that row the called name.

**Open work: the other differing copies of 0x00CBFB7D `RunCutsceneMacro`.** B's draft rewrote the row; the kit adds the two declarations above and nothing else. Its object runs 52 more copies that differ from homes which have their names already; the kit leaves them as they are. In trials for this kit 45 of them went (declarations, existing opt-ins, explicit specializations). In the best form the row's own function is equal and these stay: `??_H` (home 0x004038C0) and `??_I` (0x00401400), the compiler's array helpers, which this file emits for size; `operator--` of the set<CCharString> iterator (0x004AA220), `map<int, CCharString>::operator[]` (0x00CD3A16) and `_M_insert_overflow` (0x00CD36DF). The switches that cure the last two (the ones of the row 0x00CD3A16 itself) change the row's own function. So the rest waits for a kit of its own.
It holds one plain fault: its copy of `CSExtractParameterList` (0x00CBFACA) computes `current + ((const char*)text)[i]` as pointer arithmetic, because `operator+(CCharString, char)` 0x0099F7A0 is not declared there. The existing opt-in `FABLE_RETAIL_CCHARSTRING_CONCAT_CHAR_PASS30` cures it.

**Copies that differ and that nothing uses.** 0x00F0C140 holds `CBasicString<char>::operator==(const char*)` (home 0x004115A0); it calls the shared `Compare` where the home calls the same function by another name. The copy is at HEAD already and the kit does not change it. Leaving 0x00CBFB7D aside, no other used or unused copy of the kit's rows differs from its home. 0x00CBFB7D still has 52 used and five unused ones, all of them as at HEAD (see "Open work").

**Copies outside the kit (step 6b).** The home 0x0049D380 goes from strong to pick-any and stands also in the landed object of 0x00B2AA70; the home 0x00F37970 goes the same way and stands also in those of 0x00F37CC0 and 0x00F37F60. All three copies are identical to the homes (comdat_cmp). No copy outside the kit differs.

**Names.** 0x0049D380 is in both PDBs. The other new names are instances of std templates and need no descriptive line; their source is the callers' binding, because the PDB builds use another vector and list none of STLport's instances.

**Left.** The four rows of the vector of CCountedPointer<CEngineSceneGrid> that a draft of this kit had (0x00B95F60, 0x00B96760, 0x00B97CB0, 0x00B97E90) are not in it. With the right name for 0x00B97CB0 (`_M_insert_overflow`, 218 bytes) the landed 0x00B94540 would hold a differing copy of it (318 bytes): the compiler writes an out-of-line `push_back` there, which nothing calls, and that one calls the copy. They wait for a kit with 0x00B94540 and with 0x00B95FA0, the fifth row of that vector.

The vector helpers of `NThingMap::CThingMapCell` (0x0085DE40, 0x0085E3E0, 0x0085E440, 0x0085EBB0 and four more) are not in this kit: 0x0085D180 calls its own copies of 0x0085E470 (74 bytes against 66) and 0x0085EBB0 (312 against 308), and a rewrite of 0x0085D180 that cures both makes seven other copies differ.

**Names closed.** EXPECTED_MOVES.tsv: 47 moves. 37 rows and callees go to agree_std (35 from split_unknown, one from standin, one from agree_unverified), eight to agree_pdb (among them the class table 0x012CCC50 and the called constructor 0x00905330), 0x00CD2725 to agree_descriptive and 0x005790FC to agree_unverified. None is lost.

**LEFT.tsv.** Empty.

**Signatures.** pdb_sig_check.py on all new names: three hits, all members of std::vector: `resize` with a value (0x00656FAB), `erase` (0x00515C20) and `push_back` (0x00CD3E7B). The PDBs have the members of a newer library, with iterator classes and rvalue references; Fable.exe has STLport's forms.

New local class: CElementName in 0x00513A00 only gives the element class, which is protected in CWorldMap, a name the instantiation can use; no object of it exists.

**Tests.** 0x0040E130, 0x004699C9 and 0x00656FAB: the tests at HEAD called the stand-in names; they make the same checks through the real ones. 0x0040E130 and 0x00656FAB use the shared headers, 0x004699C9 links the row's object. The other tests are unchanged. All 50 pass.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself. Two are new: CElementName (see above) and `Emit` in 0x00F37AD0, a template with one static function that emits the instantiation, because CResourceEntry is private in its class. No object of either exists.

**Gate.** The full gate passed on FullDecomp-C ea227d9aea; stage sha d4ee6b7e1a65ae96c2d91e2382ee54b455aaf2f3.

## Landing

- Queue subject: land: 50 rows, fill, copy and resize helpers of vectors and deques take the names of their element types
- Body: the helpers stood on stand-in names, several of them at up to six addresses, so a link found no body for their callers' calls, or one stand-in for all. They are instances of the shared STLport headers now. The function of every row equals Fable.exe. Three add-only opt-ins in shared headers, all off by default; /Gr for 16 rows; 0x00C29580 takes the compiler and flags of its landed neighbour 0x00C28E50. Four rows no longer run copies that differ from retail's. Built from account B's hand-over.
