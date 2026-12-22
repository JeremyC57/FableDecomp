# GETDEF_CPLAYERGUIDEF

## Name
- 004858b7 CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, long, CDefPointer<const CPlayerGuiDef>*) const: FableWin 01ac024f (one PDB); the only caller 0047d5a3 passes "PLAYER_GUI" and returns a const CPlayerGuiDef&. The landed GetDef_004858b7 is a stand-in. Strong -> pick-any.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 004858b7: recipes/004858b7.cpp in this folder (SR7's graded home source): one explicit instantiation of the shared body. Keep the landed header comment.
- 0047d5a3: SR7's recipe: local models and the stand-in GetDef body go.

## Settled: do not decide again
- Both rows land together: the caller's recipe holds a pick-any copy of the home (this was the screen's only objection).
- 005f89f2 is the same template for CHeroAbilityDef; its callers pass "HERO_ABILITY". Not in this kit.
- No reloc_bindings line exists for the old caller spelling, so none goes.

## Read or inferred
- All read (SR7 objects and logs, HEAD objects, retail bytes, header switches, PDB list).

STATUS: READY
