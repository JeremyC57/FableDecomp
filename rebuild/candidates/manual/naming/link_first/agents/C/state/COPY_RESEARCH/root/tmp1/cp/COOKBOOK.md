# COOKBOOK: wrong copies (read after BRIEF.md; BRIEF.md wins where they disagree)

Basis: 287 pilot rows P01..P06. Every claimed draft (248 cured, 11 partly) was compiled again with try.py: OWN EQUAL in all, WRONG used 0 in all
"cured". After the review: 238 cured, 3 cured-by-names, 10 partly, 36 open (28 not cured + 8 refused, section Refused).
Paths: CP=/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp, drafts $CP/out/drafts/<ROW>.cpp, corrected drafts $CP/out/drafts/mended/<ROW>.cpp.
"SIZE" = optimize("s"), "SPEED" = the command line /O2. (NN rows) = pilot rows, each row counted once under its main cause.

## 0. Order of work for one row
1. Is the row THIN (its source only includes another row's source)? Then cure the host, section 14. Is the row a HOST? Then section 14 too.
2. Look at the home column first, not at the row. The table in section 1 answers most rows with one line.
3. `copy.py HOME` shows the home row. Is the home SIZE or SPEED? Compare with the mode of your row: wrong mode = causes 1-5.
4. Apply ONE change, try.py, look at OWN and at WRONG used, then the next change. Do not start by rewriting the source.
5. After the last change remove every device again, one at a time. Four pilot drafts held a noinline / FORCEINLINE that did nothing.
6. Lines you write yourself: `inline` on every explicit specialization with a body (trap T1); a marker line for every inline control (T2).

## 1. Quick table: home -> first thing to try (counts: large run, first 1,773 rows found so far)
| home | symbol | copies | try first |
|---|---|---|---|
| 0040f020, 004365b0 | CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound (SPEED) | 281 | cause 1; if the unit also has SIZE homes cause 3 |
| 0041cce4, 00429a45 | ??_GCAnimFilterBase / NoGroup (SIZE) | 95 | cause 4, both CANIMFILTER switches |
| 004294e2, 004292c0 | _Rb_global::_M_decrement / _M_increment (SIZE, frameless) | 86 | cause 2 |
| 004d6915, 004d6931, 0065d7ba, 004a9710 | ??_G of CIntelligentPointer<T> | 142 | cause 5 |
| 00000000,... | ??_GCIntelligentPointer (no template) | 45 | cause 5, local class: use the shared header |
| 004aaa60 | CScriptThing::GetPThing | 52 | cause 9, one switch |
| 00485420 | ??_GCMemoryDataInputStream | 32 | thin rows of 00993b50, section 14: one source cures all |
| 00485815, 0057ff92, 0042af3c, 0042b040 | GetSubDef<T> / GetDef<T> | 74 rows | cause 7 |
| 00429950, 0042aab3, 00411570 | CCharString compare | 25 rows | cause 11 |
| 00485dbc | vector<CComponent*>::_M_insert_overflow | 19 | cause 12 |
| 0053fd00, 00429f43, 00428b10, 00429c15 | ~CAction, CCountedPointer members | 72 | cause 6, then 2 |
| 00cdf160, 00cddb10, 006e7bd0, 006e7b80 | CIsThing predicates, MovieBase | pilot 36 rows | section 15, do NOT work on them |
Trial on 20 rows outside the pilot, one mechanical change each: LowerBound 5 of 6, CAnimFilter 4 of 4 (both switches), GetPThing 4 of 4,
CIntelligentPointer 3 of 6 came out OWN EQUAL / WRONG used 0. Try the mechanical change before you read the source.

## 2. When VC7.1 chooses SIZE or SPEED (measured with small test files; everything below follows from this)
- Instance of a function template, member of a class template, ??_G of a class template: the mode at the END OF THE FILE. A pragma round the template,
  round the use, or round an explicit instantiation has no effect.
- Explicit specialization, ordinary (inline) function: the mode at its definition.
- ??_G of an ordinary class: the mode at the CLASS definition, also when the destructor stands outside or is implicit. Not the mode at the
  constructor, at the use or at the end of the file.
- Specialized constructor of a class template: ??_G takes the mode at the next declaration AFTER the constructor (hence the extra `class T;`).
- Many header switches (*_OWNER, *_SIZE_BODY, *_SPEED_OWNER) end in optimize("", on). A size pragma ABOVE that include is cancelled: put the row's
  own pragma BELOW the includes.

## 3. Causes, by frequency

### Cause 4. SIZE home, copy made at SPEED (38 rows; 35 cured, 2 refused, 1 partly)
Recognise: DIFF at e / f or inside, home a few bytes shorter, `pop ecx` instead of `add esp,4`; the row has no optimize("s").
Cure, in this order:
a) An existing switch. grep the home address in the header first. Proved ones:
   `#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27` + `#define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY` (0041cce4 / 00429a45);
   `FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY` (0042aab3); `FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY` (00450e3a; replaces
   PALETTE_VECTOR_BASE_SIZE_PASS30 when only the base is wanted); `FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW`.
b) A new header of the pilot: stlport/fable_vector_float_copy_size.h (00477428, 24 copies in the large run), stlport/fable_vector_long_assign_size.h
   (00454886; first include), stlport/fable_vector_c3dvector_grow.h (0066e370), stlport/fable_vector_ccharstring_dtor.h.
c) An explicit specialization with the STLport text of the shared header, word for word:
       namespace std {
       #ifdef _MSC_VER
       #pragma optimize("s", on)
       #endif
       template<> inline void SomeTree::_M_erase(Node* x) { /* the text of stlport/fable_map.h */ }
       #ifdef _MSC_VER
       #pragma optimize("", on)
       #endif
       }
d) ??_G of an ordinary class: optimize("s", on) / ("", on) round the CLASS, as a header switch (FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER, inc_P01).
Models: 00863110 (a), 006632a0 (a, both), 008894a0 (b), mended/006dc1b0 and 0074fce0 (c), 00535ab0 (d).
Does not work: a pragma round the template or round its use; `optimize("s", on)` at the end of a file whose own row is a template instance.

### Cause 1. SPEED home, copy made at SIZE because the unit ends in SIZE (23 rows, all cured)
Recognise: row has `#pragma optimize("s", on)` (or /O1); home SPEED (0040f020 004365b0 00440590 004428f0 004a9710); DIFF at e (or at 0 with a y pragma).
Cure, after the last function:
       #ifdef _MSC_VER
       #pragma optimize("", on)     // the template copies of this unit are SPEED in Fable.exe; VC7.1 gives them the mode at the end of the file
       #endif
With /O1 in the flags use `#pragma optimize("ty", on)`. Models: 005c155b, 00659295, 007bea53, 0065a075 (/O1).
Reverse (SPEED row, all copies SIZE): `#pragma optimize("s", on)` at the end; 00541390, 0078f820, 00706290.
Does not work: when the unit has SPEED and SIZE homes together (cause 3); when the row itself is a template instance (OWN changes);
rows without any pragma (004b0b90 in the trial: another cause, local CVectorMap text).

### Cause 2. The y pragma (19 rows alone, about 15 more as one step of several; all cured)
Recognise: DIFF at 0, the copy starts `push ebp / mov ebp,esp`, the home does not, copy 3 or more bytes longer; row has `#pragma optimize("y", off)` or /Oy-.
Cure: delete that line, keep optimize("s", on). VC7.1 frames the row itself, OWN stays EQUAL. Models: 0045dbf2, 0059d1b1, 0065fa5e.
- Row is an _Rb_tree member that creates nodes: also flags `/d2inlS20` ALONE (no /Oa) with its marker line; 0045c212, 00461a40, 00469639, 004ec3b1.
  The flag breaks 00465dbc (158 bytes): there delete the pragma only.
- CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_YOFF_TU then becomes `..._SIZE_BODY_SON_TU`.
- A home with a frame pointer (0042af3c, 00485dbc) keeps its frame: those header bodies set it themselves.
Does not work: `optimize("y", on)` at the top; keeping the pragma "because the row needs the frame" without trying.

### Cause 5. ??_G of CIntelligentPointer<T> (20 rows, all cured)
Recognise: home ??_G?$CIntelligentPointer@V<T>, 30 bytes, DIFF at e. Home SIZE except 004a9710 (CThing, 28 bytes, SPEED: cause 1).
Cure, existing switch first (one per T), above the include of engine/CIntelligentPointer.h, no optimize pragma above it:
       0065d7ba CThingObject        #define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
       004d6915 CThingCreatureBase  #define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
       004d6931 CThingAICreature    #define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
Any other T (CThingMarker, CVillageTask*, ...), new file inc_P03 = inc_P04 = inc_P05 (byte-identical):
       #include "engine/CIntelligentPointer.h"
       #define FABLE_SIZE_OWNER_POINTEE CVillageTaskBase
       #include "engine/CIntelligentPointer_SizeOwner.inl"
Models: 007b9b40, 0091c6a0, 008e0060 (switches); 0093fa90, 007b6ef0 (.inl); 00940310 (two types).
Local class CIntelligentPointer (template or not; the "00000000" home): delete it, use the shared header; 007f3b60, 007b6ef0, 00941210.
Wrong members instead of ??_G: FABLE_RETAIL_CINTELLIGENTPOINTER_COPY / _ASSIGN; 004a3740, 00738d70.
Does not work: a size pragma round the use; the switch while a local class of the same name stays in the row (0074da40, 007af8f0).

### Cause 8. Destructors: written, declared or implicit (21 rows, all cured)
Recognise: home ??_G or ??1; the copy calls ??1 where the home has it expanded, or the reverse; or the copy stores a vtable that the home does not.
- Home ??_G has the destructor expanded, row declares it only: use the shared header's inline / implicit destructor. FABLE_RETAIL_CSURFACE +
  _CSURFACE_COPYFROMMEMORY (0066ccc0), FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR (00c5ff50),
  FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR (004abf40). A home without a store of the own vtable = implicit: remove the declaration (00f34f80, 00bedb60).
- Row IS ??1 and the home ??_G calls it: `auto_inline(off)` / `(on)` in #ifdef _MSC_VER round the definition + marker; 00a127d0, 00ac3b80.
- ??1 called at one scope end only and expanded elsewhere: inline_depth(0) at that closing brace + marker; 00a914b0, 00a92740.
- Home is ??_E (vector form, "DIFF at 0", 43 bytes): the unit needs an array new of the class, in an unnamed namespace, line
  `// Fidelity: scaffolding, not retail`; 00c3d7b0, 00c3f600.
- Copy not made at all, but wanted: helper in an UNNAMED namespace with the same Fidelity line (GOTCHAS nf86 / nf88); 006e7b40, 00bc5e90.

### Cause 13. Stand-in body or missing body of a callee (20 rows; 16 cured, 3 refused, 1 partly)
Recognise: names StandIn.., Sink, "same-TU stand-in" in the comment; copy much shorter than the home.
Cure: 1. declare it only (cause 6). 2. If OWN changes, the compiler must see the body: write the text of the HOME ROW, `inline`, and look at the
callee's own callees in the same way. Models: 005c66b2, 005c8459 (inline under auto_inline(off), marker), 00abc1b0, 006fb640, 00c4aeb0.
Often `inline` alone keeps the call (mended/00a0ef90, mended/00af5770): add noinline only when try.py says so.
Does not work: a body with other effects than the home; a strong second definition (T1).

### Cause 6. Declare only what retail calls (18 rows, all cured)
Recognise: OWN calls the home out of line (dis.py of the row), the home is of the other mode, the row does not need its body.
Cure: existing switch, each a one-line define: _CCOUNTEDPOINTER_CALLED_CTOR (00540620), _CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (005ccf0e),
_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY (00655eea), _CACTION_ORIGINAL_DTOR_DECL_PASS26 (0059d270), _CREGION_ASSIGN (0051ab90),
_STLP_TREE_MERASE_DECL_ONLY (00797e30), _STLP_BITSET_TEST_DECL (005729d8), _STLP_VECTOR_ASSIGN (007db2e0); all with the prefix FABLE_RETAIL.
Else a member specialization without a body:
       namespace std { template<> void vector<unsigned long>::_M_insert_overflow(unsigned long*, const unsigned long&, const __true_type&, size_type, bool); }  // 0x00464ACE
Models: 005178a0, 00834530, 00854dd0, 00a71910. Always look at OWN: a visible body also tells VC7.1 what the callee does not touch.
Does not work: a declared-only specialization of a MEMBER TEMPLATE (cl fails, C1001). Then the true body in the right mode.

### Cause 7. GetDef<T> / GetSubDef<T> (17 rows, all cured)
Recognise: home GetDef@ / GetSubDef@ / CDefPointer Release; the row has local def classes and FindDef / GetDef_<addr> / stand-in bodies.
Cure: remove local def classes and stand-ins, plain `CDefPointer<const T>` locals, and these switches for the T you need:
       #define FABLE_RETAIL_CDEFINITIONMANAGER
       #define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
       #define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY      // 0x0042AF3C
       #define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
       #define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
       #define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY         // 0x00485815; _CAPPEARANCEMODIFIERDEF_ = 0x0057FF92
       #define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY            // 0x00485033, 0x0048550C
       #include "engine/CDefinitionManager.h"
_GETSUBDEF_<T>_SIZE_BODY exists in CDefinitionManager.h for: CTattooDef CCarryableDef CAbilityDef CEntitySoundDef CCreatureDef CAppearanceDef
CWeaponDef CStockItemDef CAugmentationDef CAppearanceModifierDef CInventoryItemDef.
Models: 00666850 (GetSubDef), 005b5be6 (three lookups), 008ed1f0 (GetDef), 008c89d0. By name: FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26 (00408820).
Does not work: an empty local `class CThingObjectDef : public CDefClassBase` (00706040 family still has it: replace by engine/CThingObjectDef.h).
Trap: engine/CVillageDef.h with the switch set of 00659164 makes cl run without end.

### Cause 9. Local class or local STL model (16 rows, all cured; 3 of them by names)
Recognise: the source has its own `class CScriptThing`, `CSurface`, `struct allocator`, `_Rb_tree`, ...; comment "stand-in", "local model".
Cure: shared header and its switch. GetPThing 004aaa60: delete the row's own inline body, `#define FABLE_RETAIL_CSCRIPTTHING_INLINE_GETPTHING`
(008a4910 and 6 sisters; 4 of 4 in the trial). Models: 009c8990 (fable_map.h), 00f36f40 (vector), 004fbf60 (CCountedPointer), 00487b80.

### Cause 10. Switch set of the home row not taken over (16 rows, all cured)
Recognise: row and home row use the same header but different defines.
Cure: list the FABLE_RETAIL_ defines of the HOME row and add those that act on this function. Models: 0049ffd0, 004b4f30, 00972830, 008a8010, 00ad7120,
0053a0a1 (map<ulong,CUIState>: _STLP_TREE_BOUNDS_OUTOFLINE + _STLP_CUISTATE_MAP_OWNERS_PASS28, both are needed).

### Cause 3. Mixed unit: SPEED LowerBound together with SIZE homes (15 rows; 14 cured, 1 refused)
Recognise: 0040f020 / 004365b0 plus at least one SIZE home in the same row.
Cure:
       #define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER                // 0x0040F020
       #define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0
       #include "rebuild_abi.h"
       #include "engine/CVectorMap.h"
       ... all other includes ...
       #ifdef _MSC_VER
       #pragma optimize("s", on)      // below the includes
       #endif
and delete the y pragma (cause 2). bitset::test 00410de0: _STLP_BITSET_TEST_SPEED_BODY or _STLP_BITSET_TEST_DECL.
Models: 0057b0f7, 00493efc, 005a8c66 (six homes), 005ee77c, 006610c7.

### Cause 11. CCharString less / compare (9 rows, all cured)
Cure for map<CCharString,..>: FABLE_RETAIL_CCHARSTRING_LESS_INLINE, _CCHARSTRING_FORCEINLINE_LESS, _CBASICSTRING_LESS_BODY,
_STLP_LESS_CCHARSTRING_SIZE_BODY; 006bc4d0, 006c3620, 00595cc1, 007ae870. operator< written out: `long result; ... return result < 0;`; 00af28c0, 00cb66e0.
Only a call in the row: drop _CBASICSTRING_LESS_BODY, declare (004dfdbb). Compare 00411570: 0065a075.

### Cause 12. vector<CComponent*>::_M_insert_overflow 00485dbc (4 rows, all cured)
       #define FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26
       #define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
       #define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
includes above the size pragma. Models: 0058578b, 00587bff, 00574576. 0058f649 needs _STLP_FILL_N_FASTCALL in place of the first line.

### Small causes
Tree step (3 rows): _M_increment / _M_decrement as static members with visible SIZE bodies, 0052a2d0, 004c4430; one store of the node, 00ad5630.
Calling convention (3): the copy takes its arguments from the stack, the home from ecx / edx: flag /Gr (006b6af0), _STLP_CONSTRUCT_FASTCALL (005b2337),
_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 (009b00d0).

## 14. Thin rows and hosts (9 rows; 7 cured, 2 open, 1 of them refused)
A thin row holds `#include "../src/compiled/XX/YY/.._<HOST>.cpp"`. List of all pairs: $CP/THIN_HOSTS.tsv (host, thin row; 5,989 rows on 3,361 hosts).
- Never change the thin row. Draft the HOST and test it with an overlay: <dir>/tu/src/compiled/XX/YY/<host file>, `--inc <dir>/tu/include`.
- A host draft must keep EVERY function that its thin rows need. Compile each thin row with the overlay before you answer.
- Proved hosts: 00993b50 (33 thin rows, 29 compiled again, all right), 004b5500 (4), 00981410 (7), 009e2e30, 00519cd0, 0081d580, 00c28870 (cures 012134d1).

## 15. Do not work on these (36 pilot rows: 23 + 13)
CIsThing pair (00cdf160, 00cddb10, 004ab170) and MovieBase pair (006e7bd0, 006e7b80): retail holds both forms from different units, no text of
one unit gives both. Answer kind "open", grp "CIsThing-pair" / "MovieBase-pair", left "link order". Rows that call 00e241b0 or 006e7ab0 belong here too.
Other homes of such a row are still cured ("partly"), e.g. _STLP_TREE_MERASE_DECL_ONLY in 00d4dea0.

## 16. Which form is to be used (the pilot agents differed)
1. LowerBound: end-of-file pragma when ALL wrong homes are SPEED; the two SPEED_OWNER switches when the unit is mixed.
2. CIntelligentPointer<T>: existing switch for the three types of cause 5, .inl only for other types. Tested: 009482a0, 00966da0, 00940310, 0074cc90 and
   00793a80 (delivered with .inl) come out the same with the switches. Never both for one T: both define the same specializations.
3. GetSubDef: switches of engine/CDefinitionManager.h. engine/CDefClassBase_GetSubDef.h only if the row includes it already (one or the other per unit,
   the header says so). Hand-written specializations (00659164, 005b4eba) only when no switch for the T exists.
4. y pragma: deleted. Keep it only if OWN really changes (005b4eba: round the frame-pointer lookups only; 007bbe34, 006610c7, 0065b6dd: below the includes).
5. sort_heap: declared only when the row calls it (0081d580); STLport chain when the row's unit holds it (009205d0).
6. vector<ulong>::_M_insert_overflow 00464ace: declared only (005178a0); FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 when OWN needs the body (009cd140).
7. CSurface: engine/CSurface.h (0066ccc0), not a local class (00642a30: port it when it is landed).
8. ~CScriptThing 004ab170: _CSCRIPTTHING_INLINE_DTOR when the row destroys or copies one (004abf40); _EMPTY_SCRIPT_THING_CLEANUP_PASS31 when it is the constructor (006e7b40).
9. RoughArea searches, prefix FABLE_RETAIL_CTHINGSEARCHTOOLS: _ROUGHAREA_THISEND + _ROUGHAREA_CELL_BYTEOFFSET (008a8010, 008a86c0) or _ROUGHAREA_EGOD (00972830, 0095ab50): what the HOME row defines.

## 17. Header changes
Changed twice or more, one hunk each, they do not overlap; merge the hunks, never copy a whole file over another:
- stlport/fable_containers.h: inc_P04 (_STLP_TRUE_TAG_POD, _STLP_VECTOR_RANGE_INSERT_COPY_PTRS), inc_P05 (_STLP_VECTOR_FILL_INSERT_NOINLINE), inc_P06
  (_STRIPIFIER_VECTOR_COPY_CTOR_PLAIN). Merged overlay of all pilot headers: $CP/out/drafts/inc_merged; 15 drafts of P01 and P03..P06 compiled with it, OWN EQUAL, WRONG used as before.
- engine/CIntelligentPointer_SizeOwner.inl: three identical copies, land once.
Text conflicts: none. To mend before landing: _STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER (fable_map.h, inc_P05) uses __forceinline without a marker line.
Large run: a new switch goes to CURES.tsv / HEADERS.tsv at once; look there before you write one.

## 18. Traps
T1 Strong copies. An explicit specialization without `inline`, or a member body of another row, is a second strong definition (LNK2005) although try.py says EQUAL.
   Write `template<> inline` + `#ifdef _MSC_VER` / `__declspec(noinline)` / `#endif`, never "noinline #else inline". Affected drafts, all mended and proved:
   006cade0, 00877c40, 00bef2b0, 00befa20, 00afcc30. Use the files in drafts/mended.
T2 Marker. Every inline control on a function that had none needs `// Inline-budget: <device> -- <sites; evidence>` naming the device that is really there
   (00ec1ef0 names none and has none: delete the line) and #ifdef _MSC_VER round declspec. Switches of shared headers that force or forbid inlining
   (.._FORCEINLINE.., .._OUTOFLINE): most landed rows have no marker, so they were not refused; new drafts add one line.
T3 Scaffolding functions: only in an unnamed namespace with the Fidelity line. mended/008077b0 has this form (its first draft had a strong Keep_008077b0).
T4 FABLE_NOINLINE does not exist. FABLE_FORCEINLINE / FABLE_FASTCALL need fable_compiler.h / rebuild_abi.h first.
T5 inline_depth(0) stops __forceinline as well. Implicit constructors and destructors keep the depth of their first use.
T6 Do not lose the comment head of the source (Callees, Layout, Shape). 00658fa2 lost parts of it: restore them when it is landed.

## 19. Refused (kind set to "open", reason in "left")
| row | reason | state |
|---|---|---|
| 006dc1b0 | noinline not needed, no marker, strong copy | mended draft proved |
| 00771660 | FABLE_FORCEINLINE not needed, no marker | mended draft proved |
| 00a0ef90 | noinline + auto_inline(off) not needed, no marker, no #ifdef | mended draft proved |
| 00af5770 | noinline on __copy not needed, no marker; second strong ClearDecal | mended draft proved; old auto_inline pair still needs its marker |
| 005079c0 | two FABLE_FORCEINLINE without marker (needed: OWN differs without) | write the marker; try engine/CMemoryDataInputStream.h |
| 006594bb | invented FORCEINLINE helper FindTC, no marker (needed) | member with the retail name, write the marker |
| 00ecbdf0 | `goto Exit` and an extra block only to steer inline_depth | was "partly"; the second copy is of section 15 |
| 00f3e120 | removes 7 functions that thin rows of this source need | cure the whole unit, or give the 7 rows their own sources |
Not to be landed as they stand, though the cure is right: 005150e0 (thin; land drafts/owner_00519cd0.cpp), 004b4a10 (thin; land drafts/owner_004b5500.cpp).
Kept, marker line missing on a control that the source had before: 004636cf, 009cd140, 0052a2d0, 009205d0, 00ad5630.
