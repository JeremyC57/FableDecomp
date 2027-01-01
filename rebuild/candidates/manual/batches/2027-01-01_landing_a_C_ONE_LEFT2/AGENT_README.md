# C_ONE_LEFT2: the theme channels no longer share memory, and 10 addresses get their one name

Second part of the leftovers after C_ONE_12. 43 rows, all proven by the builder (43): 36 with new text, 3 where only the test changes (0x004B1590 0x004B4AA0 0x006D50C0), and 4 whose text stays but whose object changes, because they include a file of the kit (0x006B5B80 0x006B6590 0x0092ACE0 0x0059B79A). Every own function keeps its bytes and its call targets. No new row, no asm, no volatile, no new compiler flag, no selection change of a home that an ordinary function needs, two forced inlines less, and one new device: a speed region with the bodies of Compare and operator== in the text of 0x00475026 and 0x0047550F (section Inline controls). Three shared headers get one switch each, off by default.

**On top: a real fault that this kit cures, and what needs reading**

- **0x006B6B30 `vector<CIDrawEnvironmentParams::CThemeChannel>::_M_fill_insert` did something else than Fable.exe in two helpers that it uses.** Its copies of `std::fill` and `std::__copy_backward` copied the 496 bytes of a channel word by word. A channel holds six CArrays, so two channels then owned the same memory. Fable.exe calls `CThemeChannel::operator=` 0x006B6180 in both.

| Helper | Home | At HEAD in this object | Now |
|---|---|---|---|
| `std::fill` | 0x006B6560, 40 bytes, calls 0x006B6180 | 42 bytes, word copy | 40 bytes, equal to the home |
| `std::__copy_backward` | 0x006B6250, 88 bytes, calls 0x006B6180 | 88 bytes, word copy | 88 bytes, equal to the home |

  - The row is written on std::vector of stlport/fable_containers.h and on engine/CIDrawEnvironment.h now; it had local classes. 0x006B5B80 and 0x006B6590 are thin rows over it, as before. All six functions of the object that Fable.exe has (0x006B6B30 0x006B5B80 0x006B6590 0x006B6560 0x006B6250 0x006B6500) are equal, with all call targets.
  - The new test fills every size, place, number and room and checks that each channel has arrays of its own. HEAD's text of the row fails it (logs/WRONG_VARIANTS.txt, first line of 006b6b30).
  - 0x006B6560 itself and the name of 0x006B6180 follow: its element was a local `CThemeChannel`, now `CIDrawEnvironmentParams::CThemeChannel`. Its comment said 37 bytes; the function has 40.
- **The used copy of `~pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>` had another form than Fable.exe in 18 rows.** 78 bytes with the inner destructor written out; Fable.exe has 19 bytes at 0x00CD27B4 and calls 0x007E74D0. Both listings are below. "The same operations" was read from them, not run. As far as read (the full object set of 4390cc42b0, and the coordinator's compile of 30 more rows at HEAD) no other landed row has it in use, and 0x00CD27B4 and 0x00CD2C1E can carry the compiler's names.
  - Rows: 0x00D11930 0x00D2D930 0x00D4DEA0 0x00D52E90 0x00D58490 0x00D5AE70 0x00D5E0C0 0x00D6D670 0x00D77690 0x00D8ABF0 0x00D8BCD0 0x00D92940 0x00D93C30 0x00D95910 0x00DB97A0 0x00DBB310 0x00DDF090 0x00E25F70
  - Cure: two switches that stlport/fable_map.h had already: `_TREE_MERASE_DECL_ONLY` (`_M_erase` 0x00CD344A) in all of them and `_MAP_INDEX_DECL_ONLY` (`operator[]` 0x00CD3D2E) in those that had it not. With them go these used copies: 125 bytes of `_M_erase` in the 18 rows and in 0x00CE7670 (home 123) and the used 257-byte copies of `operator[]` (home 118) in 0x00D2D930 0x00D52E90 0x00D6D670 0x00E25F70. In 0x00CE7670 the 78-byte copy was not in use, but its used copy of the map destructor had 179 bytes with the same text in place (home 0x00CDBFB0: 66); that destructor and the tree's are declared only there as well (`_MAP_DTOR_DECL_ONLY`, `_TREE_DTOR_DECL_ONLY`, both in the header already), so no copy of them or of `clear` is left.
  - **Three more rows, 0x00D29880 0x00DC1770 0x00E27E90, held the right ~pair but a 40-byte copy of its deleting destructor** (home 0x00CD2C1E: 28 bytes, calls ~pair; the copy has the two inner destructors in place). Nothing refers to it. At HEAD 0x00CD2C1E had another name, so nothing compared them. 0x00DC1770 and 0x00E27E90 also used a 70-byte copy of `_M_erase` (home 0x00CD344A: 123); in 0x00D29880 only two unused copies referred to it, `clear` and the tree's destructor. The same switch takes all of them away; 0x00D29880, whose map destructor was declared only already, gets `_TREE_DTOR_DECL_ONLY` too.
  - The 70 bytes of `_M_erase` do the same as the 123 of Fable.exe: per node the right subtree first, then the thing and the string of the node, then free, then the left child. Fable.exe has one level of the recursion in place and calls ~pair; the copy calls itself and has ~pair in place. Read from both listings (logs/eraselist.txt and 0x00CD344A in Fable.exe), not run.
  - 0x00CD27B4 and 0x00CD2C1E are thin rows over 0x00CD344A, whose object writes both functions. They had stand-ins (`@FableDestVal_00cd27b4@4`).
- **0x004498C0 `CPlayerManager::GetPlayer` and 0x0044A070 `DestroyPlayers` are one unit now** (player_manager.cpp 40-51 and 202-216 in Ego_r.pdb's line records). DestroyPlayers has GetPlayer in place in Fable.exe; the compiler does that by itself when both stand in one file, so HEAD's forced inline goes. GetPlayer stays a strong function. Both are written on engine/CPlayerManager.h and engine/CPlayer.h.
- **0x0092AE70 `LookAtLeaderBoard` and 0x0092AFE0 `LookAtMap` join the unit of 0x0092A8A0,** as the third and fourth function that read the file's static `LookFov`; the second name of 0x0138CBA8 goes. Fable.exe has that address in these four functions only. HEAD forced `CIntelligentPointer<const CThing>`'s constructor inline in this unit. With the functions in one file the compiler has it in place in PracticeSkills and in LookAtMap and calls 0x0056C860 in LookAtLeaderBoard by itself, as Fable.exe does, so the switch goes too.
- **0x007A3BC0 `CHitParameters::CHitParameters` is written on engine/CHitParameters.h with its real members.** The local `CDamageMap`, second name of 0x00453554, goes. The object gains two unused copies in another form than their homes, booked as PK_DEBT (EXTRA_RULES 2026-12-18; no section but the copy's own .debug$F refers to it, and the builder's `--pk-debt` itself compared each with the emitter at this head and found it IDENTICAL):

| Copy in 0x007A3BC0 | Size | Home | Home size | Emitter at HEAD |
|---|---|---|---|---|
| `_Rb_tree_base<pair<const EDamageAttribute, float>, ..>` constructor | 27 | 0x004512B6 | 22 | 0x006DBFE0 |
| `_Rb_tree<EDamageAttribute, ..>` constructor | 56 | 0x00451A9C | 42 | 0x006DBFE0 |

  0x006DC350 and 0x006DCFA0 hold the same two forms. Tried cures: `optimize("s")` at the end of the file makes both equal, but turns the deleting destructor of CIntelligentPointer<CThing>, which the class table uses, from 30 bytes (home 0x004A9710) to 28; the same pragma round the include or round an explicit instantiation changes nothing.
  Three more copies were going to be booked and have no line now. `clear` in 0x00CE7670 is gone through two switches that fable_map.h had. For operator==(const char*) in 0x00475026 and 0x0047550F the shared header was not enough: its switch for this, `_TEXT_EQ_OWNER_BODY`, forbids the expansion that Fable.exe has in both functions (measured: 814 bytes instead of 838, 826 instead of 850). So the two bodies stand in the text of the rows (next point).
- **`CBasicString<char>::operator==(const char*)` 0x004115A0:** the used copies of 19 bytes in 0x005A04F7 and 0x0059B79A and of 22 bytes in 0x0065A075 called Compare; they have the 88 bytes of the home now, written as in the landed 0x005A4CDD (an inline specialisation in the speed region that stood there for Compare). 0x00475026 and 0x0047550F take CCharString from fable_string.h. Their unused copy of 52 bytes, which read the text through one more pointer, was called by nothing; it has the 88 bytes of the home now and the copy of Compare that comes with it the 40 bytes of 0x00411570, through the same specialisations. Here the function expands operator== three times and calls Compare, as in Fable.exe, so operator== keeps the FABLE_FORCEINLINE that the row's local class had.

## The two forms of ~pair

HEAD, 78 bytes (the same bytes and targets in all the rows):

```
0000  push esi  
0001  push edi  
0002  mov edi, ecx  
0004  mov eax, dword [edi + 0x10]  
0007  test eax, eax  
0009  lea esi, [edi + 4]  
000c  je 0x2a  
000e  dec dword [eax]  
0010  mov eax, dword [esi + 0xc]  
0013  cmp dword [eax], 0  
0016  jne 0x2a  
0018  mov ecx, dword [eax + 8]  
001b  call dword [eax + 4]  
001e  mov eax, dword [esi + 0xc]  
0021  push eax  
0022  call 0x27  ??3@YAXPAX@Z
0027  add esp, 4  
002a  mov dword [esi + 8], 0  
0031  mov dword [esi + 0xc], 0  
0038  mov ecx, esi  
003a  mov dword [esi], 0  ??_7CScriptGameResourceObjectBase@@6B@
0040  call 0x45  ??1CBaseObject@@MAE@XZ
0045  mov ecx, edi  
0047  pop edi  
0048  pop esi  
0049  jmp 0x4e  ??1CCharString@@QAE@XZ
```

Fable.exe, 0x00CD27B4 (19 bytes) and the destructor that it calls, 0x007E74D0:

```
0x00cd27b4 push esi 
0x00cd27b5 mov esi, ecx 
0x00cd27b7 lea ecx, [esi + 4] 
0x00cd27ba call 0x7e74d0 
0x00cd27bf mov ecx, esi 
0x00cd27c1 pop esi 
0x00cd27c2 jmp 0x99eae0  ??1CCharString@@QAE@XZ
== 0x007e74d0 
0x007e74d0 push esi 
0x007e74d1 mov esi, ecx 
0x007e74d3 mov eax, dword [esi + 0xc] 
0x007e74d6 test eax, eax 
0x007e74d8 je 0x7e74f6 
0x007e74da dec dword [eax] 
0x007e74dc mov eax, dword [esi + 0xc] 
0x007e74df cmp dword [eax], 0 
0x007e74e2 jne 0x7e74f6 
0x007e74e4 mov ecx, dword [eax + 8] 
0x007e74e7 call dword [eax + 4] 
0x007e74ea mov eax, dword [esi + 0xc] 
0x007e74ed push eax 
0x007e74ee call 0xbfe9bc 
0x007e74f3 add esp, 4 
0x007e74f6 mov dword [esi + 8], 0 
0x007e74fd mov dword [esi + 0xc], 0 
0x007e7504 mov dword [esi], 0x126008c 
0x007e750a mov ecx, esi 
0x007e750c pop esi 
0x007e750d jmp 0x99a430  ??1CBaseObject@@MAE@XZ
```

`??3@YAXPAX@Z` is 0x00BFE9BC, `??_7CScriptGameResourceObjectBase@@6B@` is 0x0126008C, `??1CBaseObject@@MAE@XZ` is 0x0099A430, `??1CCharString@@QAE@XZ` is 0x0099EAE0.

## Inline controls

| Row | Control now | At HEAD | With it / without it |
|---|---|---|---|
| 0x00475026 | FABLE_FORCEINLINE on `operator==(const char*)` 0x004115A0; Compare 0x00411570 and operator== specialised under `optimize("ty", on)`, size mode again behind them | the same forced inline in a local class, no region | 838 bytes as Fable.exe / 814 |
| 0x0047550F | the same | the same | 850 bytes as Fable.exe / 826 |
| 0x005A04F7 (and 0x0059B79A), 0x0065A075 | `__declspec(noinline)` on operator== only, now as an inline specialisation in the speed region that stood there | noinline on Compare and on operator== | operator== copy 88 bytes as 0x004115A0 |
| 0x006B6B30, 0x006B6560 | the noinline switches of fable_containers.h for fill, __copy_backward, uninitialized_fill_n | noinline on local copies of the same templates, `auto_inline(off)` round them | not measured without |
| 0x0044A070 | none | FABLE_FORCEINLINE on a local GetPlayer | 202 bytes as Fable.exe, GetPlayer in place |
| 0x0092A8A0 0x0092ACE0 0x0092AE70 0x0092AFE0 | none | `_CINTELLIGENTPOINTER_FORCEINLINE_CTOR` in 0x0092A8A0 and 0x0092AFE0 | 1082, 389, 354, 304 bytes as Fable.exe |

## Names

| Address | Name that stays | Basis |
|---|---|---|
| 0x006B6180 | `CIDrawEnvironmentParams::CThemeChannel::operator=` | Ego_r.pdb and FableWin.pdb |
| 0x006B6560 | `std::fill<CIDrawEnvironmentParams::CThemeChannel*, ..>` | STLport's template over the nested class; 0x006B6B30 binds it already |
| 0x0138CBA8 | `LookFov` | static float in all three PDBs |
| 0x004498C0 | `CPlayer& CPlayerManager::GetPlayer(long)` | Ego_r.pdb and FableWin.pdb |
| 0x00CD27B4, 0x00CD2C1E | `~pair<..>` and its deleting destructor | written by the compiler from the map's `_M_erase` 0x00CD344A |
| 0x00453554 | `map<EDamageAttribute, float>` constructor | the name that 0x00458573 binds already |
| 0x00440C40, 0x004507A1, 0x0049C770 | as the landed rows have them | only old table lines went: no landed object holds the other spelling |

**Table lines written by script (logs/tab.py):** 6 delete lines: `??0CDamageMap@@QAE@XZ` 0x00453554, `?GetPlayer@CPlayerManager@@QAEPAVCPlayer@@J@Z` 0x004498C0, `?PeekAllThings@CThingSearchTools@@QBEPAUCThingList@@XZ` 0x0049C770, `??1CPrimitiveHandleVector@@QAE@XZ` 0x00440C40, `?_M_erase@CGroupToIndexMap@@QAEXPAUCRbNode@@@Z` 0x004507A1, `?_M_erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$less@K@2@@st...` 0x004507A1. For the lines of kit rows the only holder was HEAD's object of the row (logs/stalebind.txt).

**Lines of RESIDUAL_OK.tsv that are mine, not the builder's (logs/resid.py):** 2 lines. Each says what the text search hit and what was read.

**Shared headers, additions only, all off by default:** the builder read 1603 includers; the text after preprocessing differs in 6 rows, all of them in the kit. No row reaches one of the three over more than the three include levels that the builder follows (logs/HEADERS_DEEP.txt: headers 36 -> 36 levels 4 rows within 3 levels 1598 any depth 1598 missed 0).

- engine/CIDrawEnvironment.h `FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN_DECL_ONLY`
- engine/CPlayerManager.h `FABLE_RETAIL_CPLAYERMANAGER_DESTROYPLAYERS`
- engine/CPlayer.h `FABLE_RETAIL_CPLAYER_UNINITIALISE` (`?Uninitialise@CPlayer@@QAEXXZ` 0x00487AF0, in all three PDBs)

## Tests

43 rows pass (logs/kit_tests.log). 17 run on their own object: 14 new tests, HEAD's tests of 0x0092A8A0 and 0x0092ACE0 with the names more that the object refers to, and HEAD's test of 0x00E25F70, whose map gets an operator[] and an _M_erase, because both are calls now.

- 0x004B1590, 0x004B4AA0 and 0x006D50C0 had tests with a copy of the function and a class `CThingPointerList` of their own for 0x004BA4E0. They call the row's object now, where push_back is STLport's list. Their rows are not changed.
- **Wrong variants: 47 variants over 17 rows, each compiles, runs and fails** (logs/WRONG_VARIANTS.txt).
- For the tests of 0x0070C0D0 and 0x00F25CA0 of C_ONE_LEFT1: two variants each, all four fail (logs/WRONG_VARIANTS_LEFT1.txt). Nothing in the kit changes for them.
- **OPEN WORK: 26 rows are in MODEL_TESTS.tsv.** Their own function is as at HEAD; their tests hold a copy of the function of their own and are not evidence for the row.

## Hand-written text that no script or header gives

- The bodies of `CBasicString<char>::Compare` and `operator==(const char*)` in 0x00475026 and 0x0047550F, and of `operator==(const char*)` in 0x005A04F7 and 0x0065A075, each as an explicit inline specialisation. Compare's text is the one that 0x005A04F7 had.
- The unit files of 0x004498C0 (with DestroyPlayers) and 0x0092A8A0 (with LookAtLeaderBoard and LookAtMap): the bodies moved from the rows' own files.

## Copies

- No copy of a new object differs in a new way from its home, except the two unused ones of 0x007A3BC0 (above). logs/differing_copies.txt lists every copy that differs from a home the tables name, with the state at HEAD.
- **Used copies in another form at HEAD that this kit cures:**

| Copy | Rows | At HEAD | Home | Does the same as the home? |
|---|---|---|---|---|
| `std::fill` and `std::__copy_backward` over the theme channels | 0x006B6B30 | 42 and 88 bytes | 0x006B6560, 0x006B6250 | **no**: word copy, two channels share their arrays |
| `~pair<const CCharString, ..ScriptedThingBase>` | the 18 rows | 78 bytes | 0x00CD27B4, 19 | yes, read |
| `_M_erase` of that map | the 18 rows and 0x00CE7670 | 125 bytes | 0x00CD344A, 123 | not read line by line |
| `_M_erase` of that map | 0x00DC1770 0x00E27E90 | 70 bytes | 0x00CD344A, 123 | yes, read (above) |
| `operator[]` of that map | 0x00D2D930 0x00D52E90 0x00D6D670 0x00E25F70 | 257 bytes | 0x00CD3D2E, 118 | not read line by line |
| `~map` | 0x00CE7670 | 179 bytes | 0x00CDBFB0, 66 | not read line by line |
| `operator==(const char*)` | 0x005A04F7 0x0059B79A, 0x0065A075 | 19, 22 bytes | 0x004115A0, 88 | not read line by line |

- **Used copies in another form that were there at HEAD and stay:** `~CScriptGameResourceObjectMovieBase`, 25 bytes, in 0x00D4DEA0 0x00D58490 0x00D5AE70 0x00D5E0C0 0x00D6D670 0x00D77690 0x00D8ABF0 0x00D8BCD0 0x00D92940 0x00DDF090 (home 0x006E7B80 has ~CCountedPointer in place, the copy calls 0x006E7AB0; in the older full set 156 objects hold that form); `map<NUISystem::CComponent*, long>::operator[]`, 78 bytes (home 0x0042D1B7), and `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound`, 61 bytes (home 0x004365B0), in 0x005A04F7 and 0x0059B79A. Open work, not touched.
- 109 unused copies in 12 rows have no landed home (logs/COPY_NOHOME.tsv); in the full object set of 4390cc42b0 64 equal every other copy, 32 equal a landed form while others differ, 13 have no other copy, 0 differ from every other copy.

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py). 10 lines: 6 to agree_pdb, 2 to agree_descriptive, 1 to agree_std, 1 to agree_unverified. The pre-check measures exactly these 10. Six of the lines are mine, written from what the pre-check measured: 0x00440C40 0x004498C0 0x004507A1 0x00453554 0x0049C770 0x0138CBA8. 0x0138CBA8 goes from two names to one, and to agree_unverified: the object names a file static only `_LookFov`.

## Checks

All holders of the three new names were searched in the full object set of 4390cc42b0 too, not only in 6b's list (logs/defsearch.txt). 23 rows outside the kit held the 78-byte form there; compiled from this head none of them defines ~pair, its deleting destructor or `_M_erase` any more.

The pk step is the editor's rehearsal of gate step 5. It did not compile the emitters of PK_DEBT.tsv (step 0d of the gate) and stopped for that reason alone at first; it does now, and compares with the gate's own comdat_cmp.py.

`order_link.py --thin` with the texts of the kit in the tree: 0 pairs in the wrong order. The lines of the five new thin rows are still to be taken out of link_order.txt after the landing (`--thin --write`).

Three numbers below need a word. `1 names without home or binding` is the class table `??_7?$CSpawnedFunc1@..CQ_HobbeCaveScript..` (0x012D613C) in 0x00D95910, whose function is as at HEAD.  `orphans: 1` is a stale entry of the reader's cache (0x007B80B0 and `??1CPrimitiveHandleVector`): the object of 0x007B80B0 compiled from this head does not hold the name, and the gate's own step 3d gives rc 0 (logs/orphan_check.txt). `16 bad` class tables were not good at HEAD either (the next line, vthead, compares them: each is as at HEAD or better, 0 refused).

Head `afc0ed113f` (FullDecomp). Stage hash (sha1 over path and sha1 of FILES.tsv): `ae199c9e3fd5bdd4eccc2d1f59b81fdfd459226d`, 56 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
KIT_TESTS C_ONE_LEFT2 43 rows, 0 not PASS
OWNLINK C_ONE_LEFT2: 43 owner objects: new rc=145 LNK2005/LNK1169 lines=17; HEAD rc=145 LNK2005/LNK1169 lines=5; gained 4
strong-definition pre-check: 43 row objects, 651 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_LEFT2: 9184 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 1 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 28 objects, 16 bad
PKGATE C_ONE_LEFT2 PASS
vthead C_ONE_LEFT2: 28 objects, 0 refused
56778 rows read; orphans: 1
KIT_C_ONE_LEFT2_PRECHECK_PASS
```

Strict step (logs/strict_leaf.log, 45 rows with the rows that include them): `strict leaf + headers: 45 / 45 MATCH or RELOCATION_MATCH with PASS`. 10 rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.

The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_LEFT2: 43 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=5; gained 0`. The 7b line of finish.log links one object per row.

6b, read with the texts of this kit in the tree (logs/newself_scan.log):

```
strong-definition pre-check: 43 row objects, 651 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
selection-change check (tools02g): 0 symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves
new-self check (S2_CST-2): 3 new selves (0 homes define no copy, 0 anonymous-namespace), 129 candidate objects read (5 landed compiled, 0 not compilable), 5 define the self: 5 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
```

## Open

- Five landed tests outside the kit hold a copy of their row's function and declare `CPlayerManager::GetPlayer` with `CPlayer*` in it (0x0066FC90 0x00449D90 0x00449F90 0x0083C800 0x0083CA90). They are as at HEAD.

- FINDINGS.tsv keeps the builder's line "worse: agree -> open" for 0x00CD2C1E. The builder does not read the kit's new catalog name; the pre-check does and measures agree_pdb.
- T3_ADD.tsv has the two lines that the builder writes for 0x007A3BC0's copies.

## Not checked

- The full gate was not run.
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the rows in MODEL_TESTS.tsv. The game was not run.
- The full object set is from 4390cc42b0, older than this head.

## Landing

- Queue subject: `land: theme channels no longer share memory in _M_fill_insert, and 10 addresses get their one name`
- Body: `The fill and the copy helper of the environment's theme channels call the class's assignment, as Fable.exe does; before, two channels could own the same arrays. Twenty-one cutscene scripts and the game flow script use the one map helper that Fable.exe has. The player manager, the leaderboard scene and the hit parameters are written on the shared classes. No own function changes a byte.`
