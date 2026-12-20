# LF6_BARHEALTH_1: NPlayerGui::CDrawQuestInfo::AddBarHealth moves onto the shared quest-info header, so it binds the PDB counted-pointer instances

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_BARHEALTH_1.tsv`, `logs/edits.patch`). Built at 629f7aab57. Gated at 629f7aab57: `KIT_LF6_BARHEALTH_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x0065707E `??0?$CCountedPointer@VCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@@@QAE@PAVCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@@Z` (was `?`), 0x00654B36 `??$?0VCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@@?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@QAE@ABV?$CCountedPointer@VCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@@@@Z` (was `?`), 0x00654B0A `?ReleaseData@?$CCountedPointer@VCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@@@QAEXXZ` (was `?`), 0x0064A450 `??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z` (was `?`), 0x0064A3ED `?AddElement@CDrawQuestInfo@NPlayerGui@@AAEXV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z` (was `?`).

**Headers.** engine/NPlayerGui_CDrawQuestInfo.h gains the guarded add-only opt-in `FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH`: the declarations `CQuestInfoElementBar(const CThingPhysical&, const CRGBColour&, long, float)` (Ego_r.pdb + FableWin.pdb ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z, retail 0x0064A450) and `long AddBarHealth(const CThingPhysical&, const CRGBColour&, const CCharString&, float)` (public, both PDBs). No layout change; no other includer defines the macro.

**Port.** The row's local CCharString / CRGBColour / CThingPhysical / CIntelligentPointer / CQuestInfoElement / CQuestInfoElementBar / CDrawQuestInfo models and its in-namespace `#include "engine/CCountedPointer.h"` are replaced by engine/CThingPhysical.h + engine/NPlayerGui_CDrawQuestInfo.h with AddBar 0x0064F7FC's opt-in set (QUEST_INFO_ADD_PASS33 keeps the converting copies and ~CCountedPointer<CQuestInfoElement> declaration-only) and RemoveElementsForThing 0x006473B9's thing opt-ins. The list walk is the std::list iterator loop of 0x006473B9; the UID compare reads CThing::GetUniqueID (UniqueID +0x18, Ego_r).
**Pragma placement.** The size pragmas move below the includes (as 0x006473B9): above them the STLport list-iterator copies 0x0041C780 / 0x0041C7A0 / 0x0041C7C0 compiled as size bodies and graded NEQ; below them they grade EQ and the leaf is unchanged (RELOCATION_MATCH).
**IS_THING_ALIVE** stays an out-of-line call (0x00655D04, the same spelling as HEAD): a function template declaration in the row, no body.
**Proof.** Binder leafeq of the unchanged self under the five callee pairs (LEAFEQ.tsv).
**Tests.** The row has no test.
**Tracker moves** (EXPECTED_MOVES.tsv, 5): 0x0064A3ED, 0x00654B0A, 0x00654B36, 0x0065707E split_fixable -> agree_pdb; 0x0064A450 split_unknown -> split_fixable (the caller now names the thing-bar ctor's PDB spelling ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z while the row 0x0064A450 still defines its stand-in ??0CQuestInfoElementBar@@QAE@PAVCThingPhysical@@ABVCRGBColour@@JM@Z: a recorded split for a later respell of that row).
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 3, NOADDR 10); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x0064F885; step 7b owner link 0 LNK2005 gained; step 8 moves 5 expected 5.

**Link items cleared (5).** group 2 wrong bindings 0x0065707E, 0x00654B36 and 0x00654B0A (W_nonrow_copy_pickany: their callers bound 0x0064F885's local-model pick-any copies); 0x0064F885 now references the PDB spellings and emits no copy of them.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 0064a3ed split_fixable -> agree_pdb; 00654b0a split_fixable -> agree_pdb; 00654b36 split_fixable -> agree_pdb; 0065707e split_fixable -> agree_pdb; 0064a450 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NPlayerGui::CDrawQuestInfo::AddBarHealth moves onto the shared quest-info header, so it binds the PDB counted-pointer instances, 5 rows, 5 tracker moves (LF6 kit LF6_BARHEALTH_1)`
- Body: `Link-first group 2: AddBarHealth 0x0064F885 was written on local models, so it emitted its own pick-any copies of the counted-pointer ctor 0x0065707E, the converting copy 0x00654B36 and the destructor 0x00654B0A under made-up spellings. It now compiles on the shared engine/NPlayerGui_CDrawQuestInfo.h (guarded declaration opt-in for AddBarHealth and the thing-bar constructor) and references the Ego_r/FableWin spellings AddBar 0x0064F7FC uses. Built at 629f7aab57: 5 moves expected (split_fixable -> agree_pdb, split_unknown -> split_fixable).`
