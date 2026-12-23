# B_OWN_3_2: ten functions that stood on another function's name take their own, with four rows beside them

Account B link-first kit (B7), from sheets OWNNAMES_PLAIN, GUILDSEAL_QUEUE, FILTER_SHOTFIRED and VORBIS_PACKCOMMENT. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_3_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 493492ba23. Gated at 037d36bd34.

This kit replaces B_OWN_3: the same rows without 0x0041C150, 0x0041C700, 0x00471C79 and 0x00471C9A. Landed objects hold differing copies of two of those homes, so they go into B_OWN_4 together with the rows of these copies.

**Problem.** Each row defines or calls a function under a name that belongs to another address or to none, so a link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006404B0, 0x006405B0 | `AddLearnedExpression`, `list<CUnprovenElement>::remove` | `CEngineManager::RemoveEngine(CIEngine&)`, `list<CIEngine*>::remove` | Ego_r.pdb and FableWin.pdb; the list instance FableWin.pdb |
| 0x006A81F0 | `CThingFilter_NoiseCameFromThing::operator()(CThing*)` | `operator()(const CThing&)` | Ego_r.pdb and FableWin.pdb |
| 0x00809210 | the same name as 0x006A81F0 | `CThingFilter_ShotFiredByThing::operator()`, in an unnamed namespace | Ego_r.pdb and FableWin.pdb; it tests TCI_SHOT_DEFINITION |
| 0x004853BD, 0x00485125 | `CTavernTableDef::operator=` twice | copy and converting constructor of `pair<const CWideString, bool>` | callers; the second in FableWin.pdb |
| 0x005813A0, 0x00581266, 0x005810DA | `GetLookDirection`, `_Umove`, `__copy` over const | `std::copy`, `__copy_aux`, `__copy` of CHeroMarriageInfo into a list | the call chain from 0x0057E2F1; STLport 4.6 |
| 0x00656D0B | `CGameEvent::AddUBYTE` | `deque<pair<CCharString, long> >` constructor | FableWin.pdb; called by 0x00651904 |

Callers respelt: 0x00651904, 0x00C8EA70. The caller 0x00744FB0 keeps its spelling; it held and called its own, different copy of 0x006A81F0 (129 bytes, retail 79). The copy is gone, the call goes to 0x006A81F0. 0x006A81F0 uses the class of the same header, not a local one.
0x00C8EA70 `vorbis_commentheader_out` calls the static `_vorbis_pack_comment` 0x00C8E790 of the same file, info.c. Another object cannot bind a static, so it becomes a thin row of 0x00C8E790, whose text now holds the real caller.

**Flag.** 0x00C8EA70 gets `/GS` in the catalog, as 0x00C8E790 has it: one file, info.c, and libvorbis-1.0.1 has /GS in vendor_libs.tsv.

**Headers.** All add-only, off by default, no layout change:
- engine/CEngineManager.h `..._REMOVEENGINE`, engine/CThingNoiseFilters.h `FABLE_RETAIL_CTHINGFILTER_NOISECAMEFROMTHING_DECL`: declarations.
Asserts below an insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).
New local class: CThingFilter_ShotFiredByThing in 0x00809210, file-local in both PDBs; the text of its landed caller 0x0080A550.

**Copies.** `logs/ALLCOPIES.txt`. Lines "selection 1 2 DIFF" are copies of strong homes with the same bytes. These copies differ from the retail body of their home (one.py's NEQ lines of every kit row); all are pick-any and as at HEAD:
- 0x00744FB0, called by its own code: `CThingFilter_NoiseCanBeHeardFromPosition::operator()` (238 bytes, home 0x006A8240). Not called: `CTCPerceiveThing::IsAwareOfThing` (27 bytes, home 0x00643B3B).
- 0x00651904, not called: `~vector<CEnginePrimitiveHandle>` (30 bytes, home 0x00440C40).

Step 6b compares 1 landed copies outside the kit: 1 are IDENTICAL to their homes.

**Home changes, strong -> pick-any (rule 3).** Five template instances. Homes: 0x00485125, 0x004853BD, 0x00581266, 0x005813A0, 0x00656D0B (5). Every landed copy of these names outside the kit is identical to its home.

**Names.** DESCRIPTIVE.tsv: 0x004853BD, 0x005813A0, 0x00581266, 0x005810DA (one source: the callers and STLport's text). One PDB: 0x00485125, 0x006405B0, 0x00656D0B. 0x004853BD goes from split_fixable to split_unknown and not further: its caller 0x00485A46 (not in the kit) still binds it by a private name (`CRetailList_node0x18::value_type`). HEAD's name for it was another class's assignment.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left out.** 0x0041C150, 0x0041C700, 0x00471C79, 0x00471C9A (B_OWN_4). 0x008E60D0 and its caller 0x008E57D0: on the shared rough-area template one stack load stands two instructions later than in retail. The rows of these sheets that account A holds. Sheet REPEATEDMESH (0x00B31FE0, 0x00B32F70, 0x00B991D0, 0x00B9AB30, 0x00BF9BC0, 0x00BF9CC0, 0x00BFABA0): with the shared handle class 0x00B9AB30 gains copies of three names whose homes are strong (0x0041BE50, 0x005BB9E4, 0x0041C4A0); it goes into a kit of its own.

**EXPECTED_MOVES (11).**
- split_fixable to agree_std: 0x00485125.
- split_fixable to split_unknown: 0x004853BD.
- split_unknown to agree_descriptive: 0x005810DA, 0x00581266, 0x005813A0.
- split_unknown to agree_pdb: 0x006405B0, 0x00656D0B.
- split_unknown to agree_std: 0x00655C55.
- split_fixable to agree_pdb: 0x006A81F0, 0x00809210.
- split_unknown to agree_unverified: 0x00C8E790.

**Tests.** 0x006404B0: drives RemoveEngine on the shared class and also checks that the object is unchanged. The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_OWN_3_2, RemoveEngine, the marriage list copy and other functions take their own names, 14 rows
- Body: 14 rows (B_OWN_3 without the four that go into B_OWN_4), two add-only header opt-ins, /GS for one libvorbis row.
