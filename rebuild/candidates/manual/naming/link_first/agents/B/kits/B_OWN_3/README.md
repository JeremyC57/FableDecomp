# B_OWN_3: fourteen functions that stood on another function's name take their own, with four rows beside them

Account B link-first kit (B7), from sheets OWNNAMES_PLAIN, GUILDSEAL_QUEUE, FILTER_SHOTFIRED and VORBIS_PACKCOMMENT. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5023888ada. Gated at 5023888ada.

**Problem.** Each row defines or calls a function under a name that belongs to another address or to none, so a link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006404B0, 0x006405B0 | `AddLearnedExpression`, `list<CUnprovenElement>::remove` | `CEngineManager::RemoveEngine(CIEngine&)`, `list<CIEngine*>::remove` | Ego_r.pdb and FableWin.pdb; the list instance FableWin.pdb |
| 0x006A81F0 | `CThingFilter_NoiseCameFromThing::operator()(CThing*)` | `operator()(const CThing&)` | Ego_r.pdb and FableWin.pdb |
| 0x00809210 | the same name as 0x006A81F0 | `CThingFilter_ShotFiredByThing::operator()`, in an unnamed namespace | Ego_r.pdb and FableWin.pdb; it tests TCI_SHOT_DEFINITION |
| 0x004853BD, 0x00485125 | `CTavernTableDef::operator=` twice | copy and converting constructor of `pair<const CWideString, bool>` | callers; the second in FableWin.pdb |
| 0x00471C9A, 0x00471C79 | `CNearestBuildingWithProperty`, `Alloc` | copy constructor of COpinionTransientOffset, `_M_create_node` of its list | Ego_r.pdb and FableWin.pdb; STLport 4.6 |
| 0x0041C150, 0x0041C700 | `CGraphicFrame::UnInitialise` (which is 0x00A00B90) twice | `~CGraphicFrame`, `CGraphicFrame::ReleaseData` | FableWin.pdb; which is which rests on the order alone |
| 0x005813A0, 0x00581266, 0x005810DA | `GetLookDirection`, `_Umove`, `__copy` over const | `std::copy`, `__copy_aux`, `__copy` of CHeroMarriageInfo into a list | the call chain from 0x0057E2F1; STLport 4.6 |
| 0x00656D0B | `CGameEvent::AddUBYTE` | `deque<pair<CCharString, long> >` constructor | FableWin.pdb; called by 0x00651904 |

Callers respelt: 0x00651904, 0x00C8EA70. The caller 0x00744FB0 keeps its spelling; it held and called its own, different copy of 0x006A81F0 (129 bytes, retail 79). The copy is gone, the call goes to 0x006A81F0. 0x006A81F0 uses the class of the same header, not a local one.
0x0041C150 and 0x0041C700 have equal bodies and nothing calls them, so only the order of the two names in FableWin.pdb decides which is which. Both are thin rows (Option S) of 0x0041B550 `CSprite::SetGraphicIndex`, which stands beside them and emits both members. 48 landed objects emit the destructor, 43 of them with retail's 94 bytes; 21 emit ReleaseData, all with retail's bytes.
0x00471C9A is a thin row of 0x00471C79 (Option S): that file constructs the list node with the shared header's inline copy constructor and emits it.
0x00C8EA70 `vorbis_commentheader_out` calls the static `_vorbis_pack_comment` 0x00C8E790 of the same file, info.c. Another object cannot bind a static, so it becomes a thin row of 0x00C8E790, whose text now holds the real caller.

**Flag.** 0x00C8EA70 gets `/GS` in the catalog, as 0x00C8E790 has it: one file, info.c, and libvorbis-1.0.1 has /GS in vendor_libs.tsv.

**Headers.** All add-only, off by default, no layout change:
- engine/CEngineManager.h `..._REMOVEENGINE`, engine/CThingNoiseFilters.h `FABLE_RETAIL_CTHINGFILTER_NOISECAMEFROMTHING_DECL`: declarations.
Asserts below an insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).
New local class: CThingFilter_ShotFiredByThing in 0x00809210, file-local in both PDBs; the text of its landed caller 0x0080A550.

**Copies.** `logs/ALLCOPIES.txt`. Lines "selection 1 2 DIFF" are copies of strong homes with the same bytes. These copies differ from the retail body of their home (one.py's NEQ lines of every kit row); all are pick-any, and all but the first two are as at HEAD:
- 0x00744FB0, called by its own code: `CThingFilter_NoiseCanBeHeardFromPosition::operator()` (238 bytes, home 0x006A8240). Not called: `CTCPerceiveThing::IsAwareOfThing` (27 bytes, home 0x00643B3B).
- New: 0x0041C150 and 0x0041C700, not called: `~CCountedPointer<CGraphicDataBank>` (53 bytes, home 0x004194B5), the copy of 0x0041B550 at HEAD (PK_DEBT.tsv).
- 0x00651904, not called: `~vector<CEnginePrimitiveHandle>` (30 bytes, home 0x00440C40).

`DIFFCOPY_OK.txt` lists seven copies in landed objects outside the kit that differ from the homes 0x0041C150 and 0x00471C79; none is referred to.

Step 6b compares 72 landed copies outside the kit: 65 are IDENTICAL to their homes; 7 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Home changes, strong -> pick-any (rule 3).** Six template instances and three inline members. Homes: 0x0041C150, 0x0041C700, 0x00471C79, 0x00471C9A, 0x00485125, 0x004853BD, 0x00581266, 0x005813A0, 0x00656D0B (9).

**Names.** DESCRIPTIVE.tsv: 0x0041C150 and 0x0041C700 (unit order), 0x00471C79, 0x004853BD, 0x005813A0, 0x00581266, 0x005810DA (one source: the callers and STLport's text). One PDB: 0x00485125, 0x006405B0, 0x00656D0B. 0x004853BD goes from split_fixable to split_unknown and not further: its caller 0x00485A46 (not in the kit) still binds it by a private name (`CRetailList_node0x18::value_type`). HEAD's name for it was another class's assignment.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left out.** 0x008E60D0 and its caller 0x008E57D0: on the shared rough-area template one stack load stands two instructions later than in retail. The rows of these sheets that account A holds. Sheet REPEATEDMESH (0x00B31FE0, 0x00B32F70, 0x00B991D0, 0x00B9AB30, 0x00BF9BC0, 0x00BF9CC0, 0x00BFABA0): with the shared handle class 0x00B9AB30 gains copies of three names whose homes are strong (0x0041BE50, 0x005BB9E4, 0x0041C4A0); it goes into a kit of its own.

**EXPECTED_MOVES (14).**
- agree_pdb to agree_descriptive: 0x0041C150, 0x0041C700.
- split_fixable to agree_pdb: 0x00471C9A, 0x006A81F0, 0x00809210.
- split_fixable to agree_std: 0x00485125.
- split_fixable to split_unknown: 0x004853BD.
- split_unknown to agree_descriptive: 0x005810DA, 0x00581266, 0x005813A0.
- split_unknown to agree_pdb: 0x006405B0, 0x00656D0B.
- split_unknown to agree_std: 0x00655C55.
- split_unknown to agree_unverified: 0x00C8E790.

**Tests.** 0x006404B0: drives RemoveEngine on the shared class and also checks that the object is unchanged. The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_OWN_3, RemoveEngine, the marriage list copy and other functions take their own names, 18 rows
- Body: 18 rows, two add-only header opt-ins, /GS for one libvorbis row.
