# B_SH_LISTCLEAR_1: five list clears, a sort chain and three atexit thunks get their real names

Account B link-first kit (B4, strong-copy rows; sheets LISTCLEAR_1, SORT_HELPERPOINT and ATEXIT_1). Built with `respell_batch.py prep / build` (hand row edits;
`logs/B_SH_LISTCLEAR_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 90f6d1f654. Gated at 2288561a16.

**Problem.** Five list clears share two made-up names (`CRetailList_CountedPointer::clear`, `List::Clear`), four sort helpers of one chain have three element models, and three atexit thunks are all called
`ClearCachedDefs`. A link therefore finds one name at several addresses, and the callers, which use the real names already, find nothing.

**Fix.** The STLport rows are explicit instantiations of the shared stlport/fable_containers.h templates on the real element type. The three thunks are thin rows of the initializer that makes VC7.1 emit them.
Opt-ins that already exist; no header edit.

**Rows (20).**

| Group | Type and its evidence | Rows |
|---|---|---|
| clear, quest info | `list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> >`: landed ~CDrawQuestInfo 0x00443D70 binds this clear on its member list | 0x00441140 and its two destructors 0x00442330 0x00443290 |
| clear, mode manager | `list<CCountedPointer<CTCCreatureModeManager::CModeBase> >`: landed 0x0073AE70, 0x0073AEA0 and 0x0073B0D0 bind it on PModes | 0x0073E6A0 and its two destructors 0x00742260 0x00743220 |
| clear, edit boxes | `list<NUISystem::CEditBox*>` (CTCInventory::EditBoxes): landed 0x005931F5, 0x00587847 and 0x00587A41 | 0x00592BA7 |
| clear, wide strings | `list<CWideString>`: landed ~_List_base 0x005F900A | 0x005F8B7D |
| clear, walls | `list<CWall>`: landed CSBCCorridor::Process 0x00A880C0 | 0x00A20E10 |
| list constructor | 0x005953E2 calls the base constructor `_List_base(const allocator&)` 0x0042AB01, which has the right name at HEAD; the row used the name of the list constructor. Only its local model changes | 0x005953E2 |
| sort chain | `std::pair<unsigned long, C3DHelperPoint>` (20 bytes) with CKeyPairCompareLess: landed 0x00A34720 and 0x00A32340 of the same chain | 0x00A31280 0x00A31480 0x00A33780 0x00A340F0 |
| atexit thunks | `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__...'` in Ego_r.pdb and FableWin.pdb: LightElementLink, ManagerLocalLight, ManagerShadowedSpotLight | 0x0122AD00 0x0122AD20 0x0122AD40, with their initializers 0x012246E0 0x01224730 0x01224780 |

**Self changes: 16 of 20 rows.** SELF_SYMBOLS.tsv has the list. The STLport internals are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared header emits, as in the rows
landed before.

**Descriptive names (4).** 0x00442330, 0x00443290, 0x00742260 and 0x00743220 have no caller in retail. Each pair is two byte-identical destructors over one clear: `~_List_base` is the lower one and `~list` the higher one, as in
the landed pair 0x00743250 / 0x00743B10.

**The atexit thunks (Option S, the form of 0x0122AC70).** The initializers had a row-local heap class whose destructor was only declared, so their thunk was 10 bytes. Retail's is 30: it expands the inline destructor
of engine/CDynamicObjectHeap.h (vftable, Release, jump to ~CDynamicObjectHeapBase). With the shared class the initializer's object holds the right `_$E2`, and the thunk row has no code of its own.
The unit also emits the heap's `??_G` through vftable slot 0. NOHOME_BOOK.tsv books the two that were not booked, <12,16> at 0x00B496B0 and <56,16> at 0x00B49710; the one of <72,16> is booked already.
DATUM_WITNESSES.tsv names the heap each thunk binds, because the table line of that heap belongs to the initializer. Parents first: the initializers emit no strong copy of another landed row.

**One pick-any copy booked as debt (PK_DEBT.tsv).** With the base constructor in its model, 0x005953E2 emits a copy of `list(const allocator&)`, and nothing refers to it. The table binds that name to 0x0042AB01, although the
function there is the base constructor; 17 landed rows still define the name, so the line stays, with another witness. Landed 0x0041E3F6 emits the identical copy.

**Link order.** Eight rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: the four destructors call 0x00441140 or 0x0073E6A0 by an old name, the three initializers hold the code of the listed thunks, and
0x005953E2 is the only binder that names 0x0042AB01 wrongly. All other rows are listed.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits. One older copy differs and stays as at HEAD: 0x00443290's in landed 0x0064F659, unreferenced there (DIFFCOPY_OK.txt).

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_LISTCLEAR_1, five list clears, a sort chain and three atexit thunks under their real names
- Body: 20 rows. The STLport rows are instantiations of the shared templates on the real element types; the three thunks are thin rows of their initializers.
