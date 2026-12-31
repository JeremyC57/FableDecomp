# C_NCURE_14: 131 rows on the shared classes and the shared STLport text (particles, engine scene, sound, cutscenes, state groups)

Texts and tests by account C (saved 31 Dec, never built); checked, built and gated by editor ED5 of account A. 121 sources change, 4 unwind rows gain only a `// Flags:` comment, 6 sources stay as at HEAD. 102 tests change. 15 shared headers change behind switches that are off by default. No function of a row changes a byte. No new row. No `__asm`, naked, `_emit` or volatile, and no novtable that HEAD does not have.

**On top: open work and what needs reading**

- **OPEN WORK, 28 rows keep HEAD's test, which holds a copy or a model of the function** and links without the object of the row (MODEL_TESTS.tsv). These are not evidence. The function itself equals Fable.exe in all of them. Rows: 0x00B4A700 0x00B665E0 0x00B73760 0x00BDF100 0x00D2ED20 0x00D321C0 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E54990 0x00E6BC50 0x00E6DA80 0x00E78100 0x00E87030 0x00E8A2B0 0x00E9A970 0x00E9B240 0x00E9BE60 0x00ED0B10 0x00ED5F50 0x00F33D90 0x00F35B40 0x00401400. Measured by linking every test without the row's object: these 28 link, the other 103 do not (logs/tests_linked_alone.tsv). 0x00F2D6E0 is one of the 103 and keeps HEAD's test.
- **0x00401400, `vector destructor iterator`:** the compiler writes this function itself now, because the row's source destroys a class with an array member (scaffolding, marked so in the file); HEAD had it as a hand-written function with a stand-in name. It is one of the 28 rows: its test is HEAD's model and does not run the function that the compiler writes. (Its line in MODEL_TESTS.tsv has the general wording of that list.)
- **0x0121F86F has a helper that C's draft does not name, `ReferenceDestructorIterator`:** without it the object's copy of 0x00401400 has 42 bytes, with it 49 as in Fable.exe. The function itself is equal both ways.
- **Copies without a home: 785 gained, in 67 rows** (logs/COPY_NOHOME.txt). No function of a row and no class table reaches them, and no table gives them an address, so they are not compared with Fable.exe.
- **Lines of the kit written by hand, not by the builder:**
  - RENAME.tsv, last four lines (0x00CAF230 0x012171E0 0x012171E8 0x012171F3): `~CBaseObject` becomes `~CMyBaseObject`, 0x00CACAF0. The call stands only in the copy of `~CDeferredCommand` in these objects, so the builder writes no line. Without the lines step 5 stops: "debt copy changed". The copy has the same 117 bytes as at HEAD, only the callee's name changes. Retail's `~CDeferredCommand` 0x00CAF480 calls 0x00CACAF0 at both places, and reloc_bindings.tsv has the name.
  - EXPECTED_MOVES.tsv, one line: 0x00CDBDC0 goes to agree_descriptive, not agree_std as the builder predicted, because DESCRIPTIVE.tsv has a line for it.
  - SELF_MULTI_OK.tsv, six lines: five functions that the compiler numbers per file (`_$E1`, `_$E2`), and 0x00CAF230, which takes the name that its three unwind rows have at HEAD.
  - DATUM_WITNESSES.tsv: 0x0122A20A, new hash, because the file that it includes (0x0121F86F) changed.
- **Changes to C's texts by ED5:** 0x00C754A0, comment line `// Flags: none` is now `// Flags: /EHsc`; the catalog name of 0x00401400 is `` `vector_destructor_iterator' `` (the spelling of the landed sibling 0x004038C0) instead of C's `` `vector dtor iterator' ``; engine/CPersistContext.h and engine/CEngineSceneMap.h are joined with the text that landed since (no conflict). C's relabel of 0x00CDBDC0 is left out: HEAD's catalog name is better.
- **Header changes that are not pure additions:**
  - engine/CEngineScene.h: joining it with the head gave a conflict, and C's text was taken. Against the head three lines go; the guard round `RenderStats` is written anew.
  - engine/CEngineSceneMap.h: one `#ifdef` becomes `#if defined(..) || defined(..)`.
  - engine/CEngineSceneRenderStats.h, engine/CEngineSubPrimitive2DSprite.h, engine/CQ_GuildTrainingWoodsMeleeScript.h: `FABLE_STATIC_ASSERT` becomes `FABLE_STATIC_ASSERT_AT` with HEAD's line number, so that the text of other rows stays the same.
  - engine/CEngineSubPrimitive2DSprite.h: the destructor is not declared when FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS is set, as in engine/CEngineSubPrimitiveSprite.h. The deleting destructor 0x00BB1760 calls 0x0099A300 in Fable.exe, so the class has no destructor of its own.
- **Three rows get a compiler flag that HEAD does not have** (CATALOG_EDITS.tsv). Their own functions are equal with and without it. The flag is for the copies, bytes with the flag / without:
  - 0x00AFE9B0 `/Gr`: 0x00440F00 276 / 279, 0x00AFE6F0 203 / 216, 0x00AFE7C0 308 / 321. The function reaches all three.
  - 0x00C3D7B0 `/EHsc`: 0x00C3D9A0 84 / 124.
  - 0x00C754A0 `/EHsc`: 0x00C75410 36 / 38.
  - The builder reads flags from the catalog, so it ran on a local, unreferenced commit with these three lines only. No branch or tag holds that commit. The stage does not hold build_candidates.ps1. The gate ran on the real head, see "Base".
- **0x00BB1760 and pad_align.tsv:** the list named the row by its old stand-in name, and step 7d refused it. The coordinator changed that cell on the head (2ce2352958) to `??_GCEngineSubPrimitive2DSprite@@UAEPAXI@Z`; the row needs that line.
- **Text that steers the compiler and that HEAD does not have,** all from C's texts. Each piece was taken out once: table "Pieces". Helpers: 0x00AF6550, 0x00BBDAD0, 0x00C3D7B0, 0x00C3F760, 0x00F38990 (two) and 0x0121F86F (`ReferenceDestructorIterator`). They are scaffolding, nobody calls them, and they are not in Fable.exe.
- **0x00B942A0 `CEngineScene::RenderSceneAndCheckVisibility`** has a static helper `RenderCellAndCheck`; no PDB has a function of that name. C measured that without a helper 12 of 321 bytes differ at best. Not measured again.
- **New local classes in a source; ship.sh stops on them until SHIP_LOCALMODEL_OK=1 is set. No shared header has one of the three names:** 0x00CAF230 `CMyBaseObject` is HEAD's local `CBaseObject` under its retail name; 0x00401400 `CArrayOwner` and `CElement` make the compiler write its `vector destructor iterator`.
- **Homes that go from ordinary to pick-any (HOME_CHANGE.tsv), all on the MAY list of home_change.py:** 0x00401400 0x00BC9B80 0x00BC9C30 0x00F28BA0 0x00F34F80 0x00F35780. The words "MAY line wanted" in two lines of that file are out of date.
- **Work for the coordinator after landing:** rebuild/oracles/link_order_rings.tsv, the line of 0x00AF6B90 (partner 0x00AF6550). The row is a thin row of 0x00AF6550 now, both have one class text.
- **Two class tables leave an object (VT_GONE.tsv); neither row uses them:** `CScriptGameResourceObjectBase` leaves 0x00E6DA80 and is written by 0x00D2ED20; `CFloatAllpassSection` leaves 0x00C754A0 and is written by 0x00C74F60.
- **0x00BC9C30:** the unused copies of `~CEngineSubPrimitiveBase` and `~CEngineSubPrimitiveSpriteTrail` have no home, as at HEAD. The cure belongs to 0x00BCA6B0, which is not a row of the kit.
- **One address changes to a name that no PDB has:** 0x00CDBDC0, `_M_insert_overflow` of the vector of `CDataMarkerOutput::CElement`. Protected now, as in STLport; HEAD had it public. DESCRIPTIVE.tsv has the line. The other rows whose name is in no PDB (template instances, compiler helpers, vendor code) keep the name that they have at HEAD.
- **OPEN WORK, names of rows of the kit that are not settled, all as at HEAD** (tracker, after the kit): 0x00AF5090 `CParticleSystem::ClearParticle` still has two spellings; its caller 0x00AF56E0, not in the kit, uses the list types of the PDBs (another STL), the row and 0x00AFCC30 use STLport's. 0x00C94490 is agree_unverified. 0x0121A7CA, 0x01228ED8 and 0x0122ADB0 are standin (`_$E1`, `_$E2`, numbers of the compiler). The other 126 rows agree: 85 PDB, 29 std, 12 descriptive.
- **Two new switches are set by no row:** FABLE_RETAIL_CENGINESUBPRIMITIVESPRITETRAIL_CTOR_DECL and FABLE_RETAIL_CENGINETREEFILER_FINDID_DECL. Their rows 0x00BC9C30 and 0x00BC9B80 are thin rows of 0x00BCA6B0 and 0x00BCA510 now and do not need them. They are harmless and can go with the next change of these headers.
- **Correction for the name table:** `~CDeferredCommand` is 0x00CAF480. At HEAD the unwind rows 0x01217210 and 0x01217218 carry that name too.
- **Four rows of C's draft are not here,** they landed with C_ONE_16: 0x00B2D330 0x00BEF2B0 0x00BEFA20 0x00CBF9CF.

## Base

Head `b97ff612490fef6b419170b1a014e01a16aadd31` (origin/FullDecomp). Every replaced file has the hash that FILES.tsv gives for that head. Stage hash (sha1 over path and sha1 of FILES.tsv): `9f3ab5786849652a74465fc9301501ba30eeb272`.

## Proof

- **Full gate (land_check.sh, without LAND_PRE and LAND_BUILDER):** `KIT_C_NCURE_14_GATES_PASS`, run 2, 1542 s. Run 1 passed steps 0 to 8 with the same result lines and stopped at step 9 (booking), because the sparse worktree lacked HEAD's file pending/2026-12-10_codex_pass32/RESERVED.tsv; the file was put there and the whole gate ran again. The pre-check (LAND_PRE=1) cannot pass for this kit: it leaves out step 4w, and so reads 0x0122A20A as standin.
- **Bytes (step 4 and strict leaf check):** 131 of 131 rows MATCH or RELOCATION_MATCH with PASS (138 results: 7 thin and unwind rows are checked twice, once as includers of a changed source).
- **Tests:** KIT_TESTS C_NCURE_14 131 rows, 0 not PASS; the same tests ran again in step 4 of the gate (regrade 138 / 138 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)).
- **Header proof:** all 58,980 landed rows, source and test, old headers against new: 22 rows differ, all in the kit, 0 outside. Done on the older head bc50a4b7e3. On the head of this kit the gate repeats it for every landed row that includes a changed header. Gate: header equivalence: 33445 includers, 19 differ (kit rows only: yes).
- **Step 4c, call targets:** CALLTARGETS C_NCURE_14: 7352 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 10 funclet rows left out
- **Step 4d, data:** ROWDATA C_NCURE_14: 131 rows read, 1977 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- **Step 5, copies:** pk_all EQ 1039 NOADDR 2327 NEQ 0 (gained, NEQ_AMBIG included, of them debt copies changed: 0; owners' NEQ copies their HEAD objects also have, unchanged: 74; PK_DEBT copies object-identical to the landed emitter's: 0). no-home pick-any copies gained: 0 stopping, 785 listed (unbooked, unreached; NOHOME_gained.txt). 13 copies without a home that HEAD's objects have too change their bytes or a callee's name; none is reached by the row's function.
- **Step 6, class tables:** vtgate2: 81 objects with a vftable, 81 OK, 0 as recorded in VT_ACCEPT.tsv. One slot names a row that has a stand-in name at HEAD: 0x00F39D10, `??_GCSurfaceCompositor`, not in the kit.
- **Step 6b, functions that the row and another file define:** strong-definition pre-check: 131 row objects, 1045 self hits compiled, 0 clashes, 52 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt). new-self check (S2_CST-2): 101 new selves (5 homes define no copy, 0 anonymous-namespace), 14889 candidate objects read (2435 landed compiled, 0 not compilable), 2221 define the self: 2221 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
- **Step 7b, owner link:** owner link: 131 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=27; LNK2005 symbols or definers gained 0
- **Step 7c, rename equality:** 2 rows: 0x00B3ECA0 0x00E32310.
- **Step 7d, own functions against HEAD:** 129 rows LEAFEQ PASS; together with 7c 131 of 131 rows. SELECTION_CHANGE summary: 131 rows measured, 124 unchanged, 7 changed, 0 not measured. The seventh is the deleting destructor 0x00F388D0, which needs no line; the other six are in HOME_CHANGE.tsv. 0x00BB1760: alignment 1 to 16 accepted by rule R1e with its pad_align.tsv line (0xCC filler before and behind).
- **Access letters:** 1,537 names of the 131 objects that a PDB name set has: 0 with another letter. Control: 12,342 turned letters, all noticed.
- **Copies, my reader (used.py), before / after:** 750 / 969 equal to their home, 208 / 69 not. None that was right at HEAD is wrong now. (Step 5 lists 5 more that the reader does not see: `~CDeferredCommand` in 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 and the constructor of `CScriptDef` 0x00F28F90 in 0x00F2D6E0.)

**Expected name moves:** 0x00401400 split_fixable to agree_pdb; 0x0099A300 split_fixable to agree_pdb; 0x00BB1760 rtti_identified to agree_pdb; 0x00BEB550 split_fixable to agree_pdb; 0x00CDBDC0 split_unknown to agree_descriptive; 0x00F37570 split_fixable to agree_pdb; 0x00F388D0 rtti_identified to agree_pdb. Gate step 8: moves 7 expected 7, addresses that gain a spelling outside EXPECTED_MOVES: 0.

**Names without a home** that the 131 objects refer to: 98, HEAD's objects 123. Five stand in the new object only: `~CElement` (a local class of 0x00401400), `??_GCEngineSubPrimitiveBase` in 0x00BB1760, `~CEngineSubPrimitiveBase` and `~CEngineSubPrimitiveSpriteTrail` in 0x00BC9C30, `___CxxFrameHandler` in 0x00C754A0 (the C runtime). Step 4c finds none of them in a function of a row.

**Older logs.** logs/precheck.log and FINDINGS.tsv are from before the last kit lines: they name 0x0122A20A, and the pre-check also 0x00CDBDC0. The full gate has 7 moves of 7.

**Not checked.** ship.sh was not run (it works in the shared tree); its tests were repeated in the editor's worktree. The game was not run. C's controls (6,217 objects with one changed instruction; the tests let 842 pass) were not run again; the number is C's, of 29 Dec, for 134 rows.

## Copies that differ from their home

Step 5's own reading. All 74 differ at HEAD too (in the four `~CDeferredCommand` copies one callee has another name now). "used" means that the row's function or a class table of the object reaches it; 0x00B59780 is reached by a class table too, which step 5 does not see. Open work.

| home | function | bytes here | bytes in Fable.exe | | rows |
|---|---|---|---|---|---|
| 0x004649A3 | `void std::vector<unsigned long, std::allocator<unsigned long>>::_M_fill_insert(unsigned long *, unsigned int, unsigned l` | 282 | 264 | used | 0x00B21A50 |
| 0x00569FE0 | `void CPersistContext::TransferVector<float>(char const *, std::vector<float, std::allocator<float>> &)` | 188 | 180 | used | 0x00F2D6E0 |
| 0x006E7B80 | `CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase(void)` | 25 | 66 | used | 0x00E87030 |
| 0x006E7BD0 | `void * CScriptGameResourceObjectMovieBase::`scalar deleting dtor'(unsigned int)` | 46 | 87 | used | 0x00D2ED20 0x00D321C0 0x00E0A820 0x00E137B0 0x00E78100 0x00E87030 0x00E8A2B0 |
| 0x00CAF480 | `CDeferredCommand::~CDeferredCommand(void)` | 117 | 122 | used | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 |
| 0x00CDF160 | `void * NScript::CIsThingAlive::`scalar deleting dtor'(unsigned int)` | 30 | 45 | used | 0x00E87030 0x00ED5F50 |
| 0x004115A0 | `bool CBasicString<char>::operator==(char const *) const` | 20 | 88 | no | 0x00E87030 |
| 0x00415DD0 | `CCharString CDefString::operator CCharString(void) const` | 17 | 25 | no | 0x00E87030 0x00ED0B10 |
| 0x00485D1A | `void std::vector<long, std::allocator<long>>::clear(void)` | 41 | 11 | no | 0x00AF5090 |
| 0x00485FE8 | `void std::vector<CCharString, std::allocator<CCharString>>::clear(void)` | 13 | 11 | no | 0x00F2D6E0 |
| 0x00485FF3 | `void std::vector<long, std::allocator<long>>::push_back(long const &)` | 50 | 49 | no | 0x00F36F40 |
| 0x0049B760 | `void std::vector<CCharString, std::allocator<CCharString>>::resize(unsigned int)` | 40 | 101 | no | 0x00E54990 |
| 0x006E7B80 | `CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase(void)` | 25 | 66 | no | 0x00D2ED20 0x00D321C0 0x00D39330 0x00E0A820 0x00E137B0 0x00E78100 0x00E8A2B0 |
| 0x007E70E0 | `void CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::ReleaseData(void)` | 53 | 53 | no | 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E6BC50 0x00E6DA80 0x00E78100 0x00E87030 0x00E8A2B0 0x00E9A970 0x00E9B240 0x00E9BE60 0x00ED0B10 |
| 0x008AB980 | `CScriptThing & CScriptThing::operator=(CScriptThing const &)` | 25 | 74 | no | 0x00D643A0 0x00D67270 |
| 0x008ABD10 | `CScriptGameResourceObjectScriptedThingBase & CScriptGameResourceObjectScriptedThingBase::operator=(CScriptGameResourceOb` | 33 | 80 | no | 0x00D2ED20 0x00D321C0 |
| 0x00B59780 | `void * CEngineComponent::`scalar deleting dtor'(unsigned int)` | 30 | 44 | no | 0x00B3ECA0 |
| 0x00CD3699 | `void std::_Rb_tree<CCharString, std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Select1s` | 51 | 41 | no | 0x00D2ED20 0x00D321C0 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E6BC50 0x00E6DA80 0x00E78100 0x00E87030 0x00E8A2B0 0x00E9A970 0x00E9B240 0x00E9BE60 0x00ED0B10 0x00ED5F50 |
| 0x00CD3DA4 | `void std::vector<CScriptGameResourceObjectScriptedThingBase, std::allocator<CScriptGameResourceObjectScriptedThingBase>>` | 44 | 41 | no | 0x00D347B0 |
| 0x00F28F90 | `CScriptDef::CScriptDef(void)` | 1362 | 1388 | no | 0x00F2D6E0 |

`~CDeferredCommand` 0x00CAF480 and the deleting destructor 0x00B59780 differ because they call 0x00CACD60 and 0x00B59730, which Fable.exe expands there. Both are ordinary functions of other files at HEAD; written out in this kit they would be second definitions.

## Pieces that steer the compiler, each taken out once

| row | piece | own function without it | copies without it |
|---|---|---|---|
| 0x00AF6550 | helper DestroyDirectly | function equal | 0x00AF6B90 40 bytes; 0x00AF6570 gone |
| 0x00BBDAD0 | helper UseObject | function equal | 0x0041C500 51 bytes; 0x0041BE70 40 bytes; 0x0041BE50 gone; 0x0041C4A0 gone |
| 0x00C3D7B0 | helper CreateListeners | function equal | 0x00C33100 gone; 0x00C3D9A0 gone; 0x00C33110 gone |
| 0x00C3F760 | helper CreateVoices | function equal | 0x00C33100 gone; 0x00C3F6B0 gone; 0x00C33110 gone |
| 0x00F38990 | helper ReferenceDestructor<CSurfaceCompositor> | function equal | 0x00B2E6C0 gone |
| 0x00F38990 | helper ReferenceDestructor<CRenderTarget> | function equal | 0x009FBD00 30 bytes |
| 0x00EB3BA0 | noinline on IsValid | function 175 v 187 bytes | - |
| 0x00EB3BA0 | size mode round IsValid | function equal | 0x00CD23B9 11 bytes |
| 0x00F35B40 | auto_inline(off) round ~CEntityScriptBase | function equal | 0x00CDEBF0 98 bytes |
| 0x00F3A890 | inline_depth(0) round the resize call | function equal | 0x00F3A710 426 bytes |
| 0x00F3A890 | declared specialization vector<unsigned long>::operator= | function equal | 0x0045BC09 243 bytes; 0x0045BCE4 written |
| 0x00D17A80 | size mode at the end of the file | function equal | 0x004DA68A 33 bytes |
| 0x00D17A80 | specialized constructor of CSpawnedFunc | function equal | 0x00D13110 28 bytes |
| 0x00CD34C5 | frame pointer left out again behind the row | function equal | 0x004294E2 61 bytes; 0x004292C0 48 bytes |
| 0x0121A7CA | speed mode at the end of the file | function equal | 0x00401400 42 bytes |
| 0x01228ED8 | speed mode at the end of the file | function equal | 0x00401400 42 bytes |
| 0x0121F86F | helper ReferenceDestructorIterator | function equal | 0x00401400 42 bytes |
| 0x00E621F0 | declared specialization vector<CScriptThing>::_M_insert_overflow | function equal | 0x008AD5F0 284 bytes; 0x008ACA50 written |
| 0x00E64210 | declared specialization vector<CScriptThing>::push_back | function equal | 0x008AD5F0 287 bytes; 0x008ADF90 59 bytes; 0x00405C10 written; 0x008ACA50 written |
| 0x00E64210 | declared specialization ~vector<CScriptThing> | function equal | 0x008AC970 written |
| 0x00EE8870 | declared specialization map<CCharString, bool>::operator[] | function equal | 0x008ADF10 122 bytes; 0x0042AAB3 17 bytes; 0x0041C820 written |
| 0x00F2D6E0 | declared specialization vector<CCharString>::erase | function equal | 0x0043336A 104 bytes; 0x008AAC10 written |

## Switches that steer, each taken out once

125 pairs of switch and row, measured by ED5. Two of them change nothing in the object: FABLE_RETAIL_CCODALISTENER_LIFETIME and FABLE_RETAIL_CCODAOBJECT_CTOR in 0x00C3D7B0. They only declare constructors and can go later.

| switch | without it |
|---|---|
| FABLE_RETAIL_C3DVECTOR | 0x00B00DB0: function 1177 v 1177 bytes |
| FABLE_RETAIL_CARENAROUNDDEF_IMPLICIT_DTOR | 0x00F34FB0: copies 0x00F25B40 30 bytes |
| FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22 | 0x00F36F40: function 233 v 233 bytes |
| FABLE_RETAIL_CBASICSTRING_LESS_BODY | 0x00AF28C0: function 73 v 73 bytes; copies 0x00AF3000 92 bytes; 0x00429950 gone<br>0x00CB66E0: function 169 v 193 bytes; copies 0x00429950 gone |
| FABLE_RETAIL_CCHARSTRING | 0x00AF28C0: function 69 v 73 bytes; copies 0x00AF3000 97 bytes; 0x00429950 gone; 0x0042A990 gone<br>0x00CB66E0: function 143 v 193 bytes; copies 0x00429950 gone; 0x0042A990 gone |
| FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | 0x00D347B0: copies 0x0042AAB3 16 bytes |
| FABLE_RETAIL_CCHARSTRING_LESS_INLINE | 0x00AF28C0: function 59 v 73 bytes; copies 0x00AF3000 77 bytes; 0x00429950 gone; 0x0042A990 gone<br>0x00CB66E0: function 94 v 193 bytes; copies 0x00429950 gone; 0x0042A990 gone<br>0x00D347B0: copies 0x008ADF10 101 bytes; 0x0042AAB3 16 bytes; 0x0042A990 gone |
| FABLE_RETAIL_CCODALISTENER_LIFETIME | 0x00C3D7B0: nothing measurable in the object |
| FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW | 0x00C3D7B0: copies 0x00C33110 gone |
| FABLE_RETAIL_CCODAOBJECT_CTOR | 0x00C3D7B0: nothing measurable in the object |
| FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY | 0x00D643A0: function 1087 v 1090 bytes; copies 0x00704580 written; 0x007044D0 written<br>0x00D67270: function 1272 v 1224 bytes; copies 0x00704580 written; 0x007044D0 written |
| FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE | 0x00B39FB0: function 291 v 284 bytes; copies 0x00B38ED0 119 bytes |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE | 0x00B935C0 0x00BBDAD0: copies 0x0041C4A0 60 bytes; 0x0041C500 81 bytes; 0x0041BE70 gone<br>0x00B93660: function 85 v 118 bytes; copies 0x0041C4A0 60 bytes; 0x0041C500 81 bytes; 0x0041BE70 gone |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE | 0x00AF5090: function 582 v 657 bytes; copies 0x00440260 53 bytes; 0x00440D70 105 bytes |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR | 0x00AF5090: function 657 v 657 bytes; copies 0x0041C4A0 60 bytes; 0x0041C500 81 bytes<br>0x00B935C0 0x00BBDAD0: copies 0x0041C4A0 60 bytes; 0x0041C500 81 bytes; 0x0041BE70 gone<br>0x00B93660: function 85 v 118 bytes; copies 0x0041C4A0 60 bytes; 0x0041C500 81 bytes; 0x0041BE70 gone |
| FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x00B97B60 163 bytes |
| FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR | 0x00F357B0: copies 0x00F26DF0 30 bytes |
| FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_COPY | 0x00F28BD0: function 314 v 340 bytes; copies 0x00F28BA0 gone; 0x00F26F70 gone; 0x0042D9A0 gone; 0x00F26F40 gone; 0x0044F620 gone |
| FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR | 0x00F28BD0: copies 0x00F26F40 30 bytes |
| FABLE_RETAIL_CIVCOUNTEDPOINTER | 0x00B935C0: copies 0x0041C4A0 73 bytes; 0x0041C500 94 bytes; 0x0041BE70 36 bytes<br>0x00B93660: function 109 v 118 bytes; copies 0x0041C4A0 73 bytes; 0x0041C500 94 bytes; 0x0041BE70 36 bytes<br>0x00BBDAD0: function 72 v 79 bytes; copies 0x0043F450 21 bytes; 0x0041C4A0 73 bytes; 0x0041C500 94 bytes; 0x0041BE70 36 bytes |
| FABLE_RETAIL_CPARTICLEEMITTER | 0x00AE9450: SRC_FAIL; copies 0x00AE91D0 gone |
| FABLE_RETAIL_CPARTICLESYSTEM | 0x00AF90C0: SRC_FAIL; copies 0x00AF8F80 gone<br>0x00B00DB0: SRC_FAIL; copies 0x00A36EC0 gone; 0x00AF8F80 gone |
| FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE | 0x00AF90C0: function 588 v 588 bytes; copies 0x00AF8F80 gone<br>0x00B00DB0: function 1177 v 1177 bytes; copies 0x00AF8F80 gone |
| FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33 | 0x00AF5090: function 526 v 657 bytes |
| FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_LONG_SIZE | 0x00F2D6E0: copies 0x005815D6 188 bytes |
| FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR | 0x00F38990: copies 0x00B2E6C0 68 bytes |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR | 0x00D643A0: function 988 v 1090 bytes; copies 0x004AA840 gone; 0x008AB980 gone; 0x004AB170 gone<br>0x00D67270: function 1113 v 1224 bytes; copies 0x004AA840 gone; 0x008AB980 gone; 0x004AB170 gone |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL | 0x00DE3F90: function 1261 v 1263 bytes; copies 0x008AAE20 gone |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE | 0x00DEBEF0: function 1455 v 1471 bytes; copies 0x004AB130 gone<br>0x00E0C4C0: function 1188 v 1197 bytes; copies 0x004AB130 gone<br>0x00F09CD0: function 1926 v 1942 bytes; copies 0x004AB130 gone<br>0x00F0EF60: function 1816 v 1823 bytes; copies 0x004AB130 gone |
| FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 | 0x00B21A50: copies 0x00464ACE 216 bytes |
| FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE | 0x00AEA6F0: SRC_FAIL; copies 0x00AE9D50 gone; 0x00AE9860 gone; 0x00AE98A0 gone; 0x00AE94A0 gone; 0x00405C10 gone; 0x00AEA440 gone |
| FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30 | 0x00F0EF60: function 1795 v 1823 bytes |
| FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS | 0x00BBC130: nothing measurable in the object |
| FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | 0x00B21A50: copies 0x00464ACE 180 bytes |
| FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE | 0x00CB66E0: function 175 v 193 bytes |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | 0x00F28BD0 0x00F34FB0 0x00F357B0: function 286 v 340 bytes |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | 0x00F28BD0: function 286 v 340 bytes; copies 0x00F26F00 written<br>0x00F34FB0: function 286 v 340 bytes; copies 0x00F25B00 written<br>0x00F357B0: function 286 v 340 bytes; copies 0x00F26DB0 written |
| FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE | 0x00AFE980: copies 0x00AFE7C0 318 bytes; 0x00AFE530 gone<br>0x00F3FB60: copies 0x00F3F960 318 bytes; 0x00F3B8F0 gone |
| FABLE_RETAIL_STLP_FILL_NOINLINE | 0x00AFE980: copies 0x00AFE7C0 309 bytes; 0x00AFE660 gone<br>0x00F3FB60: copies 0x00F3F960 309 bytes; 0x00F3B850 gone |
| FABLE_RETAIL_STLP_INTROSORT_LOOP | 0x00CB66E0: SRC_FAIL; copies 0x00429950 gone; 0x0042A990 gone |
| FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY | 0x00D347B0: copies 0x0042AAB3 43 bytes |
| FABLE_RETAIL_STLP_MAP | 0x00B93F40 0x00B94060: function 289 v 285 bytes; copies 0x00405C10 gone; 0x0041C820 gone; 0x00B97B60 gone; 0x00B95570 gone; 0x00B960C0 gone; 0x004294E2 gone; 0x00B96D70 gone; 0x00B97370 gone<br>0x00B942A0: function 341 v 321 bytes; copies 0x00405C10 gone; 0x0041C820 gone; 0x00B97B60 gone; 0x00B95570 gone; 0x00B960C0 gone; 0x004294E2 gone; 0x00B96D70 gone; 0x00B97370 gone<br>0x00B943F0: function 338 v 330 bytes; copies 0x00405C10 gone; 0x0041C820 gone; 0x00B97B60 gone; 0x00B95570 gone; 0x00B960C0 gone; 0x004294E2 gone; 0x00B96D70 gone; 0x00B97370 gone |
| FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x00405C10 gone; 0x00B96D70 gone |
| FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED | 0x00F28BD0: function 308 v 340 bytes; copies 0x00F28BA0 gone; 0x00F26F70 gone; 0x00405C10 gone; 0x0042D9A0 gone; 0x00F26F40 gone; 0x0044F620 gone<br>0x00F34FB0: function 308 v 340 bytes; copies 0x00F34F80 gone; 0x00F25B70 gone; 0x00405C10 gone; 0x00F25B40 gone; 0x0042D9A0 gone; 0x0044F620 gone<br>0x00F357B0: function 308 v 340 bytes; copies 0x00F35780 gone; 0x00F26E20 gone; 0x00405C10 gone; 0x0042D9A0 gone; 0x00F26DF0 gone; 0x0044F620 gone |
| FABLE_RETAIL_STLP_PASS22_FLARE_ABI | 0x00B8F950: copies 0x00B8F840 258 bytes; 0x00B8F470 gone; 0x00B8EDE0 gone; 0x00B8EE20 gone |
| FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD | 0x00AFE980: copies 0x00AFE7C0 316 bytes; 0x00AFE530 gone<br>0x00F3FB60: copies 0x00F3F960 316 bytes; 0x00F3B8F0 gone |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | 0x00B2F240 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 0x00B975E0 0x00B985D0 0x00BD8DC0: copies 0x004294E2 64 bytes |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | 0x00B2F240 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 0x00B975E0 0x00B985D0 0x00BD8DC0: copies 0x004292C0 54 bytes |
| FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 | 0x00F09CD0: function 1702 v 1942 bytes; copies 0x004AA840 gone; 0x004AB170 gone<br>0x00F0EF60: function 1672 v 1823 bytes; copies 0x004AA840 gone; 0x004AB170 gone |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | 0x00D347B0: copies 0x008ADF10 134 bytes |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x00405C10 gone; 0x00B95570 gone; 0x00B960C0 gone; 0x004294E2 gone; 0x00B96D70 gone; 0x00B97370 gone |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | 0x00AF5090: copies 0x00AF72D0 74 bytes |
| FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY | 0x00F28BD0: copies 0x00F26FB0 118 bytes; 0x00F28E00 written; 0x00F27020 written<br>0x00F34FB0: copies 0x00F25BB0 127 bytes; 0x00F351E0 written; 0x00F25C20 written<br>0x00F357B0: copies 0x00F26E60 127 bytes; 0x00F359E0 written; 0x00F26EC0 written |
| FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE | 0x00F09CD0: function 1132 v 1942 bytes |
| FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE | 0x00F33D90: copies 0x00F33E50 77 bytes |
| FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27 | 0x00B21A50: SRC_FAIL; copies 0x0040E1E0 gone; 0x00411010 gone; 0x004014A0 gone; 0x00403A10 gone; 0x00404310 gone; 0x00403A00 gone; 0x004AEF50 gone; 0x0045BCE4 gone; 0x004649A3 gone; 0x00464ACE gone; 0x005156D0 gone; 0x0046496F gone; 0x00464931 gone<br>0x00F3A890: SRC_FAIL; copies 0x004502EB gone; 0x00450C72 gone; 0x0045151C gone; 0x0045019A gone; 0x004038C0 gone; 0x00401400 gone; 0x00F3A270 gone; 0x00F3A5D0 gone; 0x00F3A710 gone; 0x0046496F gone; 0x00464931 gone |
| FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS | 0x00B21A50 0x00F3A890: copies 0x0046496F 58 bytes; 0x00464931 87 bytes |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x00AEA6F0: copies 0x00AEA440 250 bytes; 0x00AE9860 gone<br>0x00AF6920: function 99 v 94 bytes<br>0x00AFE980: copies 0x00AFE7C0 312 bytes; 0x00AFE6F0 213 bytes; 0x00AFE5C0 gone<br>0x00CDBDC0: function 239 v 229 bytes; copies 0x00CD4E60 gone<br>0x00F3FB60: copies 0x00F3F960 312 bytes; 0x00F3F890 213 bytes; 0x00F3B760 gone |
| FABLE_STLP_OUTOFLINE_UNINIT_FILL_N | 0x00AEA6F0: copies 0x00AEA440 243 bytes; 0x00AE98A0 gone<br>0x00AF6980: function 81 v 75 bytes; copies 0x00AF6B90 gone<br>0x00AFE980: copies 0x00AFE7C0 309 bytes; 0x00AFE6F0 206 bytes; 0x00AFE4B0 gone<br>0x00CDBDC0: function 232 v 229 bytes; copies 0x00CD4EA0 gone<br>0x00F3FB60: copies 0x00F3F960 309 bytes; 0x00F3F890 206 bytes; 0x00F3B7D0 gone |

## Shared headers

| header | lines | switch | rows that set it |
|---|---|---|---|
| engine/CComponentInstance.h | +5 | FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR_DECL | 0x00AF6550 |
| engine/CEngineInternalPrimitiveBase.h | +16 | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_RENDERLIST; the old _CLEARPRIMITIVELIST works with _CLASS too | 0x00B943F0; 0x00B93660 |
| engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h | +4 | FABLE_RETAIL_SPRITETRAILGROUP_RENDER_SINGLE_DECL | 0x00BBC130 |
| engine/CEngineScene.h | +14 -3 | FABLE_RETAIL_CENGINESCENE_RENDERSTATS | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSceneGridCell.h | +4 | FABLE_RETAIL_CENGINESCENEGRIDCELL_PARENT_CTOR | 0x00B935C0 |
| engine/CEngineSceneMap.h | +27 -1 | FABLE_RETAIL_CENGINESCENEMAP_SCENE_RENDER | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSceneRenderStats.h | +8 -1 | FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSubPrimitive2DSprite.h | +3 -1 | FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS | 0x00BACE50 0x00BBC130 |
| engine/CEngineSubPrimitiveSpriteTrail.h | +4 | FABLE_RETAIL_CENGINESUBPRIMITIVESPRITETRAIL_CTOR_DECL (hides a declaration) | none |
| engine/CEngineTreeFiler.h | +5 | FABLE_RETAIL_CENGINETREEFILER_FINDID_DECL (hides a declaration) | none |
| engine/CGPUScratchBufferTextureManager.h | +25 | FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_PAGES | 0x00F36F40 0x00F37520 0x00F386D0 |
| engine/CPersistContext.h | +40 | FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_LONG_SIZE | 0x00F2D6E0 |
| engine/CQ_GuildTrainingWoodsDepartureScript.h | +19 | FABLE_RETAIL_CQ_GUILDTRAININGWOODSDEPARTURESCRIPT_SCORPIONHOME | 0x00D643A0 |
| engine/CQ_GuildTrainingWoodsMeleeScript.h | +22 -1 | FABLE_RETAIL_CQ_GUILDTRAININGWOODSMELEESCRIPT_SCORPIONHOME | 0x00D67270 |
| stlport/fable_containers.h | +10 | FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED; FABLE_RETAIL_STLP_LIST_FILL_INSERT | 0x00F28BD0 0x00F34FB0 0x00F357B0; 0x00BBDAD0 |

## Local classes that stay although a shared header has the name

The tries are C's; not repeated.

| row | class | why |
|---|---|---|
| 0x00CAF230 | CBaseList | the shared header's CGenericList and this file's are the same template: C2953; the whole DirectShow base group would have to move at once |
| 0x00D2ED20 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D2ED20 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D2ED20 | EHeroAbility | engine/EHeroAbility.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D321C0 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D39330 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4A270 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4A270 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4A270 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4A270 | EHeroAbility | engine/EHeroAbility.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4C720 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4C720 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4C720 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4EFE0 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4EFE0 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4EFE0 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D4EFE0 | EHeroAbility | engine/EHeroAbility.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00D51520 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00DE6730 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E0A820 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E137B0 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E6BC50 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E6BC50 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E78100 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E87030 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E87030 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E87030 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E87030 | EHeroAbility | engine/EHeroAbility.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E87030 | CIsVariableFalse | engine/CIsVariableFalse.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00E8A2B0 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00ED5F50 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x00ED5F50 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies (tried); a changed source text would ask for a test of the whole cutscene function, so HEAD's text stays until that test is written (adopted text: var/enum) |
| 0x0121F86F | CAIStateGroup_MinionFindPersonalSpace | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionGuardReactToPlayerWithWeapon | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_MinionGuardReactToBodyFoundMessage | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_BanditSitRoundCampfire | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionFaceHero | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_MinionPutOutFires | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_MinionReactToCorpse | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionSitAtWork | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionSitAtHome | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionSitAtSchool | the shared header does not compile in this file: C2118 |
| 0x0121F86F | CAIStateGroup_MinionMotherProtectFamily | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_ChickenPanic | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_BirdStartled | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_NonVillageGuardPatrol | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_VillageTaskSecuritySweep | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_TellStory | the shared header does not compile in this file: C2118 |
| 0x0121F86F | CAIStateGroup_WorkInWarehouse | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_SitForMeal | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_StayNearFoodHall | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionHawkingFromStall | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_GameMaster | the shared header does not compile in this file: C2118 |
| 0x0121F86F | CAIStateGroup_NymphAttack | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_JackOfBladesStage3 | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_VersusRockTroll | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_CreatureSeekEnemyUnderground | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionBehaviourSad | the shared header does not compile in this file: C2146 C2433 C2501 |
| 0x0121F86F | CAIStateGroup_MinionBehaviourPodiumEmoteNeutral | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_ScreamerPursueTarget | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_OpenAndCloseShop | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_ShopkeeperWatchPlayer | the shared header does not compile in this file: C2118 |
| 0x0121F86F | CAIStateGroup_MinionGuardFollowPlayer | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x00CAF230 | CCmdQueue | the shared header brings its own _GUID and IDispatch models: C2011, C2061; the whole DirectShow base group would have to move at once |

## Landing

- Queue subject: `land: particles, engine scene, sound and cutscene rows use the shared classes and the shared STLport text`
- Body: `131 rows take their classes, vectors, lists and trees from the shared headers instead of private copies, and seven addresses get their proven or agreed name. 15 shared headers gain text behind switches that are off by default. No function of a row changes a byte. 28 rows keep a model test (open work).`
- CATALOG_EDITS.tsv holds three new CompilerFlags cells; the landing writes them.
