# UNIT_00657ba0

## Names
- 00657ba0 CDrawAbilityButtonsPC::GetExpressionPositionMapping(std::vector<long>&), 00657d90 DrawExpressionList(...): both PDBs, right at HEAD. Only the callee's name inside 00657d90 changes (HEAD: GetExpressionSlotOffsets).

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00657ba0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00657ba0/src/00657ba0.cpp): owner of the unit: use the draft (both functions).
- 00657d90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00657ba0/src/00657d90.cpp): thin row, use the draft.

## Headers
- No header edit: FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_DECL is landed (B_STRONG_HDR_1).

## Settled: do not decide again
- Option S unit: Ego_r has the two functions 0x80 apart (00699DD0, 00699E50) and 00657d90's code needs the callee's body visible (its vector does not escape).
- The hand-off had two texts. The draft is the caller's (GETPLAYER_DECL): it is the one that was graded with 0 differing copies. SR6's owner text still had ..._GETPLAYER_CALLED; do not use it.

## Read or inferred
- Read: both texts, HEAD sources, PDB lists. DrawExpressionList graded RELOCATION_MATCH from this text, 0 differing copies (1 at HEAD). GetExpressionPositionMapping inside the same object has the 209 retail bytes of 00657ba0 (read from the object, relocated fields left out). SR6 graded the owner from its own text. The file split into owner and thin row is new.

STATUS: READY (owner and thin file are in src/)
