# LF5_QCARD_1: CTCQuestCard::IsVignette defines its PDB name instead of a made-up CTCShotDefinitionBase view

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_QCARD_1.tsv`, `logs/edits.patch`). Built at 2e153af82a. Gated at 2e153af82a: `KIT_LF5_QCARD_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007022E0 `?IsVignette@CTCQuestCard@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ`).

**Headers.** None changed (engine/CTCQuestCard.h already declares IsVignette under its FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE opt-in; the row uses it with the sibling 0x007022F0 row's defines).

**Row.** 0x007022E0 `mov eax,[ecx+0xc] ; mov al,[eax+0x59] ; ret` = `return PDef->IsVignette;` (PDef +0x0C, CQuestCardDef::IsVignette +0x59), MATCH, on engine/CTCQuestCard.h instead of the old local CTCShotDefinitionBase / CTarget model.
**Callers.** Seven landed rows already bind ?IsVignette@CTCQuestCard@@QBE_NXZ to 0x007022E0 (0x004B0F10, 0x004B1110, 0x004B1270, 0x004B1340, 0x005FF190, 0x008968C0, 0x00896A30); today nothing defines it.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).
**Left for the bindings lane.** 0x00702280 (defines ?CTCQuestCard_IsCore@@YI_NPAVCTCQuestCard@@@Z while eight rows call ?IsCore@CTCQuestCard@@QBE_NXZ there) and 0x007022A0 (?IsCore_2@@YI_NPAUQCard@@@Z; Ego_r / FableWin ?IsExclusive@CTCQuestCard@@QBE_NXZ by order) are not collisions and stay out of this kit.

**Link items cleared (1).** group-1 collision: 0x007022E0 stops defining `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ` (two definers, 0x007022E0 and 0x00810F00, the latter respelled by LF5_HITEV_1) and defines its PDB spelling, which seven landed callers already reference (group-3 unresolved cleared as a side effect).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007022e0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCQuestCard::IsVignette defines its PDB name instead of a made-up CTCShotDefinitionBase view, 1 rows, 1 tracker moves (LF3 kit LF5_QCARD_1)`
- Body: `CTCQuestCard::IsVignette at 0x007022E0 takes its PDB name on the shared CTCQuestCard header and leaves a made-up CTCShotDefinitionBase spelling; seven landed callers now resolve. Built at 2e153af82a: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
