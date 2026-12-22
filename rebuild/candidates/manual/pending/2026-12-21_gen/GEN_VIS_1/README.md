# GEN_VIS_1: the libpk visitors: eight classes named after their landed Visit functions

libpk has no PDB and no RTTI. Every name here is descriptive. The rule: a table whose slot 0 is landed under a class name fixes the class of its destructors
and constructor, and one class has one name.

| class | table | slot 0 (landed) | deleting destructor | destructor | constructor | sender |
|---|---|---|---|---|---|---|
| CCollectFreeMatchesA | 0x012B2614 | 0x00C10150 | 0x00C10820 | 0x00C10730 (GEN_HAND_2) | | |
| CCollectFreeMatchesB | 0x012B261C | 0x00C10190 | 0x00C10840 | 0x00C10760 (GEN_HAND_2) | | |
| CCollectAllItems | 0x012B2624 | 0x00C10720 | 0x00C10860 | 0x00C10770 (GEN_HAND_2) | | |
| CSoundResourceResetVisitor | 0x012B4168 | 0x00C2A450 | 0x00C2AB50 | 0x00C2AB40 | inline | 0x00C2A700 |
| CSoundResourceUpdateVisitor | 0x012B4170 | 0x00C2A460 | 0x00C2ABB0 | 0x00C2ABA0 | inline | 0x00C2A750 |
| CGridCursorUpdateVisitor | 0x012B4178 | 0x00C2A470 | 0x00C2ABE0 | 0x00C2ABD0 (GEN_HAND_2) | 0x00C2A620 | 0x00C2A7A0 |
| CAllocateEmitterVisitor | 0x012B4180 | 0x00C2A580 | 0x00C2AC30 | 0x00C2AC20 | 0x00C2A690 | 0x00C2A7F0 |
| CReleaseEmitterVisitor | 0x012B4188 | 0x00C2A5A0 | 0x00C2AC80 | 0x00C2AC70 | 0x00C2A6B0 | 0x00C2A840 |

Also landed with GEN_HAND_2: 0x00C10740, the deleting destructor of the abstract CItemVisitor (table 0x012B260C).

**Respelt landed names.** 0x00C2AB50 and 0x00C2AC30 were generated link-only names (coordinator ruling: they follow the table too). The item class CVisitedItem of
0x00C1EC70, 0x00C1ECF0, 0x00C10150 and 0x00C10190 becomes CListItem, the name the callers of the family use. CNavigatorStateMessage (0x00C2A620, 0x00C2A7A0) was the
class of table 0x012B4178, so it is CGridCursorUpdateVisitor.

**Senders.** 0x00C2A700, 0x00C2A750, 0x00C2A7F0 and 0x00C2A840 had one name at their own row and another at their only caller. They take the caller's name, as their
siblings 0x00C2BCF0 and 0x00C2BD40 did: CNavigatorSwitch::SendMessage012b4168 / SendMessage012b4170, CDispatcherA_00c2c7e0::Register, CAgentA_00c2c8f0::Handle.
These four names are weak (an address in each); they are for the cosmetic pass.

**Shared header.** New `libpk/CResourceVisitors.h` holds the five visitors of the resource lists, their three abstract bases and CNavigatorSwitch. The item visitors use the landed
`engine/CItemVisitor.h`.

**/EHsc.** Retail's deleting destructors of the eight classes are the 30-byte form that calls the destructor. VC7.1 emits it only under /EHsc; without it the destructor is expanded
(31 bytes). CATALOG_EDITS.tsv sets the flag for each row, with the reason. The landed pair 0x00C37400 / 0x00C37410 has the same finding.

**Include-only rows (THIN.tsv).** The constructors 0x00C2A620, 0x00C2A690 and 0x00C2A6B0 come from the unit of their caller, which needs the body for its register use (Option S). The five
unwind funclets 0x01213575, 0x01213587, 0x01213599, 0x012135AB and 0x012135BD include their parents.

**Tables without RTTI.** vtgate2 cannot find these tables. `vtnortti.py` read every slot against the retail table that the kit binds; the records are VT_ACCEPT.tsv,
logs/vt_<address>.expected and logs/vtnortti_<address>.txt. A table is recorded only when every slot is equal and the length is the same.

**Table 0x012B4160.** It was modelled twice, as CVtable_012b4160 (0x00C2AC50) and as CGridCursorVisitor (libpk/CGridCursor.h). Its item type is that of the landed Visit functions 0x00C2A580 and
0x00C2A5A0, so it is CResourceWorldVisitor now (libpk/CResourceWorldVisitor.h), and its deleting destructor 0x00C2AC50, slot 1 of the table, takes that name in this kit. GEN_GDP_V moves two of the
four visitors of libpk/CGridCursor.h onto the same base; the fraction and the maximum visitor still derive from CGridCursorVisitor. Table 0x012B260C is still CVisitorBase_00c19d90 at 0x00C19D90.

**Handler thunks.** 0x00C2A700, 0x00C2A750, 0x00C2A7F0 and 0x00C2A840 are EH functions whose name changes, so the name of their `__ehhandler$` thunk changes with it; HAND.tsv names the four pairs (map only, no address).

**Tests.** The two destructor groups had tests that only printed PASS, or tested another class. They now check the class shape (one destructor run, one free, base part in charge). The other
tests are respelt; those of 0x00C2A690, 0x00C2A6B0, 0x00C2A700 and 0x00C2A750 are new.

**Funclet rows (5).** 0x01213575, 0x01213587, 0x01213599, 0x012135AB, 0x012135BD: include-only rows of edited parents. The own function of such a row is its parent's, so HAND.tsv repeats the parent's own planned pairs for it: 13 lines, target `-`, written by a script (`funclet_hand.py`) from the kit's plan for the parent; it stops when a pair of the parent is not planned. 4 of the lines are self respells, where the row's self is the parent's renamed function.

**Include-parent rule.** Applied to 0x01213575, 0x01213587, 0x012135AB and 0x012135BD: these rows only include their parent's source and take the parent's new name, which the table at HEAD already binds at the parent. They write no binding at their own address.

**Left: 0x012B4150 stays split.** The kit takes the stand-in name ??_7T away at 0x00C2AB40 and 0x00C2ABA0. One landed row outside the kit, the unnamed destructor 0x00C45070, still binds it there. It is the destructor of the two-slot visitor with table 0x012B7BB4 and goes with the later visitor kit.

**Four more destructors agree.** 0x00C10730, 0x00C10760, 0x00C10770 and 0x00C2ABD0 keep their landed names; this kit replaces the last stand-in name that a caller had for each.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 20 at HEAD, 5 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 28. Landed units that define one of them: 3 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00C10860 | `??_GCCollectAllItems@@UAEPAXI@Z` | pick-any | 0x00C10400 | pick-any | yes | yes |
| 0x00C10820 | `??_GCCollectFreeMatchesA@@UAEPAXI@Z` | pick-any | 0x00C104F0 | pick-any | yes | yes |
| 0x00C10840 | `??_GCCollectFreeMatchesB@@UAEPAXI@Z` | pick-any | 0x00C104F0 | pick-any | yes | yes |

- Functions of other landed rows that the kit's objects emit: 60:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C10820 | `??1CCollectFreeMatchesA@@UAE@XZ` | pick-any | 0x00C10730 | pick-any | yes | new |
| 0x00C10820 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C10840 | `??1CCollectFreeMatchesB@@UAE@XZ` | pick-any | 0x00C10760 | pick-any | yes | new |
| 0x00C10840 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C10860 | `??1CCollectAllItems@@UAE@XZ` | pick-any | 0x00C10770 | pick-any | yes | new |
| 0x00C10860 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C2A620 | `??1CGridCursorUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABD0 | pick-any | yes | new |
| 0x00C2A620 | `??_GCGridCursorUpdateVisitor@@UAEPAXI@Z` | pick-any | 0x00C2ABE0 | pick-any | yes | new |
| 0x00C2A620 | `??_GCVtable_012b4158@@UAEPAXI@Z` | pick-any | 0x00C2AC00 | pick-any | yes | new |
| 0x00C2A690 | `??1CAllocateEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC20 | pick-any | yes | new |
| 0x00C2A690 | `??_GCAllocateEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC30 | pick-any | yes | new |
| 0x00C2A690 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2A6B0 | `??1CReleaseEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC70 | pick-any | yes | new |
| 0x00C2A6B0 | `??_GCReleaseEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC80 | pick-any | yes | new |
| 0x00C2A6B0 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2A700 | `??1CSoundResourceResetVisitor@@UAE@XZ` | pick-any | 0x00C2AB40 | pick-any | yes | new |
| 0x00C2A700 | `??_GCSoundResourceResetVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AB50 | pick-any | yes | new |
| 0x00C2A700 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2A750 | `??1CSoundResourceUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABA0 | pick-any | yes | new |
| 0x00C2A750 | `??_GCSoundResourceUpdateVisitor@@UAEPAXI@Z` | pick-any | 0x00C2ABB0 | pick-any | yes | new |
| 0x00C2A750 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2A7A0 | `??1CGridCursorUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABD0 | pick-any | yes | new |
| 0x00C2A7A0 | `??_GCGridCursorUpdateVisitor@@UAEPAXI@Z` | pick-any | 0x00C2ABE0 | pick-any | yes | new |
| 0x00C2A7A0 | `??_GCVtable_012b4158@@UAEPAXI@Z` | pick-any | 0x00C2AC00 | pick-any | yes | new |
| 0x00C2A7F0 | `??1CAllocateEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC20 | pick-any | yes | new |
| 0x00C2A7F0 | `??_GCAllocateEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC30 | pick-any | yes | new |
| 0x00C2A7F0 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2A840 | `??1CReleaseEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC70 | pick-any | yes | new |
| 0x00C2A840 | `??_GCReleaseEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC80 | pick-any | yes | new |
| 0x00C2A840 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2AB40 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2AB50 | `??1CSoundResourceResetVisitor@@UAE@XZ` | pick-any | 0x00C2AB40 | pick-any | yes | new |
| 0x00C2AB50 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2ABA0 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2ABB0 | `??1CSoundResourceUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABA0 | pick-any | yes | new |
| 0x00C2ABB0 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x00C2ABE0 | `??1CGridCursorUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABD0 | pick-any | yes | new |
| 0x00C2ABE0 | `??_GCVtable_012b4158@@UAEPAXI@Z` | pick-any | 0x00C2AC00 | pick-any | yes | new |
| 0x00C2AC20 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2AC30 | `??1CAllocateEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC20 | pick-any | yes | new |
| 0x00C2AC30 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2AC50 | `??1CAllocateEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC20 | pick-any | yes | new |
| 0x00C2AC70 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x00C2AC80 | `??1CReleaseEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC70 | pick-any | yes | new |
| 0x00C2AC80 | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x01213575 | `??1CSoundResourceResetVisitor@@UAE@XZ` | pick-any | 0x00C2AB40 | pick-any | yes | new |
| 0x01213575 | `??_GCSoundResourceResetVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AB50 | pick-any | yes | new |
| 0x01213575 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x01213587 | `??1CSoundResourceUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABA0 | pick-any | yes | new |
| 0x01213587 | `??_GCSoundResourceUpdateVisitor@@UAEPAXI@Z` | pick-any | 0x00C2ABB0 | pick-any | yes | new |
| 0x01213587 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | new |
| 0x01213599 | `??1CGridCursorUpdateVisitor@@UAE@XZ` | pick-any | 0x00C2ABD0 | pick-any | yes | new |
| 0x01213599 | `??_GCGridCursorUpdateVisitor@@UAEPAXI@Z` | pick-any | 0x00C2ABE0 | pick-any | yes | new |
| 0x01213599 | `??_GCVtable_012b4158@@UAEPAXI@Z` | pick-any | 0x00C2AC00 | pick-any | yes | new |
| 0x012135AB | `??1CAllocateEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC20 | pick-any | yes | new |
| 0x012135AB | `??_GCAllocateEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC30 | pick-any | yes | new |
| 0x012135AB | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |
| 0x012135BD | `??1CReleaseEmitterVisitor@@UAE@XZ` | pick-any | 0x00C2AC70 | pick-any | yes | new |
| 0x012135BD | `??_GCReleaseEmitterVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC80 | pick-any | yes | new |
| 0x012135BD | `??_GCResourceWorldVisitor@@UAEPAXI@Z` | pick-any | 0x00C2AC50 | pick-any | yes | new |

## Landing
- Queue subject: `land: the libpk visitors take the class names of their landed Visit functions (GEN kit GEN_VIS_1)`
- Body: `Eight visitor classes and their abstract item-visitor base: deleting destructors, destructors, constructors and senders take one name per table. New shared header libpk/CResourceVisitors.h. All names descriptive (no PDB or RTTI in libpk).`
