# C_NCURE_18: speed copies called where Fable.exe has size copies (and the reverse), part 18: interface, inventory and map screens, 66 rows

Account C link-first kit, from the order on called copies, part 18. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **13 calls go by the right name to a home whose row still has a stand-in or twin name** (step calltgt; the lines are in CALLTGT_OK.txt). The bytes of the two are equal in every case; the homes are outside this kit and stand in the orders of later kits: 0x00412970 (C_NMIX_13), 0x0043E060 and 0x00477428 (C_NMIX_24), 0x005BB4E6 (C_NTEXT_8), 0x005BBDCC (C_NTEXT_2), 0x005F9495 (C_NMIX_14), 0x006698D0 (C_NMIX_12), 0x0066E5A0 (C_NMIX_4).
- **Measured against Fable.exe, on the built objects:** `EXE C_NCURE_18 rows 66 equal to Fable.exe 66 other bytes 0 other target 0`; `RETAIL rows 66 EQUAL 66`.
- **Called copies that differ from Fable.exe: 194 at HEAD, 11 now. Unused ones: 173 at HEAD, 80 now.** The 11 that stay are as at HEAD:
  - 0x00532D90, `CObserver`'s deleting destructor 0x0052E2F0 (97 bytes).
  - 0x00531EC0, `~_List_base<CComponent*>` 0x0042ABCA and the copy constructor of `CDeletion` 0x0042CD84.
  - 0x00A8B990: three STLport functions of `CCharString` and `bool` (0x0057FCDD, 0x00451583, 0x00433530). 0x00AE3920: five functions of the arrays of `C3DGroup2` and `C3DVertexBlend2` (0x00AE6690, 0x00AE7FE0, 0x00AE80F0, 0x00AE81F0, 0x00AE83D0). Both rows joined for another copy (below); their other copies are open work of a later kit.
  For `CObserver` sixteen forms were tried (specializations built for speed, `inline_depth` round the class or the row, the destructor behind the class). One text of `~CObserver` cannot be expanded in one place and called in the other.
- **The file tc_inventory_abilities.cpp is left for a later kit.** 0x005EEFF2, 0x005F4C8F and 0x005F519F of the order keep the text of HEAD. They are cured as one file with eight functions, but three of these (GetAbilityPDef 0x005EDFD9, GetAbilityLevel 0x005EDE93, GetCategory 0x005EDE37) are also defined in the files of 0x005F1B10 and 0x005EE99D, and all have to become one file in the same step.
- **Other thin rows.** 0x00535AB0, 0x00535AC0 and 0x00535C10 are thin rows of the constructor 0x005334A0.
- **0x004E7683 joined, a thin row of the constructor 0x004E6D17:** it is the compiler's deleting destructor `??_GCTCLightningNode@@UAEPAXI@Z`, slot 0 of the class table 0x0124337C (at HEAD a free function with a made-up name). 0x004E6D17 writes that table and with it this function. FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE gives the shared class its seven own virtuals; without it no byte of the row differs, but seven slots of the table name functions of CTCBase.
- **0x005BACEC joined for its name:** it is `_Rb_tree::_M_lower_bound` of `map<EClothingSuitPart, bool>`, STLport's function (at HEAD a free function `RBTree_FindNode_Dup` with structs of its own). The rows 0x005B76D1 and 0x005B8743 use the shared map now, and the copy of its `operator[]` 0x005BBC4E in their objects calls 0x005BACEC by the library's name. The row is one explicit instantiation from stlport/fable_map.h, like its twin 0x005BAC73 for the map of longs. No PDB has this instance (DESCRIPTIVE.tsv).
- **0x005BBC4E and 0x005BBB7D joined with it:** `operator[]` and the insert with a hint of the same map. At HEAD each has a map class of its own, with short names for the functions it calls, so 0x005BACEC and 0x005BBB7D would have had two names. Both stand on stlport/fable_map.h now, and every home has one name. The name of 0x005BBC4E is in FableWin.pdb; 0x005BBB7D is STLport's function; no PDB has this instance.
- **Inline control in the text of 0x005BBC4E: `__declspec(noinline)` on `map<EClothingSuitPart, bool>::insert`.** Fable.exe calls this function there (0x005BBC83 -> 0x005BBB7D). The row needs /d2inlS20, as 0x005BAF06 does: without it its copy of `_M_create_node` has 32 bytes and not 34. With it the compiler expands insert into the row as well. HEAD's text had the same control on a stand-in of insert that did not insert; the function under it is STLport's now.
- **0x00535C10 calls the destructor by its real name:** it is the compiler's deleting destructor of `NUISystem::CComponent` now (at HEAD a stand-in class with `Dtor` and `ScalarDeletingDestructor`).
- **0x00A8B990 and 0x00AE3920 joined for their copy of `map<unsigned long, unsigned long>::operator[]` 0x00553E60.** At HEAD it had the 115 bytes in another order: one store (the zero of the new pair) stood two instructions too early. It moves to its place when the body of the hinted insert_unique 0x005537F0 is in sight. The other switches give the bodies that come into the object with it the bytes of their homes. Both rows call the copy; the bytes of both rows are the same as before.
- **Compiler flags:** 0x0054DF50 and 0x009FED30 get /Gr, 0x005542F0 and 0x005BBC4E get /d2inlS20 (the inlining limit). Without them the copies of 0x0054A2A0 (in 0x0054DF50), 0x00431471 (in 0x005542F0), 0x005BAF06 (in 0x005BBC4E) and 0x00485B18, 0x00485B6C, 0x00485F3A (in 0x009FED30) differ.
- **One wrong line of the tables is put right: the float 0.9.** Fable.exe has it twice. 0x01253AF0 is the compiler's literal `__real@3f666666`: ten places of five source files read it, 0x005B76D1 and 0x005B8743 among them. 0x0125FEDC is read only at 0x006E135D and 0x006E1493, in 0x006E11F0 and 0x006E13E0. All three PDBs name it as a file static: `NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE`, a constant of tcd_particle_emitter.cpp. The name tracker says `agree_unverified` for it (EXPECTED_MOVES.tsv; the literal's name counted as `agree_std`), because its list file_statics.tsv has only names that stand in two or more modules; the name is proven all the same. HEAD's tables bind the literal to 0x0125FEDC. This kit binds it to 0x01253AF0 and the constant to 0x0125FEDC; data_vas.tsv follows when it is made again at landing. For that reason 0x006E11F0 and 0x006E13E0 joined: they have the constant by its name in place of the literal, with the same bytes. The float before it, 0x0125FED8 (4.0), is `DISTANCE_TO_PLACE_PARTICLE_ATTACHED_TO_CAMERA_IN_FRONT_OF_CAMERA` in FableWin.pdb; 0x006E1620, a later row, calls it g_CameraEmitterDistance.
- **Pragmas that rows and headers have more than at HEAD, beside those of the table below:** 0x005B76D1 and 0x005B8743 each have a second `#pragma optimize("s", on)` right below engine/CVectorMap.h, whose LowerBound block ends with `optimize("", on)`; without it the called copies of 0x0041C88F, 0x0047CE87 and 0x0047CEBD differ. The new header stlport/fable_cuistate_map_size.h has `optimize("s", on)` round its bodies: without it `_M_erase` 0x0042A1B6 differs in 0x00532D90, 0x005334A0 and 0x00533720, where it is called. In stlport/fable_vector_counted_component_speed.h the new block for EClothingSuitPart has `optimize("s", on)`: without it 0x005BB4E6 differs in 0x005B76D1 and 0x005B8743.
- **Four tests check the text and not the row's object** (0x005C71AA, 0x009A3640, 0x006E11F0 and 0x006E13E0). The file of each names a variable of an unnamed namespace. VC7.1 puts a number made from the path of the source into that name, so a separate test cannot define the variable. The test therefore includes the source of the row and is one file with it. The landing tool compiles every test with /Od. The row's own code is optimised all the same: the test sets `optimize("gty")` in front of the row, and the row's own pragmas follow. Inline functions are not expanded under /Od, and /Gr is not set; so the code is near the row's and not equal to it (own functions, object of the row against object of the test: 0x005C71AA 680/720, 0x009A3640 1490/832, 0x006E11F0 490/499, 0x006E13E0 251/228 bytes).
- **The order named 65 rows.** 0x00B3BE10 landed with C_ONEFILE_3 and left this kit; eight rows joined (0x004E7683, 0x005BACEC, 0x005BBC4E, 0x005BBB7D, 0x006E11F0, 0x006E13E0, 0x00A8B990 and 0x00AE3920). 0x004321E0 keeps the text of HEAD: as a thin row of 0x004321F0 it would show that object's copy of `CParentDefClassBase::operator=` 0x00431ED0, 105 bytes, which differs from Fable.exe because the file needs the assignment forced inline (engine/CParentDefClassBase.h says why no form gives both). HEAD's object of 0x004321E0 has a wrong copy of 0x004321F0 instead (2031 bytes for 2117), which the row calls; that debt stays. 0x005954AD keeps the text of HEAD too: with the shared header it calls a copy of `CObserver`'s deleting destructor 0x0052E2F0 that still differs from Fable.exe (it calls `~_Rb_tree` where Fable.exe calls the destructor of `set<EEvent>` 0x0052E1E0). 0x005FF190 (CreateMapMarkers) keeps the text of HEAD as well: 0x0060C900 and 0x0060EEB0 define the same function, and a new name line for it needs all three in one step. 0x005EEFF2, 0x005F4C8F and 0x005F519F wait too (above). So the kit has 66 rows.
- **A header that the order names and the kit does not touch:** stlport/fable_nuisystem_list_owners.h (row 0x00531EC0). Its `__declspec(noinline)` stands inside a block that is only read `#if ... defined(_MSC_VER)` (line 5), so other compilers never see it.
- **Kept without a measured effect in these objects:** FABLE_RETAIL_STLP_VECTOR_FLOAT_COPY_CALLED in 0x00678760 (the header names its reason: Fable.exe 0x0067BCA0 calls the copy constructor) and `optimize("", on)` in 0x004E6D17 (it only ends a pair).
- **Classes of their own that stay:** the functor `RandFunc` in 0x00666EF0 and `RegionMinimapLightingMap` in 0x0066CF00; no shared header has them (localdefs.tsv). 0x00786700 uses engine/C3DSkeletalMorph.h with a new switch in place of its two local classes: the object is the same.
- **Every device this kit adds, each measured by leaving it out (own bytes, copies):**

| Device | Row | Without it |
|---|---|---|
| FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE | 0x00666EF0, 0x00785620 | called copies differ: 0x006698D0 |
| FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS | 0x00786700 | does not compile |
| FABLE_RETAIL_C3DVECTOR | 0x0063DB30 | does not compile |
| FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER | 0x0063DB30 | called copies differ: 0x0063D4A0 |
| FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER | 0x00666EF0, 0x00785620 | does not compile |
| FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ | 0x0063DB30 | own function: same length, other bytes |
| FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23 | 0x0063DB30 | called copies differ: 0x0063D4A0 |
| FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER | 0x00577AC0, 0x005A6CA1, 0x00627BE0, 0x00628000 | called copies differ: 0x0047CEBD |
| FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR | 0x0054DF50 | own function 330 bytes in place of 344 |
| FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR | 0x0054DF50 | called copies differ: 0x0054DB10 |
| FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER | 0x00544D20 | called copies differ: 0x0041C8C5 |
| FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER | 0x00532D90, 0x005334A0, 0x00533720, 0x00544D20, 0x0054DAE0, 0x0054DB10, 0x0054DF50, 0x0055FEC0, 0x00577AC0, 0x005A6CA1, 0x00627BE0, 0x00628000 | called copies differ: 0x0041C88F |
| FABLE_RETAIL_CACTION_COUNTED_DELETE_DECL_PASS26 | 0x0054DF50 | called copies differ: 0x00428D39 0x00429F43 0x0042AB1C 0x0042AB73 |
| FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE | 0x00678760 | called copies differ: 0x004538EB |
| FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILE_FILENAMEINDICES | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CCHARSTRING | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CCLICKABLE_SHARED_ACTION | 0x0054DF50 | does not compile |
| FABLE_RETAIL_CCOMBATTYPEDEF | 0x00455DFF | does not compile |
| FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES | 0x00532D90, 0x005334A0, 0x00533720 | unused copies differ: 0x00429160 0x00429B72 |
| FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA | 0x00532D90, 0x005334A0, 0x00533720 | does not compile |
| FABLE_RETAIL_CDATAOUTPUTSTREAM | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CDEFINITIONMANAGER | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY | 0x005F6A6F | called copies differ: 0x005EE3B3 |
| FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD | 0x005F6A6F | called copies differ: 0x0042B312 |
| FABLE_RETAIL_CDEFSTRINGTABLE | 0x0054DF50 | does not compile |
| FABLE_RETAIL_CDELETION | 0x00532D90, 0x005334A0, 0x00533720 | does not compile |
| FABLE_RETAIL_CDELETION_SIZE_BODIES | 0x005334A0 | own function 617 bytes in place of 629 |
| FABLE_RETAIL_CDELETION_SIZE_BODIES | 0x00533720 | own function 629 bytes in place of 641 |
| FABLE_RETAIL_CDISKFILEWIN32 | 0x009CDA70 | does not compile |
| FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS | 0x0054DF50 | does not compile |
| FABLE_RETAIL_CGAMEDEFINITIONMANAGER | 0x005F6A6F | does not compile |
| FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32 | 0x00532D90, 0x005334A0, 0x00533720 | unused copies differ: 0x004291DE 0x00429C53 |
| FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY | 0x00678760 | called copies differ: 0x004538EB |
| FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY | 0x00597228 | own function 2170 bytes in place of 2296 |
| FABLE_RETAIL_CPERSISTTRAITS | 0x00597228 | own function 2340 bytes in place of 2296 |
| FABLE_RETAIL_CPHYSICSMESH_SWEEP_TRIANGLE_PASS30 | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CPLANE_LINE | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTINFO_RANGE_CALLS | 0x004B5500 | called copies differ: 0x004BB2E0 |
| FABLE_RETAIL_CRESOURCELIST | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_IMPLICIT_DTOR | 0x004AE2A0, 0x00786700 | called copies differ: 0x004AE3B0 |
| FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS | 0x00544D20 | own function: same length, other bytes |
| FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS | 0x00544D20 | own function: same length, other bytes |
| FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS | 0x00544D20 | does not compile |
| FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE | 0x00544D20 | does not compile |
| FABLE_RETAIL_CSTRINGPARSER_DTOR_OUTOFLINE | 0x00597228 | called copies differ: 0x004046B0 |
| FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32 | 0x004AE2A0, 0x00786700 | called copies differ: 0x004A7D00 0x004AE3B0 |
| FABLE_RETAIL_CTCBASE | 0x005F6A6F, 0x00786700 | does not compile |
| FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CHOOSEACLAN | 0x0055FEC0 | does not compile |
| FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS | 0x0055FEC0 | does not compile |
| FABLE_RETAIL_CTCINVENTORY | 0x0055FEC0 | does not compile |
| FABLE_RETAIL_CTCINVENTORYABILITIES | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CTCINVENTORYABILITIES_BUTTONS | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CTCINVENTORYABILITIES_EXPRESSIONS | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNEDPC | 0x005F6A6F | does not compile |
| FABLE_RETAIL_CTCINVENTORYBASE_VTABLE | 0x0055FEC0 | does not compile |
| FABLE_RETAIL_CTCINVENTORY_OPTIONSMENU | 0x0055FEC0 | does not compile |
| FABLE_RETAIL_CTCLIGHTNINGNODE_SETTERS_DECL | 0x004E6D17 | does not compile |
| FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT | 0x00786700 | does not compile |
| FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32 | 0x00786700 | does not compile |
| FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE | 0x00785620 | called copies differ: 0x00786140 |
| FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE | 0x00666EF0, 0x00785620 | called copies differ: 0x006698D0 |
| FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_GFSQR | 0x00666EF0, 0x00785620 | called copies differ: 0x006698D0 |
| FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD | 0x0066CF00 | called copies differ: 0x0066E5A0 |
| FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_THISEND | 0x00785620 | called copies differ: 0x00786140 |
| FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET | 0x00785620 | called copies differ: 0x00786140 |
| FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE | 0x00666EF0, 0x00785620 | called copies differ: 0x006698D0 |
| FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE | 0x0066CF00 | called copies differ: 0x0066E5A0 |
| FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST | 0x004B5500 | called copies differ: 0x004B97D0 |
| FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER | 0x0058AF10, 0x005B76D1, 0x005B8743 | called copies differ: 0x0040F020 |
| FABLE_RETAIL_CWORLDMAP | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CWORLDMAP_COLLISION_CORNERS_PASS23 | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CWORLDMAP_FINDLASTUNBLOCKEDTHEME | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CWORLDMAP_FINDMAXZINCELL | 0x0063DB30 | does not compile |
| FABLE_RETAIL_CWORLDMAP_LINESEGMENT | 0x0063DB30 | does not compile |
| FABLE_RETAIL_DEF_CLASS_BASE | 0x004E6D17, 0x0054DF50, 0x005F6A6F | does not compile |
| FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW | 0x00597228 | called copies differ: 0x00485B18 |
| FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31 | 0x0066CF00 | does not compile |
| FABLE_RETAIL_PASS22_WATER_PATCH_LOAD | 0x0066CF00 | does not compile |
| FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | 0x00678760 | called copies differ: 0x00450E3A |
| FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 | 0x00550DC0, 0x009CDA70, 0x00BEC680 | called copies differ: 0x00431471 |
| FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 | 0x005B76D1, 0x005B8743 | called copies differ: 0x00592D43 0x0059400C 0x005947B6 0x005BAA1C and 1 more |
| FABLE_RETAIL_SEXPSPENDUNDO_CTOR_DECL | 0x005785B3, 0x005786B5 | called copies differ: 0x005797A4 |
| FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26 | 0x0054DF50 | unused copies differ: 0x00429FBE 0x0042AADC 0x0042B646 |
| FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND | 0x00532D90, 0x005334A0, 0x00533720 | does not compile |
| FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26 | 0x0053822B | own function 384 bytes in place of 377 |
| FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26 | 0x0058AF10 | own function 13156 bytes in place of 13048 |
| FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26 | 0x0055FEC0 | called copies differ: 0x00485DBC |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x00553E60 | called copies differ: 0x00431471 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x00AE3920 | unused copies differ: _M_create_node 0x00431471 |
| FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE | 0x0053822B, 0x0055FEC0, 0x0058AF10 | called copies differ: 0x00485DBC |
| FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL | 0x005B76D1, 0x005B8743 | called copies differ: 0x005BC080 0x005BC0A3 |
| FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE | 0x005B76D1, 0x005B8743 | called copies differ: 0x005BC080 0x005BC0A3 |
| FABLE_RETAIL_STLP_FILL_CHAR | 0x009CDA70 | own function 1247 bytes in place of 1243 |
| FABLE_RETAIL_STLP_FILL_N_FASTCALL | 0x00678760 | called copies differ: 0x004516E7 |
| FABLE_RETAIL_STLP_MAP | 0x005BBC4E | the object has no code of the row |
| FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY | 0x005B76D1, 0x005B8743 | called copies differ: 0x005BBC4E |
| FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY | 0x005BBC4E | own function: same length, other bytes |
| FABLE_RETAIL_STLP_NUISYSTEM_COMPONENT_LIST_DTOR_DEFAULT | 0x00531EC0 | own function 3658 bytes in place of 3642 |
| FABLE_RETAIL_STLP_NUISYSTEM_LIST_SIZE_OWNERS_PASS27 | 0x00531EC0 | called copies differ: 0x0042B4C3 |
| FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22 | 0x004A21F0, 0x009A3640, 0x009FED30 | does not compile |
| FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER | 0x005B76D1, 0x005B8743 | called copies differ: 0x00513A80 |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | 0x00550DC0, 0x00553E60, 0x005542F0, 0x009CDA70, 0x00BEC680 | called copies differ: 0x004294E2 |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | 0x00A8B990, 0x00AE3920 | unused copies differ: 0x004294E2 |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY_LIP_SYNC | 0x00632990, 0x00632C90, 0x00A49F60, 0x00A4A670 | called copies differ: 0x004294E2 |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | 0x00550DC0, 0x00553E60, 0x005542F0, 0x009CDA70, 0x00BEC680 | unused copies differ: 0x004292C0 |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | 0x00A8B990, 0x00AE3920 | unused copies differ: 0x004292C0 |
| FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY | 0x005B76D1 | called copies differ: 0x005BB4E6 |
| FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY | 0x005B8743 | own function: same length, other bytes |
| FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22 | 0x005BACEC | the object has no code of the row |
| FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22 | 0x005BBC4E | own bytes the same; the object has no copy of 0x005BACEC, which the row calls |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | 0x005B76D1 | called copies differ: 0x005BBC4E |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | 0x005B8743 | own function: same length, other bytes |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | 0x005BACEC | does not compile |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | 0x005BBC4E | own function 78 bytes in place of 69 |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | 0x00550DC0, 0x009CDA70, 0x00BEC680 | called copies differ: 0x00553E60 |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | 0x005B76D1, 0x005B8743 | called copies differ: 0x005BBC4E |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | 0x005BBC4E | own function: same length, other bytes |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | 0x00A8B990, 0x00AE3920 | called copies differ: 0x00553E60 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER | 0x00550DC0, 0x009CDA70, 0x00BEC680 | called copies differ: 0x00431363 0x00553E60 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER | 0x00553E60, 0x005542F0 | called copies differ: 0x00431363 0x004313E9 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER | 0x00A8B990, 0x00AE3920 | called copies differ: 0x00553E60 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26 | 0x00550DC0, 0x00BEC680 | called copies differ: 0x00431363 0x00553E60 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26 | 0x00553E60, 0x005542F0 | called copies differ: 0x00431363 0x004313E9 |
| FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26 | 0x00AE3920 | called copies differ: 0x00553E60 |
| FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 | 0x0047FE83 | called copies differ: 0x00412330 0x004125A0 |
| FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 | 0x005F6E40 | called copies differ: 0x005F9495 |
| FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE | 0x00597DF7 | called copies differ: 0x00433530 |
| FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE | 0x005F6E40 | called copies differ: 0x005F9495 |
| FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY | 0x005B76D1, 0x005B8743 | called copies differ: 0x005128B0 |
| FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE | 0x004E6D17 | called copies differ: 0x004E40A0 |
| FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE | 0x0047FE83 | does not compile |
| FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE | 0x005F6E40 | called copies differ: 0x0043336A 0x008AAC10 |
| FABLE_RETAIL_STLP_VECTOR_FLOAT_COPY_CALLED | 0x00678760 | NOTHING |
| FABLE_RETAIL_STLP_VECTOR_FLOAT_FILL_SIZE_BODY | 0x00678760 | own function: same length, other bytes |
| FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26 | 0x0047FE83, 0x00597DF7 | called copies differ: 0x00485FF3 |
| FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY | 0x0053822B, 0x0055FEC0 | called copies differ: 0x00485DBC |
| FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY | 0x0058AF10 | own function: same length, other bytes |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x005B76D1, 0x005B8743 | called copies differ: 0x0059400C 0x005BAEC4 0x005BB4E6 0x005BC0FB |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x0066CF00 | called copies differ: 0x0066E370 |
| FABLE_STLP_OUTOFLINE_UNINIT_FILL_N | 0x005B76D1, 0x005B8743 | does not compile |
| `#pragma optimize("", on)` | 0x004A21F0 | own function 2419 bytes in place of 2931 |
| `#pragma optimize("", on)` | 0x004E6D17 | NOTHING; called copies differ: 0x0048A4F0 0x004A9710 |
| `#pragma optimize("", on)` | 0x00597DF7 | called copies differ: 0x00412B20 0x00412B70 0x00433040 0x00433530 and 2 more |
| `#pragma optimize("s", on)` | 0x004A21F0 | called copies differ: 0x00485B44 |
| `#pragma optimize("y", on)` | 0x005F6793 | called copies differ: 0x005EED8C |
| `__declspec(noinline)` | 0x004A21F0 | own function 2995 bytes in place of 2931 |
| `__declspec(noinline)` | 0x005BBC4E | own function 70 bytes in place of 69 |
| `template<> FABLE_FORCEINLINE CCharString* FABLE_FASTCALL __uninitialized_copy(CCharString*` | 0x0047FE83 | called copies differ: 0x00433530 |
| `template<> inline CCharString FABLE_FASTCALL CPersistContext::GetDefaultVal<CCharString>()` | 0x00597228 | unused copies differ: 0x0040E1E0 |
| `template<> inline CCharString* vector<CCharString>::erase(CCharString* first, CCharString*` | 0x0058AF10 | called copies differ: 0x0043336A 0x008AAC10 |
| `template<> inline CDefPointer<const CLightningDef>::~CDefPointer() { Release(); }` | 0x004E6D17 | unused copies differ: 0x004D9B57 |
| `template<> inline void CDefPointer<const CLightningDef>::Release()` | 0x004E6D17 | unused copies differ: 0x004D6BC0 |
| `template<> inline void CPersistContext::Transfer<CCharString>(const char* name, CCharStrin` | 0x00597228 | called copies differ: 0x00411010 |
| `template<> inline void CPersistContext::Transfer<CWideString>(const char* name, CWideStrin` | 0x00597228 | called copies differ: 0x00411060 |
| `template<> inline` | 0x004A21F0 | called copies differ: 0x00485B44 |
| `template<> void FABLE_FASTCALL _Destroy(CCharString* first, CCharString* last);` | 0x0058AF10 | called copies differ: 0x0043336A 0x008AAC10 |
| FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_INLINE_CTOR | 0x004AE2A0 | the constructor is only declared, the object has no code of the row |
| FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY | 0x004AE2A0 | four more functions in the object: Reset 0x004A9A80, DeleteData 0x004A8260, ReleaseData and the constructor of CCPPointerInfo; own bytes the same |

## 1. What changes

66 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NCURE_18.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004E7683 | `void * CTCLightningNode_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCLightningNode::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00535C10 | `void * CComponent::ScalarDeletingDestructor(unsigned int)` | `void * NUISystem::CComponent::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BACEC | `Node * RBTree_FindNode_Dup(Tree *, int, int const *)` | `std::_Rb_tree_node<std::pair<EClothingSuitPart const, bool>> * std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<ECl...` | descriptive: one-source:caller-binding |
| 0x005BBB7D | `std::_Rb_tree_iterator<std::pair<EClothingSuitPart const, bool>> std::map<EClothingSuit...` | `std::_Rb_tree_iterator<std::pair<EClothingSuitPart const, bool>, std::_Nonconst_traits<std::pair<EClothingSuitPart const, bool>>> std::map<EClothingSuitPart, bool, std...` | STLport's `map::insert(iterator, const value_type&)` (stlport/fable_map.h); no PDB has this instance |
| 0x005BBC4E | `bool & std::map<EClothingSuitPart, bool, std::less<EClothingSuitPart>>::operator[](EClo...` | `bool & std::map<EClothingSuitPart, bool, std::less<EClothingSuitPart>>::operator[](EClothingSuitPart const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00532D90 | `NUISystem::CComponent::~CComponent(void)` | 0x00535C10 |
| 0x005BB85A | `std::_Rb_tree_iterator<std::pair<EClothingSuitPart const, bool>, std::_Nonconst_traits<std::pair<EClothingSuitPart co...` | 0x005BBB7D |
| 0x0125FEDC | `_NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE` | 0x006E11F0, 0x006E13E0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0054DF50 - -> /O2 /Oy /W3 /Gr, 0x005542F0 - -> /O2 /Oy /W3 /d2inlS20, 0x009FED30 - -> /O2 /Oy /W3 /Gr, 0x005BBC4E - -> /O2 /Oy /W3 /d2inlS20.

**Not a plain rename.** The objects of these rows held copies of functions of other addresses that the row calls and that differ from Fable.exe (194 at HEAD, 11 now), so that a program linked from them would call code Fable.exe does not have. The kit has 66 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F83C | `NUISystem::CActionParam` | 1 | 1 | 0, 1 | 1 | 0 | 19 rows |
| 0x0122F844 | `NUISystem::CActionParamULONG` | 1 | 1 | 0, 1 | 1 | 0 | 0x00544D20 0x0058AF10 0x00592495 |
| 0x012366F4 | `NUISystem::CActionParamSLONG` | 1 | 1 | 0, 1 | 1 | 0 | 0x00577AC0 0x0058AF10 0x00592495 0x005A6CA1 0x005B76D1 0x005B8743 0x00627BE0 0x00628000 |
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x004E6D17 0x004E7683 |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 0x004B2510 0x004B3CE0 0x004B4260 0x004B4A10 0x004B5500 0x004E6D17 0x004E7683 0x00785620 |
| 0x01238F84 | `CSkeletalMorphResourceManager` | 1 | 1 | 1 | 1 | 0 | 0x004AE2A0 0x00786700 |
| 0x0124337C | `CTCLightningNode` | 28 | 28 | 0 | 28 | 0 | 0x004E6D17 0x004E7683 |
| 0x01246020 | `NUISystem::CObserver` | 8 | 8 | 1 | 8 | 1 | 0x00532D90 |
| 0x01246044 | `NUISystem::CUIInterface` | 3 | 3 | 0 | 3 | 0 | 0x00532D90 0x005334A0 0x00533720 0x00535AB0 0x00535AC0 0x00535C10 |
| 0x0124605C | `6BCActionPara::::NUISystem::CComponent` | 1 | 1 | 0 | 1 | 0 | 0x00532D90 0x005334A0 0x00533720 0x00535AB0 0x00535AC0 0x00535C10 |
| 0x01246064 | `6BCObserve::::NUISystem::CComponent` | 8 | 8 | 0 | 8 | 0 | 0x00532D90 0x005334A0 0x00533720 0x00535AB0 0x00535AC0 0x00535C10 |
| 0x0124608C | `6BCUIInterfac::::NUISystem::CComponent` | 134 | 134 | 0 | 134 | 0 | 0x00532D90 0x005334A0 0x00533720 0x00535AB0 0x00535AC0 0x00535C10 |

**Renamed homes.** 5 homes change their name. 3 of the new names are in the PDBs. Not in this spelling in a PDB: 0x005BACEC 0x005BBB7D; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x00535C10 | `?ScalarDeletingDestructor@CComponent@@QAEPAXI@Z` | `??_GCComponent@NUISystem@@UAEPAXI@Z` |
| 0x004E7683 | `?CTCLightningNode_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCLightningNode@@UAEPAXI@Z` |
| 0x005BACEC | `?RBTree_FindNode_Dup@@YIPAUNode@@PAUTree@@HPBH@Z` | `?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z` |
| 0x005BBB7D | `?insert@?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z` | `?insert@?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z` |
| 0x005BBC4E | `??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@@std@@QAEAA_NABW4EClothingSuitPart@@@Z` | `??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEAA_NABW4EClothingSuitPart@@@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x00532D90 | `?Dtor@CComponent@@QAEXXZ` | `??1CComponent@NUISystem@@UAE@XZ` | 0x00535C10 |

**Deleting destructors.** 2 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x004E7683 0x00535C10. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00455DFF | CCombatTypeDef | none |
| 0x004AE2A0 | CCharString CSkeletalMorphResourceManager CTBaseSingleton _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less pair | none |
| 0x004E6D17 | CLightningBranchVector CLightningDefPointer CTCLightningNode | none |
| 0x004E7683 | CTCLightningNode | none |
| 0x00535C10 | CComponent | none |
| 0x00544D20 | CSpellContainerList | none |
| 0x0054DF50 | CAction CActionParam CActionParamString CChangingStateComponent CClickable CComponent CDefPointer CFrontEndButton CHoverable CIVCountedPointeeBase CObserver CUIDef CUIInterface CWideString _List_iterator _List_node _List_node_base __false_type allocator list vector | none |
| 0x0055FEC0 | CClanInfo CTCHeroOnlineScoreboard CTCInventory | none |
| 0x005BACEC | Node Tree | none |
| 0x005BBB7D | _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node_base _Select1st allocator less map pair | none |
| 0x005BBC4E | _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base less map pair | none |
| 0x005F6A6F | CDefBase CTCInventoryAbilities CUIMiscThingsDef | none |
| 0x0063DB30 | C2DBoxI C2DCoordI C3DVector CWorldMap | none |
| 0x0066CF00 | CEngineThemeDef | RegionMinimapLightingMap |
| 0x00786700 | C3DSkeletalMorph C3DSkeletalMorphParameter CSkeletalMorphEntry CTCSkeletalMorph | none |
| 0x009CDA70 | CArray CBankFile CBankFileEntryUpdateData CByteVector CCharString CDataOutputStream CPackedUIntArray CRuntimeData | none |

**New headers** (one class each):

- stlport/fable_cuistate_map_size.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DSkeletalMorph.h | FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS | declares Reset, AddMorphParameter, NotifyParamUpdate of C3DSkeletalMorph and the class C3DSkeletalMorphParameter with its members (names: all three PDBs; members: Ego_r.pdb) | 0x00786700 |
| engine/CTCHeroOnlineScoreboard.h | FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CHOOSEACLAN | declares ChooseAClan 0x0055FEC0 (private, Ego_r.pdb, FableWin.pdb and Ego_d.pdb) | 0x0055FEC0 |
| stlport/fable_vector_counted_component_speed.h | FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY | __uninitialized_fill_n for EClothingSuitPart as size code, which 0x005BB4E6 expands | 0x005B76D1 0x005B8743 |

**Selection change (step 7d).** 4 homes go from strong to pick-any: 0x00535C10 and 0x004E7683, deleting destructors, 0x005BACEC, a function of a template, and 0x004AE2A0, the constructor of CSkeletalMorphResourceManager, which is implicit in the original (world.obj of FableWin.pdb holds it without line records). It uses the landed inline form of engine/CSkeletalMorphResourceManager.h. VC7.1 writes it out because the file instantiates its caller in Fable.exe, `CTBaseSingleton<CSkeletalMorphResourceManager>::Get` 0x004AE360 (named in FableWin.pdb and Ego_d.pdb; no row yet). That copy has the 66 bytes of Fable.exe and all nine references go to the same addresses. No helper function is needed: the object has no function with a made-up name.

**Tests.** 60 rows have a new test on the row's own code. 56 link the object of the row, and none of these links without it. Four are one file with the source of the row (above). Each of the 60 was run again with one error at a time in the row or in a shared header it uses: all 330 errors were noticed (logs/control). In 3 of them the program with the error crashes, so the crash shows the error and not a check of the test: 0x004A21F0, 0x0055FEC0, 0x005F6793. Six rows change only which copies their object holds; they keep their tests (MODEL_TESTS.tsv).

**Comments.** Head comments that named a stand-in body or class say what stands there now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 1, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x004AE2A0, 0x005334A0, 0x00533720, 0x00535AB0, 0x00535AC0, 0x00544D20, 0x0054DAE0, 0x0054DB10, 0x0054DF50, 0x0055FEC0, 0x00577AC0, 0x005A6CA1, 0x00627BE0, 0x00628000, 0x00786700; wrong as at HEAD in 0x00532D90.
- Slot names against the homes: all 1092 slots of the 24 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00531EC0: `??1?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ` (home 0x0042ABCA, 62 bytes)
  - 0x00531EC0: `??0CDeletion@NUISystem@@QAE@ABV01@@Z` (home 0x0042CD84, 73 bytes)
  - 0x00532D90: `??_GCObserver@NUISystem@@UAEPAXI@Z` (home 0x0052E2F0, 97 bytes)
  - 0x00A8B990: `??0?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@I@Z` (home 0x0057FCDD, 107 bytes)
  - 0x00A8B990: `??0?$vector@_NV?$allocator@_N@std@@@std@@QAE@IAB_NABV?$allocator@_N@1@@Z` (home 0x00451583, 82 bytes)
  - 0x00A8B990: `?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z` (home 0x00433530, 280 bytes)
  - 0x00AE3920: `??4?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAEAAV01@ABV01@@Z` (home 0x00AE6690, 208 bytes)
  - 0x00AE3920: `??4?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEAAV01@ABV01@@Z` (home 0x00AE7FE0, 266 bytes)
  - 0x00AE3920: `?reserve@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEXI@Z` (home 0x00AE80F0, 139 bytes)
  - 0x00AE3920: `?_M_insert_overflow@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@IAEXPAVC3DGroup2@@ABV3@ABU__false_type@2@I_N@Z` (home 0x00AE81F0, 208 bytes)
  - 0x00AE3920: `?push_back@?$CArray@VC3DGroup2@@@@QAEXABVC3DGroup2@@@Z` (home 0x00AE83D0, 69 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004294E2) in 0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10, 0x004B5500
  - `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0) in 0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10, 0x004B5500, 0x00531EC0, 0x00A49F60, 0x00A4A670
  - `?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` (home 0x00485FE8) in 0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10, 0x004B5500
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10, 0x004B5500
  - `?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@` (home 0x004BA4E0) in 0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10, 0x004B5500
  - `??1?$CCountedPointer@VCComponent@NUISystem@@@@QAE@XZ` (home 0x00429C53) in 0x00531EC0, 0x0055FEC0
  - `?ReleaseData@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXXZ` (home 0x004291DE) in 0x00531EC0
  - `?erase@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCComponent@NUISystem@@U?$` (home 0x00429B52) in 0x00531EC0
  - `?clear@?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXXZ` (home 0x0042A18F) in 0x00531EC0
  - `??$__find@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@@std@` (home 0x00429418) in 0x00531EC0
  - `?ShareData@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@PAVCCPPointerInfo@@@Z` (home 0x0042920A) in 0x00531EC0
  - `??$find@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@@std@@Y` (home 0x0042A291) in 0x00531EC0
  - `??4?$CCountedPointer@VCComponent@NUISystem@@@@QAEAAV0@ABV0@@Z` (home 0x00429C58) in 0x00531EC0
  - `??0CDeletion@NUISystem@@QAE@XZ` (home 0x0042BED4) in 0x00531EC0
  - `?erase@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISyste` (home 0x00429AB9) in 0x00532D90
  - `?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@@Z` (home 0x0053FDB0) in 0x00544D20
  - `??1?$CCountedPointer@VCGraphicDataBank@@@@QAE@XZ` (home 0x004194B5) in 0x005542F0
  - `??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ` (home 0x00429B72) in 0x0055FEC0
  - `?ReleaseData@?$CCountedPointer@VCTexture@@@@QAEXXZ` (home 0x0041BB30) in 0x0055FEC0
  - `?ShareData@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@PAVCCPPointerInfo@@@Z` (home 0x0042913A) in 0x0055FEC0
  - `?_M_create_node@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@IAEPAU?$_List_node@PAVCActionParam@NUI` (home 0x00429FBE) in 0x0055FEC0
  - `??4?$CCountedPointer@VCTexture@@@@QAEAAV0@ABV0@@Z` (home 0x00429A62) in 0x0055FEC0
  - `?insert@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISyst` (home 0x0042AADC) in 0x0055FEC0
  - `?push_back@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEXABQAVCActionParam@NUISystem@@@Z` (home 0x0042B646) in 0x0055FEC0
  - `?push_back@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXABQAVCComponent@NUISystem@@@Z` (home 0x00486024) in 0x0055FEC0
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x00577AC0, 0x0058AF10, 0x00592495, 0x005B76D1, 0x005B8743
  - `?_M_incr@_List_iterator_base@std@@QAEXXZ` (home 0x0041C7A0) in 0x005785B3, 0x005786B5
  - `??9_List_iterator_base@std@@QBE_NABU01@@Z` (home 0x0041C7C0) in 0x005785B3, 0x005786B5
  - `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` (home 0x0041C830) in 0x0058AF10, 0x00592495, 0x005B76D1, 0x005B8743
  - `??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z` (home 0x004110B0) in 0x00597228
  - `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` (home 0x004107C0) in 0x00597228
  - `??$Transfer@M@CPersistContext@@QAEXPBDAAM@Z` (home 0x004107E0) in 0x00597228
  - `?Release@?$CDefPointer@$$CBVCExpressionDef@@@@QAEXXZ` (home 0x004D69EC) in 0x00627BE0, 0x00628000
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x00627BE0, 0x00628000, 0x00785620
  - `??1?$CDefPointer@$$CBVCExpressionDef@@@@QAE@XZ` (home 0x004D99BF) in 0x00627BE0, 0x00628000
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x00627BE0, 0x00628000, 0x00785620
  - `??0COpinionSet@@QAE@ABV0@@Z` (home 0x00477428) in 0x00678760
  - `??$uninitialized_fill_n@PAVCCharString@@IV1@@std@@YIPAVCCharString@@PAV1@IABV1@@Z` (home 0x00433504) in 0x00A8B990
  - `??0?$_Vector_base@_NV?$allocator@_N@std@@@std@@QAE@IABV?$allocator@_N@1@@Z` (home 0x00450CCC) in 0x00A8B990
  - `??0?$CArray@VC3DVertexBlend2@@@@QAE@ABV0@@Z` (home 0x00AE5D80) in 0x00AE3920
  - `?push_back@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEXABVC3DGroup2@@@Z` (home 0x00AE83D0) in 0x00AE3920

## 3. Open work

- 0x004AE360, `CTBaseSingleton<CSkeletalMorphResourceManager>::Get`, has no row; the object of 0x004AE2A0 holds it byte for byte, so a thin row of that file would cover it.
- 0x005EEFF2, 0x005F4C8F, 0x005F519F, 0x005F3F7B, 0x005EE3B3, 0x005EDFD9, 0x005EDE93, 0x005EDE37, 0x005F1B10, 0x005EE99D and 0x005F6A6F become one file in one later kit (after C_NCURE_6); 0x005FF190 follows with 0x0060C900 and 0x0060EEB0.
- The names of some homes outside this kit are stand-ins; the rows call them by the names of the templates: 0x00412970, 0x005BBDCC, 0x005BB4E6.
- 0x005F6A6F has the body of GetMiscThingsDef 0x005EE3B3 in its file (strong, as at HEAD), because the row must see it.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 66.
- Behaviour tests (`logs/kit_tests.log`): 66 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 66 rows pass, 0 stop.
- Call targets (step 4c): C_NCURE_18: 3746 references, 0 BAD, 0 BAD VALUE, 18 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NCURE_18: 66 rows read, 580 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 66 row objects, 0 clashes; 35 new self names, 25 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 8.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NCURE_18 renamed homes 35 call sites 99 groups to look at 5
- Local classes (`local_models.py`): 61 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 2983 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x004AE2A0, 0x004E7683, 0x00535C10, 0x005BACEC, go from strong to pick-any: 2 deleting destructors, 1 template function or member of a class template (0x005BACEC), 1 with the reason in HOME_CHANGE.tsv (0x004AE2A0).
- Full gate, all steps, on this stage: GATES_PASS on 7b5c5be4d2 (`logs/land_check.log`).

## Landing

- Queue subject: land: copies that the rows of the interface, inventory and map screens call have the bytes of their homes in Fable.exe now (66 rows)
- Body: Part 18 of the order on called copies. The objects of these rows held inline copies of template and class functions that the row calls and that had other bytes than the function at that address of Fable.exe, mostly because one was built for speed and the other for size. The rows use the switches of the shared headers now, and rows of one source file stand in one file. No function changes its own bytes.
