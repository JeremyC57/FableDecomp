# C_HOMENAME_2: 15 more functions get their proven names, on 13 shared headers that declare what was missing

Account C kit, made on C's second machine. 23 rows, 23 new tests, 13 shared headers, each with switches that are off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at a0692e65fb, gated at 423e8944b8.

**On top: what needs reading**

- **Three rows change their selection, strong to pick-any** (MAY list of A; HOME_CHANGE.tsv): the operator= of 0x0045389E, 0x004E001A and 0x004E1367. The class records of both PDBs flag them as compiler-generated and no source line has them. The shared classes declare no operator=; the compiler writes it from their real members, and all three equal Fable.exe.
- **Three headers get a switch _NATURAL_PADDING**: it takes away the named padding members, which the compiler would copy. What Fable.exe's operator= copies behind the base class, and what it leaves out:

| Class | Copied | Left out |
|---|---|---|
| `CActionUseDef` 0x0045389E | 0x28 (4 bytes), 0x2C (1), 0x2D (1), 0x30 (4) | 0x25 to 0x27, 0x2E and 0x2F |
| `CCreatureNavigationDef` 0x004E001A | 0x28, 0x2C, 0x30 (4 each), 0x34 (1) | 0x25 to 0x27, 0x35 to 0x37 |
| `CHeroSpecialMovementDef` 0x004E1367 | 0x28, 0x2C, 0x30, 0x34 (4 each) | 0x25 to 0x27 |

- **0x007FC6F0 and 0x007FC710 are two functions of the same bytes; their order tells them apart** (section 3). Both have a line in DESCRIPTIVE.tsv, basis best-evidence:address-order. So the tracker moves both from agree_unverified to agree_descriptive, not to agree_pdb (EXPECTED_MOVES.tsv).
- **`CTCKraken::SetPhase` takes `EKrakenBossPhase` and is private** (0x007FC820): Ego_r.pdb and FableWin.pdb agree on both. Ego_d.pdb has the function's name only.
- **CResource.h: `friend class CResourceList` is an inference.** `CResourceList::RemoveResource` calls `CResource::ListRemove`, which is private in the PDBs; no PDB records a friend. The comment in the header says so.
- **CResourceBank.h has three lines more than the header text C read:** its three static asserts are pinned to their old numbers (FABLE_STATIC_ASSERT_AT 42, 43, 44). The assert names carry the line number, the seven new lines stand before them, and without the pins 351 reading rows would have other text with the switch off.
- **Eight rows now see `CVectorMap::LowerBound`,** whose noinline body stands in engine/CVectorMap.h without a switch: 0x007FC6F0, 0x007FC710, 0x007FC730, 0x007FC7A0, 0x007FC7D0, 0x007FC820, 0x00AED050 and 0x00AF3EE0. No row gets a new noinline switch.
- **0x009FC410 gets quite another name:** `CResourceBank::ProcessLoadingQueue`, was `_Cons_val` of a pair, a made-up library function (section 3).
- **Never-called helpers, marked "Fidelity: scaffolding, not retail":** the three operator= rows assign one object to another in an unnamed namespace, so that the compiler writes its own operator=.
- **The catalog and the manifest follow:** seven rows of the catalog and five of the manifest get the class of the new name (CATALOG_EDITS.tsv, MANIFEST_RELABEL.tsv).
- **The kit corrects names, classes and tests; it cures no fault in behaviour.**

## 1. What changes, and why

Each row had classes of its own, made for the one function; now it stands on the shared headers. In the last column: how many of the function's callers in Fable.exe call it under this name in FableWin.exe too (the others have no namesake there; none contradicts), how many neighbours in Fable.exe belong to the same object of FableWin.pdb, and how many callees are the same.

| Row | Name at HEAD | Name now | Callers, neighbours, callees |
|---|---|---|---|
| 0x0045389E | `??4CBase_00431f10_Derived_0045389e@@QAEAAU0@ABU0@@Z` | `??4CActionUseDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 6 of 6, 0 of 0 |
| 0x004E001A | `??4CBase_00431f10_Derived_004e001a@@QAEAAU0@ABU0@@Z` | `??4CCreatureNavigationDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 3 of 3, 0 of 0 |
| 0x004E1367 | `??4CBase_00431f10_Derived_004e1367@@QAEAAU0@ABU0@@Z` | `??4CHeroSpecialMovementDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x00643F79 | `?Hook@T@@QAEXHH@Z` | `?UpdateTimer@CDrawQuestInfo@NPlayerGui@@QAEXJM@Z` | 1 of 1, 4 of 4, 0 of 0 |
| 0x007FC6F0 | `?InitTentaclesAndHead@@YIXPAVCTCKraken@@@Z` | `?InitTentaclesOnly@CTCKraken@@AAEXXZ` | section 3 |
| 0x007FC710 | `?CTCKraken_InitTentaclesAndHead@@YIXPAVCTCKraken@@@Z` | `?InitTentaclesAndHead@CTCKraken@@AAEXXZ` | section 3 |
| 0x007FC730 | `(no change)` | `(no change)` | name was right |
| 0x007FC7A0 | `(no change)` | `(no change)` | name was right |
| 0x007FC7D0 | `(no change)` | `(no change)` | name was right |
| 0x007FC820 | `?SetPhase@CTCKraken@@QAEXJ@Z` | `?SetPhase@CTCKraken@@AAEXW4EKrakenBossPhase@1@@Z` | 1 of 2, 2 of 2, 1 of 2 |
| 0x007FC8E0 | `(no change)` | `(no change)` | name was right |
| 0x0081E810 | `?HeightAreaChanged@RetailMap@@QAEXPAVC2DBoxI@@@Z` | `?HeightAreaChanged@CMap@@QAEXPBVC2DBoxI@@@Z` | 1 of 2, 3 of 3, 0 of 1 |
| 0x008F5FA0 | `?AreaChanged@CHeightMap@@QAEXABVC2DBoxI@@@Z` | `?AreaChanged@CHeightMap@@AAEXABVC2DBoxI@@@Z` | only the access letter |
| 0x009BE2D0 | `?CalculateD3DPresentationInterval@CDisplayManager@@QAEKABUCPresentationIntervalDesc@@@Z` | `?CalculateD3DPresentationInterval@CDisplayManager@@AAEIABVCPresentationIntervalDesc@1@@Z` | 1 of 2, 1 of 3, 0 of 0 |
| 0x009BFB30 | `(no change)` | `(no change)` | name was right |
| 0x009FBFB0 | `(no change)` | `(no change)` | name was right |
| 0x009FC020 | `(no change)` | `(no change)` | name was right |
| 0x009FC250 | `?ProcessLoadingQueue@CResourceList_Queue@@QAEX_NN@Z` | `?ProcessLoadingQueue@CResourceList@@QAEX_NN@Z` | only the class |
| 0x009FC410 | `?Cons_val@OuterAlloc@@QAEXPAUAPair@@N@Z` | `?ProcessLoadingQueue@CResourceBank@@QAEX_NN@Z` | 2 of 5, 3 of 3, 0 of 1 |
| 0x00A23B00 | `(no change)` | `(no change)` | name was right |
| 0x00AED050 | `?CParticleEmitter_GetApproximateTotalSplineLength@@YIMPAUCParticleEmitter@@@Z` | `?GetApproximateTotalSplineLength@CParticleEmitter@NParticleEngine@@QAEMXZ` | 1 of 3, 2 of 2, 0 of 1 |
| 0x00AF3EE0 | `?GetApproximateTotalSplineLength@CParticleSystem@@QAEMXZ` | `?GetApproximateTotalSplineLength@CParticleSystem@NParticleEngine@@QAEMXZ` | only the namespace |
| 0x00B2AD90 | `?ProcessLoading@CEngineSurfaceCompositionManager_Retail@@QAEX_NN@Z` | `?ProcessLoading@CEngineSurfaceCompositionManager@@QAEX_NN@Z` | only the class |

- **Names inside the functions:** 0x009BFB30 names the table 0x0129BA40 `GD3DFormats`; 0x009FC250 names the flag 0x01396C5C `CResourceBank::ResourceAbortingEnabled`; 0x00A23B00 and 0x00B2AD90 call 0x009FC410 as `CResourceBank::ProcessLoadingQueue`; 0x0081E810 calls 0x008F5FA0 as the private member it is.
- **Two units (Option S).** The file of 0x007FC730 holds six functions of tc_kraken.cpp in the order of Fable.exe; 0x007FC6F0, 0x007FC710, 0x007FC7A0, 0x007FC7D0 and 0x007FC820 include it. The file of 0x009FC250 holds three functions of lib_resource_bank.cpp; 0x009FBFB0 and 0x009FC020 include it.
- **Why the four rows 0x007FC7A0, 0x007FC7D0, 0x009FBFB0 and 0x009FC020 are here:** the first two had their own strong copies of `InitTentaclesOnly`, `InitTentaclesAndHead` and `SetMode`, which now have homes under these names; FableWin.pdb has them in lines 537 to 540 and 544 to 547 of tc_kraken.cpp. The last two are expanded in 0x009FC250; as functions of the same file they leave no second definition.

## 2. Evidence

- **Before the build:** own functions equal in 23 of 23 rows. Strong-definition check 0 clashes; 0 new local class models.
- **localmodel.py** (types, std helpers and operators that a row writes itself although a shared header has them): 0 hits in 23 rows.
- **No row gets a new `__declspec(noinline)` switch.** Read in the preprocessed text of all 23 rows: eight now see `CVectorMap::LowerBound`, whose noinline body engine/CVectorMap.h has without any switch. 0x007FC8E0 keeps FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE from HEAD; it only leaves the body of `list::clear` out of sight.
- **With the new switches off, the 13 headers change no reader:** the preprocessed text of every row that reads one of them is the same as at HEAD (0 rows differ for each header; the largest is engine/CResource.h with 15,582 rows). For engine/CResourceBank.h this holds with the pinned asserts.
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new; the same on the built objects.
- **LEAFHOME_COPIES.tsv** (used copies of landed rows that differ from their homes, 659): none of the 23 rows stands there, as row or as home.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 23 of 23 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Each row has a new test that runs the row's own function from the row's object; none links without it. They check every call in its order, every byte that is written and every byte that must stay. 0x009FC250 is compared with a plain model of the queue for four resources in every combination; 0x009BFB30 fails at each of its seven steps in turn. No test asks anything of freed memory. No test outside the kit takes in one of its files (testinc.py: 0).
- **Control:** 158 errors, one at a time, in the 23 own functions: jumps turned round, members and numbers moved. The tests notice 157. The other one is in an instruction that fills space before a loop (0x00AF3EE0). 0x00643F79 only returns, so there is nothing to break in it.
- One callee in the test of 0x007FC8E0, `GetSubDef<CKrakenDef>`, is defined in C++, because /alternatename does not bind that name.

## 3. Names that need a word

- **0x007FC6F0 `InitTentaclesOnly` and 0x007FC710 `InitTentaclesAndHead`.** Fable.exe has two functions of the same 32 bytes in front of `SetMode` 0x007FC730, with the same calls, and nothing calls or jumps to either. In Ego_r.pdb the object tc_kraken.obj has `InitTentaclesOnly` (23, 0x007F7AC0), `InitTentaclesAndHead` (24, 0x007F7AE0) and `SetMode` (25) in this order, and FableWin.pdb puts the first two in lines 172 to 178 and 182 to 184 of tc_kraken.cpp.
- **Second leg:** in FableWin.exe `InitTentaclesAndHead` 0x02775DE0 (19 bytes) only calls `InitTentaclesOnly` 0x02775D90 (53 bytes). So the row's file has it. VC7.1 then writes the functions in the order `InitTentaclesOnly`, `InitTentaclesAndHead`, `SetMode`, `StartLowAttackBeam`, `StartHighAttackBeam`, `SetPhase`, the first two alike, and each equals the function at its place in Fable.exe.
- At HEAD both rows had a free function named `InitTentaclesAndHead`.
- **0x009FC410, `CResourceBank::ProcessLoadingQueue`:** it hands its flag and its time to the same function of the list at +0x40, `CResourceList::ProcessLoadingQueue` 0x009FC250. 0x00A23B00 calls it for its three banks, as in FableWin.exe.
- **0x00643F79, `CDrawQuestInfo::UpdateTimer`,** only returns; one caller, and it has the namesake. It was a made-up hook.

## 4. Counts by list entry

- **15 homes get their proven names.** 0x007FC730, 0x007FC7A0, 0x007FC7D0, 0x007FC8E0, 0x009BFB30, 0x009FC020 and 0x00A23B00 had the right name and classes of their own; 0x009FBFB0 had both right.

## 5. Open work, and not checked

- **0x009BFB30, `ResetDevice`, keeps the bodies of three functions written out:** `ReadDeviceRefreshRate` 0x009BE340, `CalcPresentationIntervalTime` 0x009BE380 and `IsAntiAliasingModeValid` 0x009BE3C0. FableWin.pdb has their lines in lib_display_manager.cpp (847 to 858, 862 to 865, 956 to 959), in order with the other functions, so they are not inline functions of a header. They belong in one file with `CreateDevice` 0x009BF7E0 and this row; that needs /EHsc for this row, which has no such flag.

- **0x00789AB0** (`bool` in the PDB): so compiled it has 12 bytes for 8. 0x0042E3CE and 0x00AECF90 return a full register where the PDB name says bool, and 0x004FA860 returns `this` where it says void: they need a trial first.
- **0x0040F390** keeps a made-up name.
- **0x007FC800, `CTCKraken::EndAttackBeam`,** writes `SetMode(3)` out by hand; it could join the file of 0x007FC730. It has no copies of the other functions.
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: none needed.
- Queue subject: `land: 15 functions get their proven names, on 13 shared headers (C_HOMENAME_2)`
- Body: `The names stand in the PDBs and are proven by callers, callees and neighbours; two by their order. Three of the functions are the operator= that the compiler writes. No own function changes a byte.`
