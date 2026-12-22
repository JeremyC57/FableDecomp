# troll

## Names (both right at HEAD, both pick-any at HEAD; no edit of the homes)
- 008c78f0 CDefClassBase::GetSubDef<CTrollBattleDef>: Ego_r + FableWin.
- 008c79b0 CDefClassBase::GetSubDef<CAreaOfEffectAttackDef>: Ego_r + FableWin.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 008c6b20, 008c6ce0, 008c74f0, 0094d680: take SR9's recipes as they are. Local models go, shared headers come; the GetSubDef copies become the shared pick-any body. 008c6b20 also respells four driver calls (007fd3d0, 007fd4b0, 0080c460, 0080cbf0) to the landed selves of those rows (both PDBs).
- 008c7bb0 (CCreatureAction_RockTrollShakeAndExplode constructor; FableWin name; joins the kit): strong -> pick-any with drafts/008c7bb0.cpp. Reason: the recipe of 008c74f0 has this constructor in the class, so its object holds a pick-any copy, while the landed 008c7bb0 is a strong definition. The screen missed it because 008c7bb0 has no self_symbols line. Claim it.
- 008c7d30: no edit. It is a thin row that includes 008c74f0; regrade it.

## Settled: do not decide again
- 008c64f0, 008c7280, 0094dd90, 0094e7b0 (008c78f0) and 0094d780 (008c79b0) already hold IDENTICAL pick-any copies; no edit.
- Keep the binding ?CreateObstruction@@... : 008f5220 still uses it. The other old spellings go (tables.tsv).
- The binding ?GetTrollBattle@CDefLookup... : tables.tsv says whether a user is left. 008c7d30 uses it only through the include, so it goes with 008c74f0.
- Fallback if the draft of 008c7bb0 does not grade MATCH: leave 008c7bb0 alone and leave 008c74f0 out of the kit. The other three rows do not depend on it.
- compare.tsv homes marked "not compiled yet" need their HEAD object first; all copies have the retail bytes already.

## Read or inferred
- Read: recipe objects, HEAD objects, retail bytes, both PDB lists. Inferred: that the helper with inline_depth(0) keeps an exact copy of the constructor (landed 0041c780 does the same for another constructor).

STATUS: READY TO TRY (compile drafts/008c7bb0.cpp; the four recipes graded)
