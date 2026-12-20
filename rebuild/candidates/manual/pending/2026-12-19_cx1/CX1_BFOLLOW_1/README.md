# CX1_BFOLLOW_1: five real-function binders (CTCEntityEvents::AddEvent, CBankFileAsync::GetAsyncEntry, CHitLocationDef::operator=, CBankFileAsyncEntry::BeginReadData and BeginReadDataAutoAlloc) call the CCountedPointer members by the PDB names their target rows define

CX1 link-first hand kit (group 1, the coordinator ruling (b) follow-up of CX1_CPTR_1 (binder respells left for a follow-up kit)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_BFOLLOW_1.tsv`, `logs/edits.patch`). Built at f0df62f55d. Gated at f0df62f55d: `KIT_CX1_BFOLLOW_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x008119A0 `?DeleteData@?$CCountedPointer@VCEventBase@NEntityEvents@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAVCEventBase@NEntityEvents@@@Z`), 0x009D6A60 `?DeleteData@?$CCountedPointer@VCBankFileAsyncEntry@@@@SIXPAX@Z` (was `?DeleteBankFileAsyncEntry@@YIXPAX@Z`), 0x00461B5C `?ShareData@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@PAVCCPPointerInfo@@@Z` (was `?ShareData@CPhysicalPrimitivePointer@@QAEXPAUCPhysicalPrimitiveBase@@PAVCCPPointerInfo@@@Z`), 0x009A42B0 `?DeleteData@?$CCountedPointer@VCBankFileAsyncData@@@@SIXPAX@Z` (was `?Destroy_009a42b0@@YIXPAX@Z`).

**Headers.** No header change. 0x009D58D0 and 0x00461ACD move onto the shared engine/CCountedPointer.h (existing opt-ins: DELETEDATA_DECL_ONLY; SHAREDATA_DECL_ONLY + EXPAND_ASSIGN_PASS33) in place of their row-local counted-pointer models; 0x008113C0, 0x009D6060 and 0x009D6100 keep their row-local models and declare DeleteData as the template's static member (the SCountBlock constructor of 0x009D6060 / 0x009D6100 is defined out of class after the template).

**Rows (5, binders only).** No self changes. Each binder's leaf is unchanged except the callee spelling (leafeq / objeq under the rename map); every pick-any copy the shared header brings is unreferenced or graded EQ at its landed address (009D58D0: the copy constructor 0x009D69A0 and destructor 0x009C9FC0 EQ).
**Ruling.** Coordinator ruling (b) (2026-12-19): CX1_CPTR_1 respelt the selves 0x008119A0, 0x009D6A60, 0x00461B5C and 0x009A42B0 and left these five real-function binders on the old spellings (alias group, split_fixable). This kit moves them, so the four addresses agree. 0x009A42B0's old binder spelling was the stand-in ?Destroy_009a42b0@@YIXPAX@Z.

**Link items cleared (4).** 0x008119A0, 0x009D6A60, 0x00461B5C and 0x009A42B0: the last binders of their old spellings now use the PDB spelling the target row defines, so each address has one spelling (split_fixable -> agree_pdb).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00461b5c split_fixable -> agree_pdb; 008119a0 split_fixable -> agree_pdb; 009a42b0 split_fixable -> agree_pdb; 009d6a60 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: five real-function binders (CTCEntityEvents::AddEvent, CBankFileAsync::GetAsyncEntry, CHitLocationDef::operator=, CBankFileAsyncEntry::BeginReadData and BeginReadDataAutoAlloc) call the CCountedPointer members by the PDB names their target rows define, 5 rows, 4 tracker moves (CX1 kit CX1_BFOLLOW_1)`
- Body: `The five real-function binders CX1_CPTR_1 left for a follow-up kit (coordinator ruling (b)) now call CCountedPointer<NEntityEvents::CEventBase>::DeleteData, CCountedPointer<CBankFileAsyncEntry>::DeleteData, CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::ShareData and CCountedPointer<CBankFileAsyncData>::DeleteData by the PDB names their target rows define. Built at f0df62f55d: 4 moves expected (split_fixable -> agree_pdb).`
