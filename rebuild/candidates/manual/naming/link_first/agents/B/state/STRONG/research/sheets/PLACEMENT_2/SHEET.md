# PLACEMENT_2
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00401490 (speed, 16 bytes): `bool __fastcall GFStringsAreEqual(unsigned short const *, unsigned short const *)`. Sources: FableWin (wide-character spelling); 1 landed binders. free function; FableWin lists it as ?GFStringsAreEqual@@YI_NPB_W0@Z (comment at fable_string.h 445). The new self needs the header spelling (const wchar_t is unsigned short in this build): use fable_string.h line 449 GFStringsAreEqual in the home file; the old label CEngineMap_PeekWaterHasType is a wrong guess and goes
- 0041c830 (speed, 22 bytes): `public: bool __thiscall std::_Rb_tree_base_iterator::operator!=(std::_Rb_tree_base_iterator const &) const`. Sources: STLport form, callers only (no PDB); 2 landed binders. std::_Rb_tree_base_iterator::operator!= (fable_map.h 264), an ordinary class member. Self change WAITS: 19 other size rows emit an 18 or 21 byte copy (compare.tsv, DIFFERENT)
- 00519230 (speed, 118 bytes): `public: long & __thiscall std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<CCharString const, long>>>::operator[](CCharString const &)`. Sources: FableWin; 1 landed binders. 
- 00cd3c8b (size, 35 bytes): `public: __thiscall std::vector<CScreenFilterSThingByPass, std::allocator<CScreenFilterSThingByPass>>::~vector<CScreenFilterSThingByPass, std::allocator<CScreenFilterSThingByPass>>(void)`. Sources: Ego_r/FableWin; 1 landed binders. 
- 0042b144 (size, 98 bytes): `public: bool __thiscall CDefinitionManager::GetDef<CDefClassBase>(long, CDefPointer<CDefClassBase const> *) const`. Sources: FableWin; 2 landed binders. GetDef<CDefClassBase>(long, ..): 0041e6d3 carries its own template body at line 202, the copy differs. Declare the template only (delete the body at 202) if every GetDef<T> of the row is called out of line in retail (check the others in the object)
- 0042b636 (size, 16 bytes): `public: unsigned int __thiscall std::list<NUISystem::CActionParam *, std::allocator<NUISystem::CActionParam *>>::size(void) const`. Sources: FableWin; 1 landed binders. std::list<CActionParam*>::size() const; the same 16 bytes as 0042b677: same remark
- 0042b677 (size, 16 bytes): `public: unsigned int __thiscall std::list<long, std::allocator<long>>::size(void) const`. Sources: FableWin; 1 landed binders. std::list<long>::size() const; the home is a 16-byte count loop, the default header body gives 46 bytes in 0041e6d3: look for the size() variant of the header first
- 00401400 (speed, 49 bytes): `void __stdcall `vector dtor iterator'(void *, unsigned int, int, void (__thiscall *)(void *))`. Sources: Ego_r; 12 landed binders. compiler helper `vector destructor iterator`, emitted by VC7.1 itself (ruling A, 2026-12-22): ordinary pick-any home, no table-only line. Home source: src/00401400.cpp (draft), form of landed 004038c0 (??_H)
## Order
- 0041e6d3 (3,189 lines, /GS, pragma line 22, includes 85-121) and 00cbfb7d (pragma line 4, includes 16-93) are the only real edits; all names of both rows are done here. After PLACEMENT_1.
- 00cbfb7d ALSO holds the 20-byte copy of 004115a0 (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE): do it here as FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY (fable_string.h 379; needs _COMPARE_BODY, which the row has; no size pragma above the include). HDR_STRINGEQ only lists it.
- 0041e6d3 also holds the differing copy of map operator[] 0042d5b1: add FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY here. HDR_MAPINDEX_2 only lists it.
- Both rows are named in sheet or kit `mfind_string`: ask before you start; 0041e6d3 has claim lines of A and B.
## 00401400 (`??_I`)
- Home: src/00401400.cpp destroys the member array CBlendedEnvironmentTheme::TextureSets[3] (shared header engine/CBlendedEnvironmentTheme.h), /O2 /Oy /W3, no /GX. Same body text as landed 006b5d80, whose object on disk holds the helper in 49 bytes, equal to retail; so every other copy the home emits is one 006b5d80 emits already. Leaf line `??_I@YGXPAXIHP6EX0@Z@Z`. NOT compiled as a home. Fallback: `delete[]` over an array of a class whose destructor is only declared.
- The behaviour test declares the old function by name: rewrite it on the form of tests/00/40/global_vectorconstructoriterator_004038c0_test.cpp (count and order of the destructor calls, zero count).
- Copies: every measured speed copy is equal (rows.tsv); no edit. Four size rows emit it: 00cbfb7d (measured 42 v 49 bytes), 01228ed8, 0121a7ca, 0121f86f (not measured; the same setting, so 42 bytes is inferred). As the home turns pick-any they must be equal or go in the same kit.
- The helper cannot be declared only. GOTCHAS line 553 says compiler-generated copies take the setting at the end of the file (inferred for ??_I). Compile first: 01228ed8 (54 lines) with a last line `#pragma optimize("", on)`; its leaf _$E2 and its _$E1 must stay size code and equal. Works: same line in 0121a7ca and 0121f86f, and in 00cbfb7d only if every other template copy it changes ends up equal (R-NF409-2). Fails: hand 00401400 back alone; nothing else in this sheet depends on it.
- 0122a20a is right and emits no copy.
## Rows: 24 at most to edit (15 certain, 8 only if the compare differs, 1 mode mismatch)
- certain: 00401400 00401490 0041e6d3 0042b144 0042b636 0042b677 004ff900 00519230 009d4f10 009d4f90 00cbfb7d 00cd3c8b 0121a7ca 0121f86f 01228ed8
- compare first, likely no edit: 006c5d70 00bb6520 00cf02a0 00dc3ea0 00dcc000 00e8a2b0 00e998f0 00ebcf70
- mode mismatch, edit: 00821a80
- measured equal, NO edit: 006b7380
- switches used: FABLE_RETAIL_STLP_LIST_SIZE_DECL (stlport/fable_containers.h); FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 00401400 0041e6d3 009d4f90
- also named in a kit or older sheet: 0041e6d3 (mfind_string), 009d4f90 (mfind_string), 00cbfb7d (mfind_string)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
- 19 further definers are measured DIFFERENT and are not in this sheet (compare.tsv): 0041c830>00490be0 0041c830>0057df85 0041c830>0058578b 0041c830>0058807d 0041c830>00595cc1 0041c830>00599e3f 0041c830>005a9cbe 0041c830>005aaf28 ...
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 7 homes and the edited binders)

## Left out of kit B_SH_PLACEMENT_2 (2026-12-22, B4)
- 00401490 0042b144 0042b636 0042b677, and 00821a80 with 0042b144: 0041e6d3 calls all four homes and its object holds copies that differ (15 v 16, 105 v 98, 46 v 16, 46 v 16 bytes). Account A holds 0041e6d3. When it is free, these go together with it.
- 00401400, and 0121a7ca 0121f86f 01228ed8 with it: the home draft src/00401400.cpp MATCHES, compiled for the first time. The size rows are the problem. Tried on 01228ed8: a last line `#pragma optimize("", on)` leaves the `??_I` copy at 42 bytes (retail 49), and the leaf reaches it.
  So the setting at the end of the file does not decide this helper; the inferred line of GOTCHAS does not hold for `??_I`.
- Added to the kit: 00cd3625 (00cd3c8b calls it; it is __destroy_aux<CScreenFilterSThingByPass*>). Claimed by B on 2026-12-22. Also added: 004509d9 (the `??_G` of pair<const long, CCharString>, which 00451b4b calls).
- 004ff900 and its caller 00820f80 are out too (both claimed by B). Both match (sources: p9_b4/k10/src). 004ff900 may not model the two classes itself; it needs two new declaration-only opt-ins:
  `void RegisterScriptedMapBrush(long, const CScriptedMapBrush&)` (public, both PDBs) in engine/CWorldMap.h (about 460 files include it) and `const CCharString& GetName() const` in engine/CScriptedMapBrush.h (25). 00820f80 needs none.
- 00519230 (home) is out, 00cbfb7d stays in. Step 6b does not let a home take a new name while a landed row, in the kit or not, calls a differing copy of it, and 00cbfb7d calls its own 100-byte copy (retail 118).
  FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY removes the copy but changes the leaf (74760 v 74778 bytes). Next try: a speed-mode body for map::operator[] as a new opt-in in stlport/fable_map.h (many rows include it).
  The home's source with the full name is p9_b4/k10/src/00519230.cpp and matches. Its callers 009d4f10 and 009d4f90 take the full name in this kit.
- 00666850: use the shared headers, but keep HEAD's strong stand-in of GetSubDef<CCreatureDef>; the shared pick-any body clashes with about ten landed strong copies (6b).
