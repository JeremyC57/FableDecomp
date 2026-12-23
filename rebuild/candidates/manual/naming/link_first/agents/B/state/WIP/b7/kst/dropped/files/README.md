# B_STLHOMES_1: ten STLport members, ~pair, ~CHitLocation with its deleting destructor and one DeleteData take their real names

Account B link-first kit (B7), from sheets STLHOMES_1, LIPSYNC_DELETEDATA, PAIR_CCHARSTRING_DTOR, DESTROY_PAIR_1 and one row of CALL_TARGETS_1. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STLHOMES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** These rows had stand-in names (`?OnKill@T@@QAEXXZ`, `?clear@CRetailList_CountedPointer@@QAEXXZ`, `?Clear@List@@QAEXXZ`), some of them shared by several rows. Their callers bind the real names, so a link does not find these functions.

**Rows (15 renamed, 4 that emitted differing copies).**

| Row | Name now |
|---|---|
| 0x0043027A | `_Rb_tree<CCharString, pair<const CCharString, long> >::clear` |
| 0x005356A0, 0x007A3910, 0x00593764 | `_List_base<T>::clear` of CCountedPointer<NUISystem::CAction>, CCountedPointer<CTCWillLightning::CLightningBeam>, pair<CCharString, CCharString> |
| 0x00655A2E | `list<long>::pop_front` |
| 0x0076D7B0 | `list<CIntelligentPointer<const CThing> >::remove` |
| 0x004DBE8E, 0x004E1C5C | `__destroy_aux` over pair<CCharString, CTCBase::CRegisteredTCInfo>, pair<NHitLocations::CHitLocation, long> |
| 0x00787120 | `_Destroy` over CTCSkeletalMorph::CSkeletalMorph |
| 0x00591F62 | `~pair<CCharString, CCharString>` |
| 0x004DA6C8 | `NHitLocations::CHitLocation::~CHitLocation` |
| 0x004DD7EA | deleting destructor of `NHitLocations::CHitLocation` (was the propagated label `CLandscapeBackgroundPatch::VectorDeletingDtor`) |
| 0x00991E10 | `CCountedPointer<CLipSyncDataBank>::DeleteData` |
| 0x005359A0 | deleting destructor of `list<CCountedPointer<NUISystem::CAction> >`. HEAD names its callee `CActionList::clear`, which is 0x00719280; retail calls 0x005356A0 at 0x005359A3 |
| 0x0053848F, 0x005384DD, 0x007A0D90 | names stay. `clear` is declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE): retail calls 0x005356A0 / 0x007A3910 |
| 0x00818CA0 | name stays. Its local `__destroy_aux` is declared only: retail calls 0x004E1C5C |

The last four rows match as before. At HEAD each emits a pick-any copy that differs from the home and that code in its object calls.

**Names.**
- 0x005359A0, 0x0076D7B0, 0x00591F62, 0x004DA6C8: Ego_r.pdb and FableWin.pdb. 0x00991E10: FableWin.pdb (one PDB), and the landed 0x00992220 stores its address under this name.
- 0x0076D7B0 had the name of 0x0065DE8A, the list of CIntelligentPointer<CThing>. Its callers are members of CTCEnemy, whose lists hold CIntelligentPointer<const CThing>.
- 0x004DA6C8 is in the kit because 0x004E1C5C calls it for each element.
- 0x004DD7EA: the class is proven by its callee; the compiler-generated function itself is in no PDB (`DESCRIPTIVE.tsv`, basis generated:link-only). Nothing in the exe calls it or stores its address.
- The other nine have one source, the callers (`DESCRIPTIVE.tsv`, basis one-source:caller-binding). No PDB name set lists these STLport instances.

**Form.** Explicit instantiations of the shared headers, or an emission harness that calls the implicit destructor. 0x0076D7B0 keeps its row-local STLport text and changes only the element type: the shared template would add an unused speed copy of `erase`, and its home 0x006550E2 is size code.

**Compiler-generated destructors.** The owner's four conditions (EXTRA_RULES, 2026-12-19) for 0x00591F62 and 0x004DA6C8 (0x004DD7EA is a thin deleting destructor and has no written form at HEAD other than the hand-made body it loses):
1. PDB flag: `tpi_flags.py` prints `~pair<CCharString,CCharString> void () [COMPGEN]` and `~CHitLocation void () [COMPGEN]` (class NHitLocations::CHitLocation) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes, read in the exe: 0x00591F62 (19 bytes) destroys `second` and jumps to ~CCharString 0x0099EAE0 for `first`; 0x004DA6C8 (47 bytes) releases the two counted pointers. Neither class has a vftable.
3. Match: both rows grade MATCH or RELOCATION_MATCH in the implicit form.
4. Name: the PDB spelling, which the callers bind already.

**Header.** engine/CTCSkeletalMorph.h: add-only opt-in `FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT`, off by default: the nested element class with its three Ego_r.pdb members. Only 0x00787120 defines it.

**Home changes, strong -> pick-any.** The instantiations and the two destructors. Homes: 0x0043027A, 0x004DA6C8, 0x004DBE8E, 0x004E1C5C, 0x005356A0, 0x00591F62, 0x00593764, 0x00655A2E, 0x00787120, 0x007A3910, 0x00991E10, 0x004DD7EA (12). __OUTSIDE__

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 8 copies of landed homes, 7 of them IDENTICAL. The eighth is in `PK_DEBT.tsv`: `~CCountedPointer<NUISystem::CAction>` in 0x005356A0, unreferenced (retail expands it in this function), identical to the copy of the landed 0x00532D90.
Copies in kit rows that differ from retail's home (one.py's NEQ lines of every row), all pick-any and of the same size as at HEAD unless noted:
- 0x0053848F and 0x005384DD, called by their own code: `_List_base<CCountedPointer<CAction> >`'s constructor (27 bytes, home 0x00535140) and `list<...>::push_back` (26, home 0x00535710). Not called: `~_List_base` (23, home 0x005357E0), placement new (8, home 0x00405C10), the `_List_iterator_base` constructor (14, home 0x0041C780).
- 0x007A0D90, called: `~CLightningBeam` (79, home 0x007A0770) and `GetAllThingsInRoughArea<CThingCreatureBase, ...>` (793, home 0x007A3CA0). Not called: `C2DBoxI(const C2DCoordI&, long)` (45, home 0x00434740).
- 0x005356A0, not called, new: `~CCountedPointer<NUISystem::CAction>` (53, home 0x00429B72), the line above.

**Left out.** The `__destroy_aux` homes 0x005B26E9, 0x0053CC6A and 0x00440BD0: landed callers emit a copy that differs from the home and is called from code, and no spelling makes it equal so far (0x007676A0, 0x00768210; 0x0053CD69; 0x00656837).

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_STLHOMES_1, ten STLport members, three destructors and one DeleteData take their real names, 18 rows
- Body: 18 rows, one add-only opt-in in engine/CTCSkeletalMorph.h, no order with other kits.
