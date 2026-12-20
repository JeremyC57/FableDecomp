# CX1_PPBASE_1: NHitLocations::CPhysicalPrimitiveBase's destructor defines its PDB name as a pick-any home instead of the shared ??1T stand-in

CX1 link-first hand kit (group 1, collisions (the shared ??1T@@QAE@XZ stand-in); rule 3 pick-any home (approved inline home, emitted through the DEFDTOR qualified-call harness)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PPBASE_1.tsv`, `logs/edits.patch`). Built at 3007be3e42. Gated at 3007be3e42: `KIT_CX1_PPBASE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0067F560 `??1CPhysicalPrimitiveBase@NHitLocations@@UAE@XZ` (was `??_7T@@6B@`).

**Headers.** One guarded header opt-in: engine/NHitLocations_CPhysicalPrimitiveBase.h gains FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR (off by default), an `inline` out-of-class definition of the empty virtual destructor placed after the class and its size assert, so no default-path line moves (the assert typedef carries __LINE__) and no other includer's preprocessed text changes (4b). The class declaration is unchanged. The row moves from a local one-method class onto that shared header.

**Rule 3 home (pick-any).** 0x0067F560 is the inline destructor's pick-any COMDAT, emitted by an anonymous-namespace qualified-call harness (a destructor's address cannot be taken; the DEFDTOR form). Retail evidence for inline: the deleting destructors 0x0067F570 (this class) and 0x0067F770 (CPhysicalPrimitiveCylinder) expand the vftable store instead of calling 0x0067F560, and the landed 0x0067FDD0 (CPhysicalPrimitiveCylinder::Alloc, a local model with an inline `virtual ~CPhysicalPrimitiveBase() {}`) already emits the same COMDAT pick-any, comdat_cmp IDENTICAL to the home (selection 2, bytes, relocation names; gate 6b). An out-of-line strong definition would clash with that copy (the first gate's 6b stop). No copy is retired: 0x0067FDD0 is unchanged.
**Homes (1).** 0x0067F560 `??1CPhysicalPrimitiveBase@NHitLocations@@UAE@XZ`: the pick-any home (rule 3; header opt-in FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR). The landed copies 0x0067F790, 0x0067F9B0, 0x0067FDB0 and 0x0067FDD0 (local models with an inline empty destructor) are comdat_cmp IDENTICAL to it (selection 2, bytes, relocation ??_7CPhysicalPrimitiveBase@NHitLocations@@6B@; gate 6b: 4 identical pick-any copies); none is retired.
**Row 0x0067F560.** RELOCATION_MATCH (7 bytes, the vftable store). The object also emits the class vftable and its ??_G / ??_E COMDATs; the ??_G is reached by the leaf through the vftable and is booked addr:0067f570 (NOHOME_BOOK.tsv): its body grades at 0x0067F570, the landed scalar deleting destructor row of that class, which still defines the global-namespace spelling ??_GCPhysicalPrimitiveBase@@UAEPAXI@Z on a local class (one of the held vftable-slot ??_G rows; NAME_FIXES line open under the gthin hold).
**Binders.** None: no row binds 0x0067F560 (reloc_bindings and the census are empty for it).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0067F560 (`sub_0067f560` -> `NHitLocations::CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase`).

**Link items cleared (1).** 0x0067F560 leaves the 175-home ??1T@@QAE@XZ collision and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0067f560 standin -> agree_pdb; 0125b97c split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NHitLocations::CPhysicalPrimitiveBase's destructor defines its PDB name as a pick-any home instead of the shared ??1T stand-in, 1 rows, 2 tracker moves (CX1 kit CX1_PPBASE_1)`
- Body: `The 7-byte destructor at 0x0067F560 stores NHitLocations::CPhysicalPrimitiveBase's own vftable; it now defines its FableWin name as the pick-any home of the inline destructor (a guarded opt-in on the shared class header; the copy 0x0067FDD0 already emits is comdat_cmp identical) instead of the shared ??1T stand-in on a local class. Built at 3007be3e42: 2 moves expected (split_unknown -> split_fixable, standin -> agree_pdb).`
