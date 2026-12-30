[title]
shared vector, map and particle classes in the online scoreboard, shop, weapon trail, music and particle rows, 74 rows
[intro]
Account C link-first kit, from the combined orders C_NHARD_4, C_NHARD_11 and C_NHARD_8, lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **This folder holds three orders: C_NHARD_4, C_NHARD_11 and C_NHARD_8.** They share no file. 74 rows: 64 of the 69 of the orders and ten more: 0x00566330, which belongs to the same `int` renames; 0x006E11A0, the only caller of 0x006E2570; 0x00AEE9F0, which calls the renamed 0x00AF59A0 (it was in the order C_NTEXT_5); 0x00415D90, which 0x006BE080 expands; 0x00415D70 and 0x00415DD0, whose files include the one of 0x00415D90 and stay as they are; 0x006614F0, 0x006DFDA0 and 0x006E1B10, inline functions that 0x00AEE9F0 uses; and 0x00AED2F0, which calls 0x006E1B10.
- **Measured against Fable.exe, on the objects of the trial:** `EXE C_NHARD_4 rows 74 equal to Fable.exe 74 other bytes 0 other target 0`; `RETAIL rows 74 {'EQUAL': 74}` (exception tables, strings and unwind blocks too).
- **Open work: 9 rows keep a test that holds a copy of the function** (MODEL_TESTS.tsv): 0x004E299B 0x004E9813 0x00565A70 0x005686C0 0x006D4D40 0x006DDA20 0x00769D00 0x0076E6A0 0x00AED2F0. Only names change in them. For 0x0076E6A0 no test can link the object of the row: the row reads `NO_TRAIL_ELEMENTS_PER_WORLD_UPDATE` of an unnamed namespace, and VC7.1 makes the number in the linker name of such a datum from the path of the source file. Only the name of one called destructor changes in this row.
- **Five rows of the orders are left out, the text of HEAD stays:**

| Row | Why | What it needs |
|---|---|---|
| 0x00770350, 0x00770790 | the shared form leaves an unused copy of `list<CWeaponTrailEntry>`'s deleting destructor with 82 bytes, its home 0x0076FDE0 has 30 | another form; tries in the notes of the order |
| 0x006DBA50 | the shared form leaves an unused copy of the tree's `clear` with 51 bytes, its home 0x004DB88A has 41 | another form; tries in the notes of the order |
| 0x006C3A70, 0x006C3AC0 | text ready and equal; the landed 0x006C3620, 0x006C37D0 and 0x00A45260 hold a used copy of `CCountedPointer<C3DSkeletalMorphTarget>::DeleteData` with other bytes | the line `#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` in these three rows (measured: own bytes the same, the copy is gone) |

- **Five shared headers get seven new switches, off by default; without the switch their text is the same.** With them the classes that the rows wrote themselves are gone, but for 0x00AED2F0, see there. The switches stand in the table of edited headers below; none changes a layout. 501 rows that read one of these headers were compared before and after: none differs. 
- **0x00415D90 holds three small functions that retail does not have, never called** (`ReferenceToWideString`, `ReferenceGetString`, `ReferenceConversion`, in an unnamed namespace, marked as scaffolding). `CDefString::ToWideString` is an inline member (FableWin.pdb, lib_definition_string.hpp line 67), and so are GetString and the conversion to CCharString (lines 64 and 70). VC7.1 writes such a member only into an object that uses it: without the three the object holds none of them, and the rows 0x00415D70 and 0x00415DD0 take theirs from this file. The landed 0x00404310 and 0x00401670 are written the same way. No other row gets a helper, no row a pragma that it did not have at HEAD.
- **0x006BE080 calls `CDefString::ToWideString` now;** the small function `GetWideText` that stood in for it at HEAD is gone. The objects that hold a copy of ToWideString (0x006BE080, 0x00435530, 0x00846710) hold the 50 bytes of the home.
- **0x006E2570 is an implicit `operator=`.** No text of its own is possible: VC7.1 writes it next to its only call. The row includes the file of the caller 0x006E11A0, whose object holds it with all 59 bytes.
- **0x00AEE9F0 stands on the shared headers without a class of its own.** HEAD defined `GFWorld3DDistanceSmallerThan` in the row with `noinline`; the inline function of engine/GFWorldDistance.h gives the same 419 bytes, VC7.1 calls it by itself.
- **0x006614F0, 0x006DFDA0 and 0x006E1B10 are thin rows of 0x00AEE9F0.** The three functions are inline in the original (FableWin.pdb: lib_world_coord_tools.hpp lines 24 to 29, particle_emitter.hpp lines 154 and 43); HEAD had them as ordinary functions, beside which the object of 0x00AEE9F0 could not be linked. That object holds all three with the bytes of Fable.exe, so none needs a helper. 0x006DFDA0 loses the class of its own that it had at HEAD.
- **0x00AED2F0 (`CParticleEmitter::IsVisible`) changes in one name only:** it calls 0x006E1B10 as `GetCurrentPos` now (FableWin.pdb, Ego_d.pdb), it was `GetPosition`, which is in no PDB. The rest is the text of HEAD, with its local classes (LOCAL_KEPT.tsv) and its body for `GetFadeAlpha`, whose copy in this object differs from the home 0x00AECD70 as at HEAD. engine/CParticleEmitter.h declares `IsVisible` with a reference, as all three PDBs do; HEAD's row takes a pointer, so the shared header would change the name of the row itself.
- 0x004BFE20, 0x005686C0 and 0x00569B30 lose the pragmas for `auto_inline` and `intrinsic`, 0x004E9BDA and 0x004ED0C6 the packing round their own class. 0x008651B0 has a specialization of `~_List_base` where HEAD had the same text for `~list`.
- **0x004DB5BB is `~_List_base<CWeaponTrailEntry>` now, it was `~list`.** In STLport 4.6 the destructor of the list is inline and empty and calls the one of its base; the base's is the function that frees the head node.
- **Names: 26 of the new names are in no PDB** (raw search of the three files). They are functions of STLport templates; the PDB builds use another library. Their lines with the callers in Fable.exe stand in DESCRIPTIVE.tsv: 0x004C3760 0x004C4C70 0x004DB5BB 0x004E2AEC 0x004E9BB7 0x004E9BDA 0x004E9C63 0x004ED0C6 0x004ED353 0x00568150 0x005686C0 0x006BF2C0 0x006BF410 0x006BF480 0x006BF6A0 0x00769D00 0x00769EA0 0x0076A3B0 0x0076AA30 0x0076ABE0 0x0076B5D0 0x0076BB70 0x0076BBC0 0x0076C080 0x0076C1A0 0x00B0F670.
- **Datum with a name for the first time:** the class table 0x0124C5CC of `CPersistContext_TransferableVector<int>`, which 0x00569F20 writes into the object it builds.
- **Switches of the shared headers that are new in a row, each measured by leaving it out.** Switches without any effect on the object were taken out again. The ones in this table act on the code or on the unused copies; another 101 switches in 43 rows only declare what the row uses, the row does not compile without them (list: logs/switches.tsv).

| Switch | Row | Without it |
|---|---|---|
| FABLE_RETAIL_C3DVECTOR_NONZERO_SQUARED_XYZ | 0x00AEE9F0 | same length (419 bytes), other bytes |
| FABLE_RETAIL_C3DVECTOR_PACKED | 0x00AEE9F0 | same length (419 bytes), other bytes |
| FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION | 0x00569B30 | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN | 0x006C0FD0 | 451 bytes in place of 374 |
| FABLE_RETAIL_CIVCOUNTEDPOINTER | 0x004C4C70 | same length (78 bytes), other bytes |
| FABLE_RETAIL_CPERSISTTRAITS | 0x00569B30 | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_CPERSISTTRAITS_INT_BINARYIN | 0x00569B30 | 148 bytes in place of 140 |
| FABLE_RETAIL_CSHOPITEMDEF | 0x004E9AD3 | 210 bytes in place of 228 |
| FABLE_RETAIL_CSHOPITEMDEF | 0x004ED0C6 | 44 bytes in place of 60 |
| FABLE_RETAIL_CSHOPITEMDEF | 0x004E9BDA | 52 bytes in place of 95 |
| FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE | 0x004E9BDA | 55 bytes in place of 95 |
| FABLE_RETAIL_CTCBASE | 0x00560720 | same length (508 bytes), other bytes |
| FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26 | 0x006C0FD0 | 366 bytes in place of 374 |
| FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN | 0x006C0FD0 | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE | 0x006BF500, 0x006BE080 | own bytes the same; 1 more unused copy in the object |
| FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | 0x004E9C63 | 60 bytes in place of 71 |
| FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | 0x004ED353 | 221 bytes in place of 228 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x004E9AD3 | 231 bytes in place of 228 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x004E9C63 | 73 bytes in place of 71 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x004ED437 | same length (34 bytes), other bytes |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x004E29BA | 245 bytes in place of 241 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x004ED353 | 233 bytes in place of 228 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | 0x004E9AD3 | 231 bytes in place of 228 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | 0x004E9C63 | same length (71 bytes), other bytes |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | 0x004ED437 | same length (34 bytes), other bytes |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | 0x004ED353 | 244 bytes in place of 228 |
| FABLE_RETAIL_STLP_COPY_FORCEINLINE | 0x004E9BDA | 21 bytes in place of 95 |
| FABLE_RETAIL_STLP_COPY_FORCEINLINE | 0x006E22F0 | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL | 0x004E9AD3 | 231 bytes in place of 228 |
| FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL | 0x004ED0C6 | 55 bytes in place of 60 |
| FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE | 0x004E9BDA | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE | 0x006E22F0 | 257 bytes in place of 255 |
| FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE | 0x004E29BA | 194 bytes in place of 241 |
| FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL | 0x004E9AD3 | 230 bytes in place of 228 |
| FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL | 0x004E29BA, 0x004E2AEC | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL | 0x004E9BB7 | 14 bytes in place of 35 |
| FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL | 0x00770810 | 280 bytes in place of 258 |
| FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL | 0x004E366B | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE | 0x004E9AD3 | 225 bytes in place of 228 |
| FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE | 0x004E9BB7 | 30 bytes in place of 35 |
| FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE | 0x006E22F0 | 258 bytes in place of 255 |
| FABLE_RETAIL_STLP_FALSE_TAG_POD | 0x004E9AD3 | 229 bytes in place of 228 |
| FABLE_RETAIL_STLP_FALSE_TAG_POD | 0x004E29BA, 0x004E2AEC, 0x004ED353 | own bytes the same; 1 more unused copy in the object |
| FABLE_RETAIL_STLP_FALSE_TAG_POD | 0x004ED0C6 | 53 bytes in place of 60 |
| FABLE_RETAIL_STLP_FILL_NOINLINE | 0x005686C0 | 279 bytes in place of 276 |
| FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY | 0x004E366B, 0x0076FDE0, 0x00770AC0, 0x004DFD8A | own bytes the same; 5 more unused copies in the object (of 0x004DB5BB, 0x004DA1A4) |
| FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY | 0x008657E0, 0x00770D60, 0x00770990, 0x00770810 | own bytes the same; 3 more unused copies in the object (of 0x004DB5BB, 0x004DA1A4) |
| FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY | 0x0076E6A0 | 991 bytes in place of 951 |
| FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE | 0x006DDA20 | own bytes the same; 2 more unused copies in the object (of 0x00510D40) |
| FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE | 0x004DB5BB | own bytes the same; 1 more unused copy in the object (of 0x004DA1A4) |
| FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE | 0x006C0FD0 | own bytes the same; 1 more unused copy in the object (of 0x00510D40) |
| FABLE_RETAIL_STLP_MAKE_HEAP_BODY | 0x0076BBC0 | own bytes the same; other unused copies in the object |
| FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22 | 0x005686C0 | 281 bytes in place of 276 |
| FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP | 0x0076BBC0 | 166 bytes in place of 167 |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | 0x0055F480, 0x00560720 | own bytes the same; the unused copy of 0x004292C0 has 54 bytes in place of 44 |
| FABLE_RETAIL_STLP_SORT_FASTCALL | 0x006BF720 | 37 bytes in place of 32 |
| FABLE_RETAIL_STLP_SORT_FASTCALL | 0x006BF6A0, 0x0076C1A0 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_SORT_FASTCALL | 0x006BF700 | 30 bytes in place of 25 |
| FABLE_RETAIL_STLP_SORT_FASTCALL | 0x00AF59A0 | 283 bytes in place of 280 |
| FABLE_RETAIL_STLP_SORT_FASTCALL | 0x006BE080 | 633 bytes in place of 628 |
| FABLE_RETAIL_STLP_SORT_FASTCALL_BODY | 0x006BF6A0, 0x0076C1A0 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE | 0x006BF6A0 | 131 bytes in place of 83 |
| FABLE_RETAIL_STLP_TREE_ERASE_BODY | 0x004C4C70 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE | 0x004BFE20 | same bytes, a call goes to another name |
| FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY | 0x00769D00 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE | 0x004E9AD3 | same length (228 bytes), other bytes |
| FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE | 0x004E9C63 | 56 bytes in place of 71 |
| FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE | 0x004E29BA | 213 bytes in place of 241 |
| FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE | 0x004ED353 | 190 bytes in place of 228 |
| FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE | 0x004ED437 | 19 bytes in place of 34 |
| FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE | 0x004ED353 | 221 bytes in place of 228 |
| FABLE_RETAIL_STLP_VECTOR | 0x005686C0 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL | 0x004E9AD3, 0x004E29BA | same bytes, a call goes to another name |
| FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 | 0x004E9C63 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x004E299B | 41 bytes in place of 31 |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x004E9813 | 409 bytes in place of 411 |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x00AF0610 | 67 bytes in place of 57 |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x00AF59A0 | 277 bytes in place of 280 |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x006E11A0 | own bytes the same; the `operator=` in the object, row 0x006E2570, has 69 bytes in place of 59 |
| FABLE_RETAIL_STLP_VECTOR_C | 0x004E9AD3, 0x004E29BA, 0x006E22F0 | the object does not hold the function under its name |
| FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL | 0x004E9AD3 | own bytes the same; 2 more unused copies in the object (of 0x004E9BB7) |
| FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL | 0x004E29BA | 247 bytes in place of 241 |
| FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL | 0x004ED353 | 234 bytes in place of 228 |
| FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL | 0x006E22F0 | 273 bytes in place of 255 |
| FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY | 0x006BF410 | own bytes the same; 15 more unused copies in the object |
| FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY | 0x005686C0 | own bytes the same; 10 more unused copies in the object |
| FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x006BF500 | own bytes the same; 19 more unused copies in the object |
| FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x006BE080 | 718 bytes in place of 628 |
| FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY | 0x00569B30 | own bytes the same; 10 more unused copies in the object |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x00B0F670 | the object does not hold the function under its name |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x006E22F0 | 261 bytes in place of 255 |


[more]
**Not a plain rename.** The rows wrote their own small copies of STLport templates and engine classes, so the same function had one name in its own row and another in the row that calls it. Some names were plainly wrong: 0x006BF6A0 is std::sort of the music table; its three callers called it by three made-up names, and two of them, 0x006BF700 and 0x006BF720 (Sort and Update of the same table), stood under the names of a GUI and of a village function. The kit has 74 rows.

**Renamed homes.** 39 homes change their name. 14 of the new names are in the PDBs. Not in this spelling in a PDB: 0x004C3760 0x004C4C70 0x004DB5BB 0x004E2AEC 0x004E9BB7 0x004E9BDA 0x004E9C63 0x004ED353 0x00568150 0x005686C0 0x006BF2C0 0x006BF410 0x006BF480 0x006BF6A0 0x00769D00 0x00769EA0 0x0076A3B0 0x0076AA30 0x0076ABE0 0x0076B5D0 0x0076BB70 0x0076BBC0 0x0076C080 0x0076C1A0 0x00B0F670; the reason is given on top (functions of STLport templates).

| Row | Name before | Name now |
|---|---|---|
| 0x004C3760 | `?find@CRetailTree_ulongkey@@QAE?AUiterator@1@ABK@Z` | `??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z` |
| 0x004C4C70 | `?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@std@@QAEXU_Rb_tree_iterator@2@@Z` | `?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z` |
| 0x004DB5BB | `??1?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ` | `??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ` |
| 0x004E29BA | `??4CParticleAttachmentInfoVector@@QAEAAU0@ABU0@@Z` | `??4?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@QAEAAV01@ABV01@@Z` |
| 0x004E2AEC | `?ReleaseFirstMember_004e2aec@CFirstMemberOwner_004e2aec@@QAEXXZ` | `?_M_clear@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@IAEXXZ` |
| 0x004E9AD3 | `??4?$vector@VCShopItemDef@@@std@@QAEAAV01@ABV01@@Z` | `??4?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEAAV01@ABV01@@Z` |
| 0x004E9BB7 | `?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEXXZ` | `?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ` |
| 0x004E9BDA | `?CopyPtrs_CShopItemDef_004e9bda@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@@@Z` | `??$__copy_ptrs@PBVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z` |
| 0x004E9C63 | `?_M_allocate_and_copy@?$vector@VCShopItemDef@@@std@@QAEPAVCShopItemDef@@IPBV3@0@Z` | `??$_M_allocate_and_copy@PBVCShopItemDef@@@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV2@0@Z` |
| 0x004ED353 | `?_M_insert_overflow@?$vector@VCShopItemDef@@@std@@QAEXPAVCShopItemDef@@ABV3@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXPAVCShopItemDef@@ABV3@ABU__false_type@2@I_N@Z` |
| 0x00565A70 | `??$fill@PAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@W412@@std@@YIXPAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@0ABW412@@Z` | `??$fill@PAHH@std@@YIXPAH0ABH@Z` |
| 0x00566330 | `?TransferIn@?$CPersistContext_TransferableVector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z` | `?TransferIn@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z` |
| 0x005665B0 | `??$GFSerialiseVectorBinaryOut@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@H@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z` |
| 0x00567AC0 | `?Clear@CByteVector_00567ac0@@QAEXXZ` | `?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ` |
| 0x00568150 | `?_M_insert_overflow@?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@IAEXPAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@ABW434@ABU__true_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@HV?$allocator@H@std@@@std@@IAEXPAHABHABU__true_type@2@I_N@Z` |
| 0x005686C0 | `?_M_fill_insert@?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXPAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@IABW434@@Z` | `?_M_fill_insert@?$vector@HV?$allocator@H@std@@@std@@QAEXPAHIABH@Z` |
| 0x00569B30 | `??$GFSerialiseVectorBinaryIn@UCQuestActivityRecord@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$vector@UCQuestActivityRecord@@@std@@@Z` | `??$GFSerialiseVectorBinaryIn@H@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z` |
| 0x00569F20 | `??$TransferVector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@CPersistContext@@QAEXPBDAAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z` | `??$TransferVector@H@CPersistContext@@QAEXPBDAAV?$vector@HV?$allocator@H@std@@@std@@@Z` |
| 0x006BF2C0 | `?InsertionSort_006bf2c0@@YIXPAUSPair@@0USCompare@@@Z` | `??$__insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` |
| 0x006BF410 | `?push_back@?$CArray@V?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@@QAEXABV?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@Z` | `?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z` |
| 0x006BF480 | `?FinalInsertionSort_SElement24_006bf480@@YIXPAUSElement24@@0USCompare@@@Z` | `??$__final_insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` |
| 0x006BF500 | `?Add@CLongKeyedWideRecordMap006bf500@@QAEXABJABUSWideRecordValue@@@Z` | `?Insert@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXABJABVCRegisteredMusicEntry@CMusicManager@@@Z` |
| 0x006BF6A0 | `?Sort_SElement24_006bf6a0@@YIXPAUSElement24@@0USCompare@@@Z` | `??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` |
| 0x006BF700 | `?TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z` | `?Sort@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXXZ` |
| 0x006BF720 | `?OnInitialActivate@@YIXPAVCTCVillage@@@Z` | `?Update@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXXZ` |
| 0x006E2570 | `??4CParticleUpdateParameters@NParticleEngine@@QAEAAU01@ABU01@@Z` | `??4?$CParticleUpdateParameters@KK@NParticleEngine@@QAEAAV01@ABV01@@Z` |
| 0x00769D00 | `??$__unguarded_linear_insert@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@V10@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__unguarded_linear_insert@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x00769EA0 | `?CopyBackward_PairULongUpdateParamDesc_00769ea0@@YIPAUPairULongUpdateParamDesc@@PAU1@00ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy_backward@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAU12@H@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x0076A3B0 | `??$__unguarded_insertion_sort_aux@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__unguarded_insertion_sort_aux@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076AA30 | `??$__unguarded_partition@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAV10@0V10@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__unguarded_partition@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@0U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076ABE0 | `??$__make_heap@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@V12@H@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@0PAH@Z` | `??$__make_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@U12@H@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@0PAH@Z` |
| 0x0076B5D0 | `??$__linear_insert@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V10@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__linear_insert@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076B650 | `?sort_heap@@YIXPAUPairULongParamDesc@@0UCParticleUpdateCCompareParamDesc@@@Z` | `??$sort_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076BB70 | `?__insertion_sort@@YIXPAUSKeyedDesc@@0UCParticleUpdateCCompareParamDesc@@@Z` | `??$__insertion_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076BBC0 | `??$__partial_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@000U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$__partial_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@000V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076C080 | `??$__introsort_loop@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@HU?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00HU?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$__introsort_loop@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@HV?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00HV?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x0076C1A0 | `?Sort_SElement16_0076c1a0@@YIXPAUSElement16@@0USCompare@@@Z` | `??$sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` |
| 0x00AF0610 | `?SetUpdateParameters@CParticleEmitter@@QAEXABUCParticleUpdateParameters@NParticleEngine@@@Z` | `?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z` |
| 0x00B0F670 | `?UninitCopy_ParamDescPair_00b0f670@@YIPAUCParamDescPair@@PBU1@0PAU1@ABU__false_type@@@Z` | `??$__uninitialized_copy@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAU12@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@00ABU__false_type@0@@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x004B85D0 | `?TransferBinaryIn@?$CPersistTraits@UCQuestActivityRecord@@@@QBEXAAUCMemoryDataInputStreamReader@@PAUCQuestActivityRecord@@@Z` | `?TransferBinaryIn@?$CPersistTraits@H@@QAEXAAVCMemoryDataInputStream@@AAH@Z` | 0x00569B30 |
| 0x004C3760 | `?find@CMeshEffectMap@CTCGraphicAppearance@NGraphicAppearance@@QAE?AUiterator@123@ABQAX@Z` | `??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z` | 0x004BFE20 |
| 0x004C4C70 | `?erase@CMeshEffectMap@CTCGraphicAppearance@NGraphicAppearance@@QAEXUiterator@123@@Z` | `?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z` | 0x004BFE20 |
| 0x004DA5BD | `??$__destroy_aux@VCShopItemDef@@@std@@YIXPAVCShopItemDef@@0ABU__false_type@0@@Z` | `??$__destroy_aux@PAVCShopItemDef@@@std@@YIXPAVCShopItemDef@@0ABU__false_type@0@@Z` | 0x004E9AD3 0x004ED0C6 |
| 0x004DB5BB | `??1?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ` | `??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ` | 0x004DFD8A 0x0076E6A0 0x0076FDE0 0x00770990 0x00770AC0 0x00770D60 0x008651B0 |
| 0x004DB5BB | `?destroy@Pair@@QAEXXZ` | `??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ` | 0x004E366B |
| 0x004E29BA | `?Copy_004e29ba@SubDef@@QAEXPBX@Z` | `??4?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@QAEAAV01@ABV01@@Z` | 0x004E299B |
| 0x004E2AAB | `?AllocateAndCopy@CParticleAttachmentInfoVector@@QAEPAUParticleAttachmentInfo@@IPBU2@0@Z` | `??$_M_allocate_and_copy@PBVCParticleAttachmentInfo@NParticleAttachment@@@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@IAEPAVCParticleAttachmentInfo@NParticleAttachment@@IPBV23@0@Z` | 0x004E29BA |
| 0x004E2AEC | `?Clear@CParticleAttachmentInfoVector@@QAEXXZ` | `?_M_clear@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@IAEXXZ` | 0x004E29BA |
| 0x004E9AD3 | `??4CShopItemDefVector@@QAEAAU0@ABU0@@Z` | `??4?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEAAV01@ABV01@@Z` | 0x004E9813 |
| 0x004E9BB7 | `?_M_clear@?$vector@VCShopItemDef@@@std@@QAEXXZ` | `?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ` | 0x004E9AD3 0x004ED353 |
| 0x004E9BDA | `??$__copy_ptrs@VCShopItemDef@@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z` | `??$__copy_ptrs@PBVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z` | 0x004E9AD3 |
| 0x004E9C39 | `??$_Construct@VCShopItemDef@@@std@@YIXPAVCShopItemDef@@ABV1@@Z` | `??$_Construct@VCShopItemDef@@V1@@std@@YIXPAVCShopItemDef@@ABV1@@Z` | 0x004E9AD3 0x004E9C63 0x004ED353 0x004ED437 |
| 0x004E9C63 | `?_M_allocate_and_copy@?$vector@VCShopItemDef@@@std@@QAEPAVCShopItemDef@@IPBV3@0@Z` | `??$_M_allocate_and_copy@PBVCShopItemDef@@@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV2@0@Z` | 0x004E9AD3 |
| 0x00510D40 | `?clear@CAIFollowerList@@QAEXXZ` | `?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ` | 0x006D4D40 |
| 0x00510D40 | `?clear@CCreatureList@@QAEXXZ` | `?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ` | 0x006C0FD0 |
| 0x00510D40 | `?clear@CWitnessList@@QAEXXZ` | `?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ` | 0x006DDA20 |
| 0x00565A70 | `??$fill@PAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@W412@@std@@YIXPAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@0ABW412@@Z` | `??$fill@PAHH@std@@YIXPAH0ABH@Z` | 0x005686C0 |
| 0x00566330 | `?TransferIn@?$CPersistContext_TransferableVector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z` | `?TransferIn@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z` | 0x00569F20 |
| 0x005665B0 | `??$GFSerialiseVectorBinaryOut@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@H@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z` | 0x00569F20 |
| 0x00567AC0 | `?clear@?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXXZ` | `?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ` | 0x00569F20 |
| 0x00568150 | `?_M_insert_overflow@?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@IAEXPAW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@ABW434@ABU__true_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@HV?$allocator@H@std@@@std@@IAEXPAHABHABU__true_type@2@I_N@Z` | 0x00560720 0x005686C0 |
| 0x005692B0 | `??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@QAEAAMABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z` | `??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@MU?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEAAMABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z` | 0x00560720 |
| 0x005692B0 | `??ACScoreMap@@QAEAAMABW4EOnlineScoreboardActivity@@@Z` | `??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@MU?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEAAMABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z` | 0x0055F480 |
| 0x005697C0 | `?resize@?$vector@UCQuestActivityRecord@@@std@@QAEXIABUCQuestActivityRecord@@@Z` | `?resize@?$vector@HV?$allocator@H@std@@@std@@QAEXIABH@Z` | 0x00569B30 |
| 0x00569B30 | `??$GFSerialiseVectorBinaryIn@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z` | `??$GFSerialiseVectorBinaryIn@H@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z` | 0x00569F20 |
| 0x00569F20 | `??$TransferVector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@CPersistContext@@QAEXPBDAAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z` | `??$TransferVector@H@CPersistContext@@QAEXPBDAAV?$vector@HV?$allocator@H@std@@@std@@@Z` | 0x00560720 |
| 0x006BEB80 | `?UnguardedInsertionSortAux_006beb80@@YIXPAUSElement24@@00USCompare@@@Z` | `??$__unguarded_insertion_sort_aux@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@00V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF480 |
| 0x006BF020 | `?LinearInsert_006bf020@@YIXPAUSPair@@0U1@USCompare@@@Z` | `??$__linear_insert@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0U10@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF2C0 |
| 0x006BF1A0 | `?_M_insert_overflow@?$vector@V?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@V?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAEXPAV?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@ABV32@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAEXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@ABU32@ABU__false_type@2@I_N@Z` | 0x006BF410 |
| 0x006BF2C0 | `?InsertionSort_006bf2c0@@YIXPAUSElement24@@0USCompare@@@Z` | `??$__insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF480 |
| 0x006BF410 | `?push_back@CRegisteredMusicVector@@QAEXABUCRegisteredMusicPair@@@Z` | `?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z` | 0x006BE080 |
| 0x006BF410 | `?push_back@CWideRecordVector@@QAEXABUSWideRecord@@@Z` | `?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z` | 0x006BF500 |
| 0x006BF480 | `?FinalInsertionSort_006bf480@@YIXPAUSElement24@@0USCompare@@@Z` | `??$__final_insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF6A0 |
| 0x006BF570 | `?IntrosortLoop_006bf570@@YIXPAUSElement24@@00JUSCompare@@@Z` | `??$__introsort_loop@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@U12@HV?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@00HV?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF6A0 |
| 0x006BF6A0 | `?InnerActivate_006bf6a0@@YIXPAUCInner@@PAXE@Z` | `??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF720 |
| 0x006BF6A0 | `?SortRegisteredMusic@@YIXPAUCRegisteredMusicPair@@0UCKeyPairCompareLess@@@Z` | `??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BE080 |
| 0x006BF6A0 | `?guivar_bool_helper_006bf6a0@@YIXPAX0_N@Z` | `??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z` | 0x006BF700 |
| 0x006C1ED0 | `?copy_if@@YI?AUCBackInserter@@UCCreatureListIterator@@0U1@VHasBuildingAsHomeOrWork@@@Z` | `??$copy_if@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@V?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@2@VHasBuildingAsHomeOrWork@@@std@@YI?AV?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@0@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@0@0V10@VHasBuildingAsHomeOrWork@@@Z` | 0x006C0FD0 |
| 0x006E1B10 | `?GetPosition@CParticleEmitter@NParticleEngine@@QBE?AVC3DVector@@XZ` | `?GetCurrentPos@CParticleEmitter@NParticleEngine@@QBE?AVC3DVector@@XZ` | 0x00AED2F0 |
| 0x006E2000 | `??4?$vector@U?$pair@KUC3DVector@NParticleEngine@@@NParticleEngine@@@NParticleEngine@@QAEAAU01@ABU01@@Z` | `??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z` | 0x00AF59A0 |
| 0x006E2000 | `??4CVectorParamVector@NParticleEngine@@QAEAAU01@ABU01@@Z` | `??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z` | 0x006E2570 0x00AF0610 |
| 0x006E22F0 | `??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@NParticleEngine@@@NParticleEngine@@QAEAAU01@ABU01@@Z` | `??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z` | 0x00AF59A0 |
| 0x006E22F0 | `??4CUpdateParamVector@NParticleEngine@@QAEAAU01@ABU01@@Z` | `??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z` | 0x006E2570 0x00AF0610 |
| 0x00769D00 | `??$__unguarded_linear_insert@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@V10@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__unguarded_linear_insert@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076A3B0 0x0076B5D0 |
| 0x00769EA0 | `??$__copy_backward@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAV12@H@std@@YIPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z` | `??$__copy_backward@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAU12@H@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | 0x0076B5D0 |
| 0x0076A3B0 | `?UnguardedInsertionSortAux_0076a3b0@@YIXPAUSElement16@@00USCompare@@@Z` | `??$__unguarded_insertion_sort_aux@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076C1A0 |
| 0x0076A4E0 | `??$__adjust_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HU12@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHU10@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$__adjust_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HU12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHU10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076BBC0 |
| 0x0076A4E0 | `??$__adjust_heap@PAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HV12@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@std@@YIXPAV?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHV10@U?$CParticleUpdateCCompareParamDesc@K@NParticleEngine@@@Z` | `??$__adjust_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HU12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHU10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076ABE0 |
| 0x0076A4E0 | `?__adjust_heap@@YIXPAUPairULongParamDesc@@JJU1@UCParticleUpdateCCompareParamDesc@@@Z` | `??$__adjust_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HU12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHU10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076B650 |
| 0x0076AA30 | `??$__unguarded_partition@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@0U10@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$__unguarded_partition@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@0U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076C080 |
| 0x0076ABE0 | `??$__make_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@U12@H@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@0PAH@Z` | `??$__make_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@U12@H@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@0PAH@Z` | 0x0076BBC0 |
| 0x0076B5D0 | `?__linear_insert@@YIXPAUSKeyedDesc@@0U1@UCParticleUpdateCCompareParamDesc@@@Z` | `??$__linear_insert@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076BB70 |
| 0x0076B650 | `??$sort_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$sort_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076BBC0 |
| 0x0076BB70 | `?InsertionSort_0076bb70@@YIXPAUSElement16@@0USCompare@@@Z` | `??$__insertion_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076C1A0 |
| 0x0076BBC0 | `??$__partial_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@000U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | `??$__partial_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@000V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076C080 |
| 0x0076C000 | `??$sort@U?$pair@KUC3DVector@NParticleEngine@@@NParticleEngine@@U?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@2@@NParticleEngine@@YIXPAU?$pair@KUC3DVector@NParticleEngine@@@0@0U?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@0@@Z` | `??$sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x00AF59A0 |
| 0x0076C080 | `?IntrosortLoop_0076c080@@YIXPAUSElement16@@00JUSCompare@@@Z` | `??$__introsort_loop@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@HV?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@00HV?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x0076C1A0 |
| 0x0076C1A0 | `??$sort@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@NParticleEngine@@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@NParticleEngine@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@0@@Z` | `??$sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z` | 0x00AF59A0 |
| 0x00AF0610 | `?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABUCParticleUpdateParameters@@@Z` | `?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z` | 0x006E14E0 |
| 0x00AF59A0 | `?Update@CParticleSystem@NParticleEngine@@QAEXPAUCParticleUpdateParameters@@@Z` | `?Update@CParticleSystem@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z` | 0x00AEE9F0 |
| 0x0124C5CC | `??_7?$CPersistContext_TransferableVector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@6B@` | `??_7?$CPersistContext_TransferableVector@H@@6B@` | 0x00569F20 |
| 0x0125FEE4 | `??_7?$CParticleUpdateParamDesc@KK@@6B@` | `??_7?$CParticleUpdateParamDesc@KK@NParticleEngine@@6B@` | 0x0076BB70 |
| 0x0125FEE4 | `??_7CParticleUpdateParamDesc@@6B@` | `??_7?$CParticleUpdateParamDesc@KK@NParticleEngine@@6B@` | 0x00B0F670 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004BFE20 | CMeshEffectMap CMeshEffectPriorityEntry CTCCarrying CTCGraphicAppearance SNode iterator | none |
| 0x004C3760 | CRetailTree_ulongkey iterator node | none |
| 0x004C4C70 | CEngineMeshEffect CIVCountedPointer CMeshEffectPriorityEntry CTCGraphicAppearance _Rb_global _Rb_tree _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base pair | none |
| 0x004E299B | BaseDef CParticleAttacherDef SubDef | none |
| 0x004E29BA | CParticleAttachmentInfoVector ParticleAttachmentInfo | none |
| 0x004E2AEC | CFirstMemberOwner_004e2aec | none |
| 0x004E366B | Alloc Pair | none |
| 0x004E9813 | CCharString CShopDef CShopItemDefVector | none |
| 0x004E9AD3 | __false_type __type_traits vector | none |
| 0x004E9BB7 | CShopItemDef __false_type allocator | none |
| 0x004E9BDA | CDefClassBase CShopItem CShopItemDef __false_type random_access_iterator_tag | none |
| 0x004E9C63 | __false_type vector | none |
| 0x004ED0C6 | CDefClassBase CDefPointeeBase CResource CShopItem CShopItemDef CSubDefClassBase CSubDefInfo _STLP_alloc_proxy __false_type __type_traits allocator less pair | none |
| 0x004ED353 | _STLP_alloc_proxy __false_type allocator vector | none |
| 0x004ED437 | __false_type | none |
| 0x0055F480 | CActivity CActivityVector CCharString CScoreMap CTCHeroOnlineScoreboard CUserProfileManager CWideString EOnlineScoreboardActivity SScoreNode | none |
| 0x00560720 | CPersistContext CTCHeroOnlineScoreboard EOnlineScoreboardActivity _Rb_global _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Vector_base __true_type allocator map pair vector | none |
| 0x00565A70 | CTCHeroOnlineScoreboard EOnlineScoreboardActivity | none |
| 0x00566330 | CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType CPersistTraits CTCHeroOnlineScoreboard EOnlineScoreboardActivity allocator | none |
| 0x005665B0 | CDataOutputStream CTCHeroOnlineScoreboard EOnlineScoreboardActivity allocator | none |
| 0x00567AC0 | CByteVector_00567ac0 | none |
| 0x00568150 | CTCHeroOnlineScoreboard _STLP_alloc_proxy _Vector_base __true_type allocator | none |
| 0x005686C0 | CTCHeroOnlineScoreboard EOnlineScoreboardActivity _STLP_alloc_proxy _Vector_base __true_type allocator vector | none |
| 0x00569B30 | CDataInputStream CMemoryDataInputStreamReader CPersistTraits CQuestActivityRecord vector | none |
| 0x006BE080 | CCharString CDefPointer CDefStringTable CKeyPairCompareLess CMusicEntry CMusicEntryVector CMusicManager CRegisteredMusicEntry CRegisteredMusicMap CRegisteredMusicPair CRegisteredMusicVector CSoundDef CWideString | none |
| 0x006BF2C0 | CWideString SCompare SPair SValue | none |
| 0x006BF410 | CArray CMusicManager CRegisteredMusicEntry CWideString _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x006BF480 | SCompare SElement24 | none |
| 0x006BF500 | CLongKeyedWideRecordMap006bf500 CWideRecordVector CWideString SWideRecord SWideRecordValue | none |
| 0x006BF6A0 | SCompare SElement24 | none |
| 0x006BF700 | CGuiVarTransferBool | none |
| 0x006BF720 | CTCVillage | none |
| 0x006C0FD0 | CBackInserter CCreatureList CCreatureListIterator CTCBuyableHouse CTCShopKeeper CTCVillage CTCVillageMember CThing CThingAICreature CVectorMap ETCInterfaceType HasBuildingAsHomeOrWork SCreatureNode | none |
| 0x006D4D40 | CAIFollowerList CPlayerGui CTBaseSingletonNoDefaultAlloc CTCFollowed | none |
| 0x006DDA20 | CTCTrophy CWitnessList | none |
| 0x006E14E0 | CCreationParametersPointer CParticleCreationParameters CParticleEmitter CParticleEmitterManager CParticleUpdateParameters CRightHandedSet CTCDParticleEmitter SCountBlock | none |
| 0x006E22F0 | CParticleUpdateParamDesc _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag pair random_access_iterator_tag vector | none |
| 0x00769D00 | CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc pair | none |
| 0x00769EA0 | CParticleUpdateParamDesc PairULongUpdateParamDesc random_access_iterator_tag | none |
| 0x0076A3B0 | CBase CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc pair | none |
| 0x0076AA30 | CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc pair | none |
| 0x0076ABE0 | CBase CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc pair | none |
| 0x0076B5D0 | CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc pair random_access_iterator_tag | none |
| 0x0076B650 | CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc PairULongParamDesc | none |
| 0x0076BB70 | CBase CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc SKeyedDesc | none |
| 0x0076BBC0 | CParticleUpdateParamDesc CParticleUpdateParameters pair | none |
| 0x0076C080 | CParticleUpdateCCompareParamDesc CParticleUpdateParamDesc CParticleUpdateParameters pair | none |
| 0x0076C1A0 | SCompare SElement16 | none |
| 0x00AF0610 | CCompareParamDesc CCompareVector CParticleEmitter CParticleUpdateParameters CUpdateParamMap CUpdateParamVector CVectorParamMap CVectorParamVector SUpdateParam SVectorParam | none |
| 0x00AF59A0 | C3DVector CComponentInstance CPSCBase CParticleSystem CParticleUpdateCCompareParamDesc CParticleUpdateCCompareVector CParticleUpdateParamDesc CParticleUpdateParameters CVectorMap SComponentEntry pair vector | none |
| 0x00B0F670 | CParamDescPair CParticleUpdateParamDesc __false_type | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CMusicManager.h | FABLE_RETAIL_CMUSICMANAGER_REGISTEREDMUSICENTRY_CTOR | inline constructor of `CRegisteredMusicEntry` from two names, gain and cache flag (FableWin.pdb, Ego_d.pdb) | 0x006BE080 |
| engine/CPSCBase.h | FABLE_RETAIL_CPSCBASE_SETUPDATESTARTED | inline `SetUpdateStarted(bool)` (FableWin.pdb, Ego_d.pdb) | 0x00AF59A0 |
| engine/CParticleEmitter.h | FABLE_RETAIL_CPARTICLEEMITTER_SETUPDATEPARAMETERS | declares `SetUpdateParameters` (all three PDBs); inline `SetParticleCreationDisabled(bool)` (FableWin.pdb, Ego_d.pdb) | 0x006E11A0 0x006E14E0 0x00AEE9F0 0x00AF0610 |
| engine/CParticleEmitter.h | FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS_INLINE | `GetCurrentPos` with its body, for 0x00AEE9F0, which expands it (FableWin.pdb, Ego_d.pdb; body from FableWin.exe 0x01D67170); the older switch without _INLINE only declares it | 0x00AEE9F0 |
| engine/CParticleSystem.h | FABLE_RETAIL_CPARTICLESYSTEM_ISDEAD | inline `IsDead`, for 0x00AEE9F0, which expands it (FableWin.pdb, Ego_d.pdb) | 0x00AEE9F0 |
| engine/CParticleSystem.h | FABLE_RETAIL_CPARTICLESYSTEM_UPDATE_MEMBER | declares `Update` (all three PDBs) | 0x00AEE9F0 0x00AF59A0 |
| engine/CTCBuyableHouse.h | FABLE_RETAIL_CTCBUYABLEHOUSE_EVICT | declares `Evict` and `DestroyMoneyBags(bool)`, both private (all three PDBs) | 0x006C0FD0 |

**Selection change (step 7d).** 21 homes go from strong to pick-any. 0x00415D90, 0x006614F0, 0x006DFDA0 and 0x006E1B10 are inline functions of a .hpp file (FableWin.pdb, lines in HOME_CHANGE.tsv), 0x006E2570 is an implicit member; the others are template functions or members of class templates: 0x00415D90 0x004C3760 0x004E29BA 0x004E2AEC 0x004E9BDA 0x00567AC0 0x006614F0 0x006BF2C0 0x006BF480 0x006BF500 0x006BF6A0 0x006BF700 0x006BF720 0x006DFDA0 0x006E1B10 0x006E2570 0x00769EA0 0x0076B650 0x0076BB70 0x0076C1A0 0x00B0F670.

**Tests.** 65 rows have a test that links the object of the row; none of them links without it. 64 of them were run again, compiled with the flags of the catalog, with one error at a time in the row or in the shared header it uses: all 291 errors were caught (logs/control). 9 rows keep a test that holds a copy of the function (see on top).

**Comments.** Head comments that named a helper or a local class name the function now. The Leaf lines hold the whole symbol, but for 0x00AED2F0, whose line stays as it is.
[open]
- The five rows left out, see on top.
- 0x00AED2F0 is in the order C_NCURE_21 too: its local classes, its own name (both as at HEAD) and the text of `GetFadeAlpha` in its object are left to that kit, which takes the text of this one as its base.
- 9 tests hold a copy of the function (MODEL_TESTS.tsv).
[subject]
74 rows of the scoreboard, shop, weapon trail, music and particle units stand on the shared STLport and engine headers and carry the names of the template functions they are
[body]
Three orders in one kit. The rows wrote their own vector, list, map, pair and allocator, and their own copies of engine classes, often under made-up names. They stand on the shared headers now, but for one row that joined for a single name. Five shared headers get declarations or small inline members behind switches that are off by default. No function changes its bytes.
[checks]
