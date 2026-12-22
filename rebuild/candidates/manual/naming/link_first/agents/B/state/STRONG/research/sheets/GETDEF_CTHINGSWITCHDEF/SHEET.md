# GETDEF_CTHINGSWITCHDEF

## Name
- 0083cfa0 CDefinitionManager::GetDef<CThingSwitchDef>(long, CDefPointer<const CThingSwitchDef>*) const: FableWin (one PDB); the landed caller 0083c1e0 binds it, and Ego_r's PeekDefinition returns that def type. The landed GetDef_0083cfa0 is a stand-in. Strong -> pick-any.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 0083cfa0: SR8's recipe: one explicit instantiation of the shared GetDef<T> body.
- 0083cc10: SR8's recipe: local models go. It respells the GetDef call and the string compare (00411570, both PDBs).
- 0083c1e0 (CThingSwitch::PeekDefinition; joins the kit; claim it): strong -> pick-any with drafts/0083c1e0.cpp: `inline` on the landed body plus an address helper. Reason: the recipe object of 0083cc10 holds a pick-any copy (76 bytes, body IDENTICAL), although the header comment of FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION_EXPANDED says "never emits a copy".

## Settled: do not decide again
- Same body, other type: 00737f80 00749ac0 0078b230 0079bd80 007cd760. They are told apart by the def type each caller uses. Do not touch them here.
- 0083cd70 calls 0083c1e0 by the right name: no edit.
- Fallback if the draft of 0083c1e0 does not grade: leave 0083cc10 out and land 0083cfa0 alone. Its old spelling is then still bound from 0083cc10 by the present binding line.

## Read or inferred
- Read: recipe objects, HEAD objects, retail bytes, header. Inferred: that `inline` and the helper leave the 76 bytes unchanged.

STATUS: READY TO TRY (compile drafts/0083c1e0.cpp; the two recipes graded)
