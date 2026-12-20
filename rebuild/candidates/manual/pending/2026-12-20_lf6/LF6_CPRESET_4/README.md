# LF6_CPRESET_4: CCountedPointer<CScriptThing>'s copy constructor becomes an explicit instantiation of the shared header under its PDB spelling

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPRESET_4.tsv`, `logs/edits.patch`). Built at d8de5257bd. Gated at d8de5257bd: `KIT_LF6_CPRESET_4_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00704430 `??0?$CCountedPointer@VCScriptThing@@@@QAE@ABV0@@Z` (was `??0?$CCountedPointer@VCUnprovenPointee_00704430@@@@QAE@ABV0@@Z`).

**Headers.** None changed. The row explicitly instantiates the copy constructor of engine/CCountedPointer.h.

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation from the shared header; not rule 3), as LF6_CPRESET_3.
**Left by the build (respell_batch LEFT.tsv).** The two Resets planned with it, 0x00403E40 CCountedPointer<NGameText::CDataBank>::Reset and 0x008AB230 CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::Reset, did not prove. Their new objects would name, as new, a NEQ pick-any ReleaseData copy (?ReleaseData@?$CCountedPointer@VCDataBank@NGameText@@@@QAEXXZ @ 0x00403750; ?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ @ 0x007E70E0), which is HEAD debt that needs its own fix first. They stay open and are not in this kit.
**File name.** 0x00704430 keeps its old file name (CCountedPointerCBankFileAsyncEntry_CCountedPointerCBankFileAsyncEntry_00704430.cpp).
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 0); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 323 objects outside the kit define them, 323 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00403E40 (`CCountedPointer_CIPhysicsFacesSegmentBase_const::Reset` -> `CCountedPointer<NGameText::CDataBank>::Reset`), 0x00704430 (`_global::CCountedPointer_CopyCtor_00704430` -> `CCountedPointer<CScriptThing>::CCountedPointer`).

**Link items cleared (1).** group 2 wrong bindings: 0x00704430 now defines the spelling its retail callers bind (they bound the pick-any copy in 0x00704860).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00704430 split_fixable -> agree_pdb.

**Left.** 2 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CScriptThing>'s copy constructor becomes an explicit instantiation of the shared header under its PDB spelling, 1 rows, 1 tracker moves (LF6 kit LF6_CPRESET_4)`
- Body: `Link-first group 2: CCountedPointer<CScriptThing>'s copy constructor 0x00704430 was a stand-in, so its callers bound a pick-any copy in another row. The row is now an explicit instantiation of the shared engine/CCountedPointer.h under its FableWin spelling. Built at d8de5257bd: 1 moves expected (split_fixable -> agree_pdb).`
