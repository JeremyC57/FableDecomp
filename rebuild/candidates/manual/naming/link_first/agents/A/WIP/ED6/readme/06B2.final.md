# C_ONE_06B: 73 addresses of the user profile, game start, display and player code keep one name each

Second part of C_ONE_06. 64 rows with a new text, and 0x005814C9 with a new test text; 104 rows proven by the builder with the owners it adds. 10 shared headers, every addition behind a switch that is off by default. No own function changes a byte or a call target. No new row, no new flag for the compiler. No asm, no volatile.

**On top: open work and what needs reading**

- **Debt at HEAD, not changed:** 0x00435530 and landed 0x00434C90 both define `CDisplayEngine::EndScreenFadeOut` strongly (59 bytes in 0x00435530, before and after). 6b counts it as HEAD debt.
- **0x005079C0 `CWorldMap::LoadGameState` and 0x004FDE80 are not in this part,** nor are the addresses 0x0040F8A0 and 0x0051D350, which only they bind under an old name, nor engine/CRegion.h. They need 0x00431020 as a pick-any home first; that is a later part.
- **0x00406880 `CUserProfileManager::GetDisplayModes` is not in this part.** It is an ordinary function of user_profile_manager.cpp, and landed 0x004093E0 0x00409B70 0x0040A7F0 0x0040C790 define it strongly as well. A proposal for these rows comes separately.
- **0x0043E1C0 has one name now, `ReleaseData`; the line `??1CCountedPointer<CQuestInfoElement>` at this address goes.** Fable.exe calls the address twice, at 0x0064A446 and 0x00655EFD, both times as `ReleaseData` from an expanded destructor.
  - Landed 0x00441140 (not in the kit) and the kit's 0x0064A3ED and 0x00655EEA hold an unused copy of the destructor. All three copies have the 53 bytes at 0x0043E1C0, because `ReleaseData` is expanded in them. NOHOME_BOOK.tsv books the name with `addr:0043e1c0`.
  - Nothing in these three objects refers to the copy (relocations of all their functions read).
  - The builder does not know the booking and writes `rewitness` for the line. TABLE_CHANGES.tsv has `delete` instead, changed by script (logs/tabledel.py), and EXPECTED_MOVES.tsv has the move. Proof: the gate's own orphan_check.py (step 3d), logs/orphan_check.txt: `orphan_check rc 0`, `booked addr:0043e1c0 EQ`.
- **Three homes go from strong to pick-any on the MAY list.** Another object has the same function as an inline copy, which would be two definitions in the link.
  - 0x0043F450, the copy constructor of `CEnginePrimitiveHandle`: compiler-generated (COMPGEN in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb). The hand-written constructor of HEAD goes; a small use in the row makes VC7.1 write it. 28 bytes. 0x005ED940 (in the kit) and 0x00B9C710 and 18 more landed objects have the same copy, all identical with it (logs/selcmp.txt).
  - 0x004364C0 `CDisplayEngine::GetScreenFadeOutAlpha`: inline in retail (display_engine.hpp line 119 in FableWin.pdb; expanded at 0x004393A0 to 0x004393B0). The row takes the body that engine/CDisplayEngine.h has already. 22 bytes; the copies in 0x00435530 and in landed 0x00439070 are identical.
  - 0x00493617, the copy constructor of `CSubtitleRenderer::CEmbeddedHighlight`: compiler-generated (COMPGEN in the type records of all three PDBs, no source line in FableWin.pdb). A small use in the row makes VC7.1 write it. 45 bytes; the copies in landed 0x00491AD2, 0x004941F2 and 0x004942C3 are identical and called there.
- **OPEN WORK, 46 rows are in MODEL_TESTS.tsv.**
  - 44 keep HEAD's test. They pass, but these tests hold their own copy of the function, so they are not evidence for the row.
  - The tests of 0x00413120 and 0x0057CDB5 include the row's source file. They are HEAD's tests with the new names in them.
  - In 33 of the 46 rows the object is HEAD's byte for byte apart from symbol names. In the others only helper copies come, go or change, and the own function is equal: 0x00407360 0x00407370 0x0042D45D 0x00456D43 0x00493C58 0x0049D9B0 0x004ED2F1 0x0057CDB5 0x005ED940 0x005F80A1 0x005F891F 0x00A86E20 0x00A86EA0.
- **18 tests run the row's own object.** 16 are new: 0x0043F450 0x004364C0 0x0045BCF2 0x0046AD59 0x0046AECC 0x0046C022 0x00472E83 0x00472EDA 0x00477169 0x00487CF0 0x00493617 0x00647357 0x00647403 0x0064A3ED 0x00655EEA 0x00ABCF10. In 0x004022B0 and 0x00435530 HEAD's own-object tests take the new names. The test of 0x005814C9 takes the new names too.
- **Wrong variants: 78, all 78 fail** (logs/WRONG_VARIANTS.txt). 76 were linked as objects to the test; the 2 of 0x0057CDB5 were compiled with it.
- **OPEN WORK, local models that HEAD's rows have already** and that this kit does not touch stay. The ship check's rule (`local_models.py`) finds no new local class in the kit.
- **Compiler-generated functions with a declaration in the kit:** the copy constructor 0x0047318D and the assignment 0x00473046 of `CEnvironmentThemeDef` are compiler-generated in Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Both homes are landed rows. The kit declares them behind a switch, so that the vector's members call them; no unit gets a second definition.
- **0x00472EDA is the vector's assignment** `std::vector<CEnvironmentThemeDef>::operator=` (all three PDBs). 0x00472E83, its caller, joined the part after the first list.
- **9 more homes go from strong to pick-any** because they are template instances or a deleting destructor now: 0x0040D870 0x00456D43 0x0045BCF2 0x00472EDA 0x00493C58 0x004ED2F1 0x005ED940 0x005F80A1 0x005F891F. None needs a MAY line. Entry alignment and section size are unchanged in all 64 rows (logs/align.py; 0x00B094B0 compared by hand).
- **Copies without a home: 151** (logs/COPY_NOHOME.tsv; my own helper functions are not counted). Same bytes found in Fable.exe: 54 (no proof of the name); not found: 41; too short to search: 56. The own function calls none of them.
  - **Compared with every landed object** (logs/COPY_FULL.tsv, logs/copyfull.py: 52,441 objects; rows changed since that set was built are read from today's head). 82 copies are equal in every landed object that has them. 44 have a form that is landed already, and other landed objects have another form. 25 stand in no other landed object. **No copy differs from every landed copy of its name.**
  - `std::allocator<long>::deallocate` in 0x00A86E20 is one of the second group: 18 bytes, as in landed 0x00440990.
  - 0x0046AECC, 0x00472EDA and 0x004ED2F1 had six copies in a new form. The place of their `#pragma optimize` lines cures that; see Controls.
- **Names:** 26 lines in DESCRIPTIVE.tsv, all new, all members or instances of the STLport templates, `CArray` or `boost::scoped_ptr`. No invented name. 0x004413C0 has its line at HEAD already. The other 46 addresses have their name in at least one PDB name set.
- **EXPECTED_MOVES.tsv is changed by script** (logs/expmoves.py, called with `0040d870:split_unknown 0046aecc:agree_std 005ed940:split_unknown 0043f400:standin:agree_unverified 0122aaf0:standin:agree_std`), as in C_ONE_06A: the builder's predictor does not read the descriptive names and writes agree_std where the tracker counts agree_descriptive. 75 moves: 46 to agree_pdb, 27 to agree_descriptive, 1 to agree_unverified, 1 to agree_std. The pre-check measures exactly these 75. Six moves are added, because the predictor does not make them:
  - 0x0040D870 and 0x005ED940 have one name now and a line in DESCRIPTIVE.tsv; 0x0046AECC was consistent at HEAD and gets such a line.
  - 0x0122AAF0, the static initializer of `LastSearchIndex`, counts as closed when its datum 0x013D2D48 has one name. 0x0043F400 counted as open for a short name shared by three addresses. The rows and names of these two do not change.
  - 0x0043E1C0 is described above.

## Data names

| address | name in the kit | names at HEAD that go |
|---|---|---|
| 0x013B7D60 | `GMaxTextureHeight` | g_FableDisplayHeight_013B7D60, g_MaxGraphicHeight, g_MaxTextureWidth |
| 0x013B7D64 | `GMaxTextureWidth` | g_FableDisplayWidth_013B7D64, g_MaxGraphicWidth, g_MaxTextureHeight |
| 0x013B7D68 | `GTextureBitDepth` | g_FableTextureBitDepth_013B7D68, g_TextureBitDepth, g_TextureColourDepth |
| 0x013B8384 | `GPRenderManager` | g_FableDisplayPrimitive_013B8384, g_RenderManagerCore_013b8384, g_pDisplayCaps |
| 0x013B860C | `GRenderOnlyWhenRecordingMovie` | g_RenderThrottleEnabled_013b860c, g_b13B860C |
| 0x013B8629 | `GRecordMovie` | g_RenderThrottlePaused_013b8629, g_b13B8629 |
| 0x013D2D44 | `CIPhysicsFacesSegmentBase::LastSearchIdentifier` | g_PhysicsFacesQueryStamp, g_collisionStamp_013d2d44 |
| 0x013D2D48 | `CIPhysicsFacesSegmentBase::LastSearchIndex` | g_PhysicsFacesTriangleStamps, g_mapStamps_013d2d48 |
| 0x0122F598 | the class table of `CEnginePrimitiveHandle` | C3DAnimationBlendState_vtable |

All are in the PDB name sets. At 0x013B7D60 and 0x013B7D64 one row of HEAD (0x004179EE) had width and height the other way round; GFInitialise 0x004022B0 fills the first from `D3DCAPS9.MaxTextureHeight` and the second from `MaxTextureWidth`. data_vas.tsv is written from the bindings at the landing and is not in the kit.

## Controls

- **A forced expansion, new in 0x0064A3ED and 0x00655EEA:** `template<> FABLE_FORCEINLINE` on `~CCountedPointer<CQuestInfoElement>`, beside `ReleaseData` in a speed region. With it both rows call `ReleaseData` 0x0043E1C0, as Fable.exe does. With plain `inline` they have the same sizes, 99 and 42 bytes, but call the destructor. HEAD has the same kind of control in 0x005079C0.

Each was taken out once and the row compiled again. Sizes are bytes with / without.

- **New in the shared header, off by default:** STLP_TRUE_UNINIT_COPY_FASTCALL_DECL (fable_containers.h), set by 0x0045BCF2: a declaration, so that `__uninitialized_copy` 0x0045BCC1 is called with its calling convention. 50 / 49.
- **Inline switches that the header already has:**
  - 0x0046AD59 `_M_fill_insert` 337: 304 without STLP_UNINIT_COPY_FORCEINLINE, 314 without STLP_COPY_BACKWARD_FORCEINLINE, 314 without STLP_FILL_FORCEINLINE.
  - 0x0046C022 `_M_fill_insert` 328: 287, 305 and 305 without the same three.
  - 0x0046AECC `_M_insert_overflow` 250: 217 without STLP_UNINIT_COPY_FORCEINLINE, 240 without STLP_UNINIT_FILL_N_FORCEINLINE.
  - 0x00477169 `_M_insert_overflow` 246: 210 and 242 without the same two.
  - 0x00472EDA `operator=` 329: 266 without STLP_COPY_SIZE_FORCEINLINE, 298 without STLP_UNINIT_COPY_FORCEINLINE, 327 without STLP_DESTROY_DISPATCH_FORCEINLINE, 332 without STLP_DESTROY_AUX_FASTCALL_DECL.
  - 0x004ED2F1 `__copy_backward_ptrs` 98: 55 without CSHOPITEMDEF_ASSIGN_FORCEINLINE, 26 without STLP_COPY_BACKWARD_FORCEINLINE.
  - 0x0042D45D CCHARSTRING_FORCEINLINE_LESS: own function 118 / 115, `less<CCharString>::operator()` 41 / 16.
  - 0x00493C58 STLP_COPY_PTRS_FALSE_NOINLINE: without it `__copy_ptrs` has another calling convention.
- **Declarations that keep a call a call:** STLP_DESTROY_AUX_FASTCALL_DECL in 0x00446BE0 (296 / 316). STLP_VECTOR_OVERFLOW_DECL_ONLY and STLP_UNINITIALIZED_FILL_N_DECL_ONLY in 0x0046AD59 (332 and 338 without) and 0x0046C022 (323 and 329 without).
- **Declaration-only switches, no function changes, fewer copies:** STLP_VECTOR_RESIZE_VALUE_DECL_ONLY in 0x00ABCF10; STLP_VECTOR_OVERFLOW_DECL_ONLY in 0x005ED940; STLP_VECTOR_ALLOCATE_COPY_DECL and STLP_VECTOR_CLEAR_DECL in 0x00472EDA; STLP_VECTOR_CLEAR_DECL in 0x00477169; STLP_LIST_ERASE_DECL in 0x00647357 0x00647403; CCOUNTEDPOINTER_RESET_DECL_ONLY in 0x00640050; CENVIRONMENTTHEMEDEF_COPY_DECL in 0x00472EDA 0x00477169; CVILLAGEPEOPLEDEF_ASSIGN_DECL in 0x0045473A. In 0x00472E83 CENVIRONMENTTHEMEDEF_COPY_DECL changes nothing in the object.
- **Declarations that the row needs to compile:** 0x00407370 0x005EC7C0.
- **`#pragma optimize("s", on)`,** bare as in HEAD's rows: 0x0042D45D 0x0045BCF2 0x00493617 0x00493C58 0x005F891F 0x0064A3ED (there with `optimize("", on)` in front). HEAD's stand-in classes had these functions without it; with the shared templates the own function needs it, except in 0x00493617 (same size, other bytes) and 0x0064A3ED (only the copies change). 0x0064A3ED and 0x00655EEA switch to speed and back, between `#ifdef _MSC_VER` lines, around `ReleaseData` and the destructor.
- **State at the end of the unit,** which VC7.1 uses for the template instances: `optimize("y", on)` in 0x0046AECC 0x00472EDA 0x00647357 0x00647403. Own functions equal with and without; the unused copies then have the form of the landed objects.
- **Place of `optimize("s", on)` in 0x004ED2F1:** above the headers. The unused copy of `CShopItemDef::operator=` then has the 40 bytes of the landed copies; below the headers it has 42. The other functions are equal.

## Shared headers

| header | addition, each behind its own switch |
|---|---|
| stlport/fable_containers.h | FABLE_RETAIL_STLP_TRUE_UNINIT_COPY_FASTCALL_DECL; one `#ifdef` becomes `#elif defined(...)` |
| engine/CEnvironmentThemeDef.h | FABLE_RETAIL_CENVIRONMENTTHEMEDEF_COPY_DECL |
| engine/CUserProfileManager.h | FABLE_RETAIL_CUSERPROFILEMANAGER_DIRECTORYNAME; FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES: members +0x08 to +0xC0 with the Ego_r.pdb names |
| engine/CPlayer.h | FABLE_RETAIL_CPLAYER_GETFREECAMERA, _SETCONTROLLEDCREATURE, _INITCHARACTERAS, _LOADPLAYERCHARACTERFROMGAMESTATE |
| engine/CWorld.h | FABLE_RETAIL_CWORLD_GETSAMPLEBANK, _DISPLAYCHANGES |
| engine/CDisplayEngine.h | FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES |
| engine/CGame.h, CGamePlayerInterface.h, CTCInGameMenu.h, CVillagePeopleDef.h | one declaration each: FABLE_RETAIL_CGAME_INITIALISE, _CGAMEPLAYERINTERFACE_REAPPLYCONTROLSCHEME_DECL, _CTCINGAMEMENU_GETFILENAMELIST_ONE, _CVILLAGEPEOPLEDEF_ASSIGN_DECL |

Header proof by the builder: 37,395 includers read (headers reached over up to three including headers); the text after preprocessing differs in 61, and all 61 are among the 104 proven rows. 39 of them are proven only because of that: 0x0044C72B 0x00450B1B 0x0045359E 0x00454DC5 0x00455C43 0x00455C60 0x00455C64 0x0045C0E1 0x00461AC8 0x00473023 0x0047318D 0x004732DA 0x00473496 0x004734B2 0x00476DC3 0x00476E3E 0x00476F4F 0x0047725F 0x0049F2D0 0x006B67A0 0x006B6F10 0x006B6FF0 0x008865C0 0x00888410 0x00888A60 0x00889950 0x00889CB0 0x00889F00 0x0088A070 0x0088A350 0x0088A410 0x0088A440 0x0088A490 0x0088A5B0 0x0088A5E0 0x0088A700 0x0088A860 0x0088A9C0 0x0088AA30.
**Deeper than the builder's three include levels:** 38,782 rows reach a changed header at any depth by my count, 37,242 within three levels (logs/hdrdeep.py). The builder's own equiv_check.py over the 1,540 others: 0 differ (logs/HDR_DEEP_ROWS.txt). Control: with a marker line in fable_containers.h the same run reports all 392 of them that open a changed header; the other 1,148 open none (logs/hdrreach.py).


## Checks

Head `b33d5e0760` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `0e371753281acb4c2848b57893804a3142884d75`, 95 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 105 / 105 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_06B 104 rows, 0 not PASS
OWNLINK C_ONE_06B: 104 owner objects: new rc=145 LNK2005/LNK1169 lines=4; HEAD rc=145 LNK2005/LNK1169 lines=4; gained 0
strong-definition pre-check: 104 row objects, 322 self hits compiled, 0 clashes, 1 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_06B: 1856 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 17 objects, 0 bad
PKGATE C_ONE_06B PASS
vthead C_ONE_06B: 17 objects, 0 refused
56778 rows read; orphans: 1
KIT_C_ONE_06B_PRECHECK_PASS
```

The 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `OWNLINK C_ONE_06B: 104 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=4; gained 0`.

6b's HEAD debt is `EndScreenFadeOut` (see the top). The orphan is the destructor of 0x0043E1C0, which step 3d proves.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was run on HEAD's texts of these rows, for the builder's preparation; not on the kit's texts.
- No test on the own object of the 44 rows above. The game was not run.

## Landing

- Queue subject: `land: user profile, game start, display and player functions keep one name each`
- Body: `Functions and globals that had several names, or a stand-in, take the name of the PDBs or of the template that they are, and every caller uses it. Rows take more of their classes from the shared headers. No own function changes a byte.`
