# B_VECCLEAR_1: nine vector<T>::_M_clear, three vector<T>::operator= and two list<T>::size get their STLport names

Account B link-first kit (B4; sheets VECCLEAR_1 and LISTSIZE_1). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_VECCLEAR_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 020ca53d023. Gated at 75199fa512.

**Problem.** Nine functions are landed as CActiveFile::OnReadFinished or under other stand-in names. Each is std::vector<T>::_M_clear, the protected STLport member that destroys the elements and frees the block. The rows that call them bind the vector's name, so a link leaves the calls open.

**_M_clear (9 homes).** Retail calls each body only from operator= and _M_insert_overflow of the vector of one T, and those callers are landed under their full names. ~vector has the same bytes, but only destructors call it.

| Home | Element T |
|---|---|
| 0x00460D67 | CAtmosBankEntry |
| 0x0046131B | CObjectFamilyEntry |
| 0x0046F68C | CLensFlareElementDef |
| 0x00478469 | CAppearanceModifierScalingDef |
| 0x004786AC | CAbilityTrackDef |
| 0x00478A02 | CAbilityTrackLevelDef |
| 0x004E1BFB | pair<CCharString, CTCBase::CRegisteredTCInfo> |
| 0x006568CF | pair<C3DVector, CCharString> |
| 0x007890C7 | pair<CIntelligentPointer<CThing>, long> |

Each is an explicit instantiation from stlport/fable_containers.h on the element's shared header.

**Callers of _M_clear (5 rows).** 0x00476CBB 0x0047A1E9 0x00478DD6 0x004E3526 0x00656D5E: the member's declaration moves from `public:` to `protected:` in the row's own vector (letter Q to I).

**operator= (3 rows, and one caller).** 0x0047832D, 0x0047857D and 0x004788CA were `Assign` of a made-up class Vector<T>. They are explicit instantiations of std::vector<T>::operator= for CAppearanceModifierScalingDef, CAbilityTrackDef and CAbilityTrackLevelDef; the made-up classes go.
0x0047889D binds 0x004788CA: its local struct CAbilityTrackLevelDefVector becomes std::vector<CAbilityTrackLevelDef>.

**One self line** (0x00478706, CAbilityTrackDef's deleting destructor). The row is landed and its object defines ??_GCAbilityTrackDef@@UAEPAXI@Z, but self_symbols.tsv has no line for it, so the equal copy in 0x0047857D had no home to be compared with. The row joins as an owner with that line; its source does not change.
That source models CAbilityTrackDef itself, as at HEAD (HDR_AS_HEAD.txt). With engine/CAbilityTrackDef.h the function is the same, but the copy of ~CAbilityTrackDef beside it gets 25 bytes instead of retail's 39.

**The copy constructor beside it** (0x004786CF, CAbilityTrackDef). With that home named, the copy of ??_GCAbilityTrackDef in this object is compared too, and it differed: the row had a local model of the class without a declared destructor and with one slot too many. It now uses engine/CAbilityTrackDef.h with two opt-ins the header already has; the copy is identical, and the call to 0x0047876B has that row's own name, std::vector<CAbilityTrackLevelDef>'s copy constructor.
0x0047A3EA, the default constructor, holds a third copy that stays as at HEAD: compiled for speed, retail's for size, reached only from the class table (DIFFCOPY_OK.txt).

**Shared headers** (three, one add-only opt-in each, off by default, no layout change). engine/CAbilityTrackDef.h, engine/CAbilityTrackLevelDef.h and engine/CAppearanceModifierScalingDef.h: FABLE_RETAIL_CABILITYTRACKDEF_COPY_CTOR_DECL, FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL and FABLE_RETAIL_CAPPEARANCEMODIFIERSCALINGDEF_COPY_CTOR_DECL declare the copy constructor. The three operator= rows set them, so that they call the landed strong copy constructors 0x004786CF, 0x004787F6 and 0x004784B3 and hold no pick-any copy of them.
In engine/CAbilityTrackDef.h the same opt-in also declares operator=, landed as a strong definition at 0x0047889D: without it the object of 0x0047857D held a compiler-generated pick-any copy, and step 7b of the gate stopped on it (LNK2005 with 0x0047889D). The other two classes need no such line; their operator= is compiler-generated in the landed rows 0x00478876 and 0x0047848C too.

**list size (2 rows).** 0x0042B636 and 0x0042B677 were `List::Count()` on a local model. They are std::list<NUISystem::CActionParam*>::size and std::list<long>::size (FableWin.pdb 0x01B11232 and 0x01B1156E). Their only retail caller, NUISystem::CManager::Action 0x0041E6D3, calls them on
CAction::UIActionParams (60 calls) and ThingActionParams (15 calls) and binds both names already. The text is the landed 0x0042B707 with the other element type.
Each of the two objects emits two unused list-iterator copies that differ from retail (0x0041C7A0, 0x0041C7C0), identical to those of the landed 0x0042B707; PK_DEBT.tsv.
The object of 0x0041E6D3 holds its own 46-byte copy of both, and its code calls them. The row is not edited (DIFFCOPY_OK.txt says why); DIFFCOPY_REF.tsv names the two copies for step 6b.
Step 6b was run on its own four times to show what DIFFCOPY_REF.tsv does (24 row objects each time; before operator= was added to the opt-in of 0x0047857D, which touches neither list):
- as in the kit: it passes, both copies are listed as reviewed;
- without DIFFCOPY_REF.tsv: it stops, two clashes, one for each of the two copies in 0x0041E6D3;
- with the first line naming 0x0042B707 instead of 0x0042B636: it stops, one clash, 0x0042B636 against 0x0041E6D3.
- with a kit that also changes the reviewed copies themselves (one line, `#pragma optimize("gy", off)`, in a throwaway copy of 0x0041E6D3's source: 66 bytes against 46): it stops, two clashes, "the kit changes an outside copy", although DIFFCOPY_REF.tsv names them.

**Compiler flags** (three changes in CATALOG_EDITS.tsv). 0x0047832D, 0x0047857D and 0x004788CA lose their trailing `/O1 /Oy-` and get the default `/O2 /Oy /W3`. No retail byte of the three rows asked for `/O1 /Oy-`: the functions are equal to retail with both.
With `/O1 /Oy-` the element's assignment and deleting destructor in the same objects get an EBP frame that retail does not have (42 against 39 bytes at 0x0047848C); with the default they are equal to retail.

**Copies in other rows (2 rows, one line each).** These hold copies of their own of the new names that differ from retail, and their code refers to them.
- 0x004EE23F and 0x0064DD9A: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY. The rows still match, and each also loses a differing copy of _M_insert_overflow (0x004E3526, 0x00656D5E).
**Left out.** The _M_clear of vector<CScriptGameResourceObjectScriptedThingBase> (0x00CD325F) and vector<CScreenFilterSThingByPass> (0x00CD3D0B) with their callers 0x00CD36DF and 0x00CD3DCD. 0x00CBFB7D holds differing copies of both, and the opt-in that removes them there changes two other copies that differ from retail (_M_insert_overflow of vector<float> and vector<C3DVector>).

0x0047A2F5 holds a differing copy of 0x0047889D, whose name does not change here; not edited. `logs/copies.txt`, `logs/definers.txt`.

**Tests.** The nine _M_clear rows and the three operator= rows have new tests that link with the row's object (the old ones declared the stand-in names or tested a copy of the text); the pass lines are unchanged. The test of 0x0064DD9A gets a body for _M_insert_overflow, which the row now calls out of line. The other landed tests are unchanged. `logs/kit_tests.log`.

**Link order.** The homes are in LINK_BREAKING_OPEN. The callers are here because each of them binds a home's new name or holds a copy of it.

**Homes that change from strong to pick-any.** Template members and inline functions are pick-any COMDATs.
Homes: 0x00460D67, 0x0046131B, 0x0046F68C, 0x00478469, 0x004786AC, 0x00478A02, 0x004E1BFB, 0x006568CF, 0x007890C7, 0x0042B636, 0x0042B677.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_VECCLEAR_1, nine vector _M_clear functions, three vector assignments and two list sizes get their STLport names
- Body: 24 rows. The functions that were landed as CActiveFile::OnReadFinished are std::vector<T>::_M_clear of nine element types, and three made-up Vector<T>::Assign are std::vector<T>::operator=. list<CActionParam*>::size and list<long>::size close 75 calls.
