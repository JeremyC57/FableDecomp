# B_CALLERNAMES_1: callers use the names that their callees already have

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_CALLERNAMES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 83b8c40e2a. Gated at fe9a3814dc. It needs no other open kit. One shared header gets an add-only opt-in, off by default; no compiler flag changes.

Homes: 0x0057F97D, 0x0057F992, 0x00592E2B, 0x0059387C, 0x00AD3940 change from strong to pick-any (four template instances and an inline member). No row of the kit adds or changes a copy that differs from its home.

| Home | Kind at HEAD | Kind now | Landed objects outside the kit that define the new name | Rows that still call the old name |
|---|---|---|---|---|
| 0x0057F97D | strong | pick-any | none that differs (outdiff) | none: no table line and no other landed object has it |
| 0x0057F992 | strong | pick-any | none that differs (outdiff) | none: no table line and no other landed object has it |
| 0x00592E2B | strong | pick-any | none that differs (outdiff) | none: no table line and no other landed object has it |
| 0x0059387C | strong | pick-any | none that differs (outdiff) | none: no table line and no other landed object has it |
| 0x00AD3940 | strong | pick-any | none that differs (outdiff) | none: no table line and no other landed object has it |


## 1. What changes

**Problem.** The home row of each function below is right and has the right name. A caller called it under a made-up name that nothing defines, so a link has an open name. The callers now declare the real function through the shared STLport headers or by its real declaration.

**Names closed: 15.** Every landed row binds one spelling, and no landed object holds a copy under it that differs from the home.

| Home | Name | Changed here |
|---|---|---|
| 0x0057F338 | std::__copy_backward<CHeroMarriageInfo*> | 0x0057F97D |
| 0x0057F2D1 | std::__uninitialized_fill_n<CHeroMarriageInfo*> | 0x0057F992 |
| 0x005927AB | std::__copy_backward<CFadeInFadeOutBase*> | 0x00592E2B |
| 0x00592FD5 | std::__uninitialized_fill_n<CFadeInFadeOutBase*> | 0x0059387C |
| 0x005930C4 | std::__copy_backward<pair<long, CDefPointer<const CContextSensitiveItemDef> >*> | 0x005939C7, 0x00593EBB |
| 0x004B8FF0 | std::__find<const CCharString*> | 0x006E2CF0 |
| 0x006C77E0 | map<long, COpinionDeed*>::find | 0x006C5A50, 0x006C5F80 |
| 0x0042FE07 | _Rb_tree<unsigned long, pair<const unsigned long, unsigned long> >::_M_erase | 0x006301A0 |
| 0x0042AD34 | _Rb_tree<CCharString, pair<const CCharString, unsigned long> >::_M_lower_bound | 0x009CCDF0 |
| 0x009D2B50 | the same tree's _M_upper_bound | 0x009CCDF0 and the home itself, see below |
| 0x004A9CF0 | _List_base<CMessageEvent>::clear | 0x004AD650, 0x004A0220 |
| 0x004CF810 | set<unsigned long>'s _M_erase | 0x00AE7150, 0x00AD7400, 0x008A0CB0, 0x00AD71B0 |
| 0x006550E2 | list<CIntelligentPointer<const CThing> >::erase | 0x0064A1AE |
| 0x005C08D3 | std::find_if<NInventory::CCategory*, CIsInventoryCategory> | 0x005BF414, 0x005BF654 (which also held a differing body under the made-up name) |
| 0x0052BD70 | std::__destroy_aux<CEntityScriptInfo*> | one table line, witness 0x00BFEE7A, that no landed object defines or uses |

**Names that stay open.** The callers here are cured, but:

| Home | Name | Why it stays open |
|---|---|---|
| 0x0045228F | CPersistContext::Transfer<CDefString> | 0x00675E20 holds a used copy that differs (strong, 60 bytes against 55); 0x007E1E30 holds a differing body (60 bytes) under the name that is not a template. Both stand there at HEAD; the kit does not touch these rows or the home |
| 0x005359D0 | vector<CCountedPointer<CComponent> >::_M_insert_overflow | 0x00533BC0, 0x00551EA0, 0x005B76D1 and 0x005B8743 hold used copies that differ, all at HEAD |
| 0x00514C10 | set<unsigned long>'s insert_unique | 0x009C8990 holds a used copy that differs, at HEAD |
| 0x004855A3 | _List_base<CList*>::clear | 0x00625ED0 has it under a name of its own; five rows (0x005E41E0 0x005FCE60 0x00621720 0x00621C80 0x00625A20) hold unused copies of 47 bytes against 39 |
| 0x00472038 | ~_Vector_base<EOpinionAttitudeType> | its caller 0x00472033 is not in the kit: as ~vector<EOpinionAttitudeType> (5 bytes) it would stand beside unused copies of 14 bytes in twelve landed rows |

28 rows.

**Names of the rows' own functions.** Eleven change:

- 0x00AD3940 was CTCLook::IsTurningBody. It is QuadricOptimiserInternals::CIndexList::AddIndex(unsigned long). Three proofs: the inline member of the shared engine/QuadricOptimiserTypes.h compiles to exactly the retail bytes; the function stands between CIndexList::Clear 0x00AD3900 and the constructor of map<unsigned long, float> 0x00AD3960 of the same unit; FableWin.pdb has ?AddIndex@CIndexList@QuadricOptimiserInternals@@QAEXK@Z (one PDB). Retail returns no value, so the bool of the old name was wrong. No code in retail calls it. The real CTCLook::IsTurningBody is 0x00753020; engine/CTCLook.h and 0x00753E90 mean that one, and no other row or table line has the old name for 0x00AD3940.
- 0x009D2B50 declared _M_upper_bound public. In STLport 4.6 it is private, as the landed 0x0042AD34 has it, and both callers (0x009CCDF0, 0x009CCEF0) bind the private spelling. No landed row binds or defines the public one; its only table line was the row's own.
- 0x0057F97D, 0x00592E2B: std::__copy_backward_ptrs; 0x0057F992, 0x0059387C: std::uninitialized_fill_n, in the form of the landed 0x00476497 and 0x00476505. No landed row calls them. Both PDBs are Dinkumware builds, so these are the names that STLport gives.
- 0x004AD650: the scalar deleting destructor of CMessageEventManager (FableWin.pdb; shared engine/CMessageEventManager.h).
- 0x006C5A50: the class is CTCHeroOpinionDeedLog, without the suffix; its caller 0x0065CB6B binds that name already. 0x008A0CB0 takes its set<unsigned long>& parameter and is public virtual, as in both PDBs.
- 0x005939C7 and 0x00593EBB keep descriptive names (ForwardCopyBackward_<address>). They are byte twins with the same callee, so the STLport helper that each one is cannot be told apart. Both have their lines in DESCRIPTIVE.tsv.

**Header.** engine/NGameText_CDataBank.h: FABLE_RETAIL_NGAMETEXT_GETALLTEXTENTRIES_DECL declares CDataBank::GetAllTextEntriesForNarrator 0x009C8990 (both PDBs, public; declaration only). Its only user is 0x008A0CB0. No static assertion stands below the insertion.

**Models.** 0x00AD7400, 0x00AD71B0, 0x00545E60 and 0x008A0CB0 use the shared STLport headers (and engine/QuadricOptimiserTypes.h) in place of containers written in the row. So do 0x0057F97D, 0x0057F992, 0x00592E2B, 0x0059387C, 0x005939C7, 0x00593EBB and 0x006E2CF0 for STLport's tag types. 0x00545E60 takes CComponent from engine/NUISystem_CComponent.h, 0x008A0CB0 CDataBank and CCharString from engine/NGameText_CDataBank.h and fable_string.h. 0x006C5A50 takes its class from engine/CTCHeroOpinionDeedLog.h, 0x008A0CB0 takes CTCTalk from engine/CTCTalk.h and 0x0047E07F takes CDefPointer from engine/CDefPointer.h, each in place of a local model. 0x006301A0 takes the size-mode destructor of the shared header (FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER). 0x0047D78B and 0x0047E07F take NUISystem::CList from engine/NUISystem_CList.h (landed opt-ins) and clear the list through its public getter GetPreviousSelected, so that they do not hold a second body of ClearPreviousSelected, whose home 0x0048573D is an ordinary function.

One local model is new: CIsInventoryCategory in 0x005BF654, the predicate of the find_if call (FableWin.pdb). engine/CCategory.h defines it only in the opt-in branch that also defines NInventory::CCategory and its std::vector of CItem; the row has its own models of these classes since before the kit, and the two do not fit together.

## 2. Copies, tests, checks

**Copies that differ from their home (NEQ).** Five of the 28 objects hold one each. All of them stand in HEAD's object too.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x005BF414 | CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound | 0x004365B0 | used, at HEAD |
| 0x005BF654 | CDefClassBase::GetSubDef<CHeroTitleDef> | 0x005B1E5A | used, at HEAD |
| 0x0047D78B | CGameEvent::CGameEvent(long) | 0x004159B0 | unused, at HEAD |
| 0x0064A1AE | CThing::HasTC | 0x004118C0 | unused, at HEAD |
| 0x009D2B50 | less<CCharString>::operator() | 0x0042AAB3 | unused, at HEAD |

The kit changes neither these homes nor their names.

**Tests.** 0x0057F97D, 0x0057F992, 0x00592E2B, 0x0059387C, 0x005939C7, 0x00593EBB and 0x00AD3940 have new tests that link with the row's object; the pass lines are unchanged. The others keep theirs. `logs/kit_tests.log`.

**Call targets.** Every call of the 28 functions was compared with retail before the build: no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_CALLERNAMES_1, callers use the names that their callees already have
- Body: 28 rows. Callers of fifteen STLport functions and one STLport table line drop made-up names, so these names have one spelling and one body. 0x00AD3940 is QuadricOptimiserInternals::CIndexList::AddIndex (FableWin.pdb), 0x004AD650 the deleting destructor of CMessageEventManager. Four more names keep differing copies in rows outside the kit and stay open.
