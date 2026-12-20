# LF6_CPCALL_1: Five CCountedPointer<T>(T*) homes become explicit instantiations under their PDB spellings, and their callers stop emitting differing copies (ruling R4b pilot)

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPCALL_1.tsv`, `logs/edits.patch`). Built at 2e153af82a. Gated at 2e153af82a: `KIT_LF6_CPCALL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x0041956C `??0?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@QAE@PAVCAEnvironmentInteraction@NParticleEngine@@@Z` (was `??0CCountedPointer_00419086@@QAE@PAX@Z`), 0x0065E198 `??0?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@PAVCVillageTaskPatrol@@@Z` (was `??0CCountedPointer_0065d258@@QAE@PAX@Z`), 0x0065E1DB `??0?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@PAVCVillageTaskPickCrops@@@Z` (was `??0CCountedPointer_0065d263@@QAE@PAX@Z`), 0x0065E2E0 `??0?$CCountedPointer@VCVillageTaskSecuritySweep@@@@QAE@PAVCVillageTaskSecuritySweep@@@Z` (was `??0CCountedPointer_0065d2b1@@QAE@PAX@Z`), 0x0065E29D `??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z` (was `??0CCountedPointer_0065d29b@@QAE@PAX@Z`).

**Headers.** None changed. The homes explicitly instantiate engine/CCountedPointer.h's (T*) constructor (FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY, T only declared). The callers define the existing opt-in FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR (declaration-only (T*) constructor) before the header.

**Ruling R4b** (advisor, EXTRA_RULES "2026-12-19 night advisor ruling R4b"): a declaration edit in the copy rows, a narrow extension of rule 4; not rule 3. These rows are its pilot (the four LF6_CPTRCTOR_2 rows and the two LF2_CPTRCTOR_1 rows that gate step 6b stopped).
**Caller edits** (caller: spelling -> home; caller copy size v retail home size):
  - 0x004174F1 InitParticleEngine: ??0?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@QAE@PAVCAEnvironmentInteraction@NParticleEngine@@@Z -> 0x0041956C; 65 v 62 bytes.
  - 0x0065B854 AddThingToVillage: ??0?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@PAVCVillageTaskPatrol@@@Z -> 0x0065E198 and ??0?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@PAVCVillageTaskPickCrops@@@Z -> 0x0065E1DB; 65 v 62 bytes each.
  - 0x00659800 CalculateSecuritySweepTasks: ??0?$CCountedPointer@VCVillageTaskSecuritySweep@@@@QAE@PAVCVillageTaskSecuritySweep@@@Z -> 0x0065E2E0; 65 v 62 bytes.
  - 0x0065BE6C UpdateHornTasks: ??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z -> 0x0065E29D; 65 v 62 bytes.
**Cause of 65 v 62.** The callers are frame-pointer size TUs (`#pragma optimize("y", off)`), so their copy of the in-class constructor got a push ebp / mov ebp,esp frame; retail's homes are the 62-byte FPO size body. Retail calls the homes from these callers (their census references), so the copies were never retail's.
**R4b checks per caller** (respell_batch --r4b, private patch handed back): census reference target = home; the leaf leafeq-equal (unchanged); decl_check.rest_equal with only the copy gone. The copy's own pick-any helpers leave with it (main's reading of condition 3: only the copy and pick-any COMDATs nothing but the copy referenced); every other section is byte- and relocation-equal; the ctor spelling becomes an undefined reference.
**Helpers that leave with the copies** (caller: symbol, size; each COMDAT selection 2 at HEAD and referenced only by the departed copy, so the new object no longer names it):
  - 0x004174F1: ?DeleteData@?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@SIXPAX@Z (8 bytes; home row 0x00419086); ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (26 bytes; no retail address).
  - 0x0065B854: ?DeleteData@?$CCountedPointer@VCVillageTaskPatrol@@@@SIXPAX@Z (11 bytes; 0x0065D258); ?DeleteData@?$CCountedPointer@VCVillageTaskPickCrops@@@@SIXPAX@Z (11 bytes; 0x0065D263); ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (26 bytes).
  - 0x00659800: ?DeleteData@?$CCountedPointer@VCVillageTaskSecuritySweep@@@@SIXPAX@Z (11 bytes; 0x0065D2B1); ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (26 bytes).
  - 0x0065BE6C: ?DeleteData@?$CCountedPointer@VCVillageTaskHorn@@@@SIXPAX@Z (11 bytes; 0x0065D29B); ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (25 bytes).
  Each DeleteData spelling still resolves to its landed row.
**Size TU.** The homes keep their HEAD `#pragma optimize("s",on)` (Inline-budget line): retail's 62-byte body; the /O2 instantiation is 78 bytes.
**Tests.** All rows keep their HEAD tests.
**Gate numbers.** Step 5 pk_all NEQ 0 gained (EQ 27, NOADDR 210; 55 owner NEQ copies unchanged HEAD debt); step 6b 9 row objects, 0 clashes, 0 outside definers of the 5 new selves; step 7d LEAFEQ PASS on all 9 rows (the four callers' leaves 119 / 1502 / 1074 / 336 bytes unchanged); step 7b owner link 0 LNK2005; step 8 moves 5 expected 5.

**Link items cleared (5).** group 2 wrong bindings 0x0041956C, 0x0065E198, 0x0065E1DB, 0x0065E2E0 and 0x0065E29D: each home now defines the spelling its caller binds, and the caller no longer defines a differing pick-any copy of it.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 0041956c split_fixable -> agree_pdb; 0065e198 split_fixable -> agree_pdb; 0065e1db split_fixable -> agree_pdb; 0065e29d split_fixable -> agree_pdb; 0065e2e0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five CCountedPointer<T>(T*) homes become explicit instantiations under their PDB spellings, and their callers stop emitting differing copies (ruling R4b pilot), 5 rows, 5 tracker moves (LF6 kit LF6_CPCALL_1)`
- Body: `Link-first group 2 (ruling R4b pilot): five CCountedPointer<T>(T*) rows (0x0041956C, 0x0065E198, 0x0065E1DB, 0x0065E2E0, 0x0065E29D) were stand-ins, and their callers 0x004174F1, 0x0065B854, 0x00659800 and 0x0065BE6C each emitted a 65-byte frame-pointer copy under the PDB spelling. The homes are now explicit instantiations of the shared header; the callers declare the constructor only (FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR) and call the homes, as retail does, with their leaves unchanged. Built at 2e153af82a: 5 moves expected (split_fixable -> agree_pdb).`
