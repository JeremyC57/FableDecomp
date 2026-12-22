# GETDEF_CBRAINDEF

## Name
- 0079bd80 CDefinitionManager::GetDef<CBrainDef>(long, CDefPointer<const CBrainDef>*) const: right and pick-any at HEAD (FableWin; the landed callers 008338d0 and 008bc1a0 bind it). No edit. SR8's recipe for the home only moves it to the shared body: leave it out.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 0079acc0: SR8's recipe. Its own strong GetSubDef, GetEffectFromString and GetDef<CBrainDef> bodies (the last one differs, 116 v 108 bytes) go, the shared bodies come. No call is respelt.
- 00833a70: SR8's recipe. Local models go, shared headers come; two calls respelt.
- 00833a10 (CThingAICreature::SuspendAI, both PDBs; joins the kit): strong -> pick-any with drafts/00833a10.cpp (body in engine/CThingAICreature.h behind the existing FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS, plus an address helper). Reason: the recipe of 00833a70 emits a pick-any copy of it, 91 bytes, equal to retail; landed 00834530 already emits one. The screen missed it because 00833a10 has no self_symbols line. Claim it.

## Settled: do not decide again
- 008338d0, 008bc1a0: IDENTICAL copies of the home, no edit.
- 00835560 keeps its wrong landed self in this kit. The binding of the std insert_unique spelling to 00835560 exists already (from 00834530). Right self for a later naming kit: std::_Rb_tree<void*, ...>::insert_unique (labels_naming_wave1, landed binding of 00834530).
- Keep the binding ?InsertUnique@CSuspenderSet@@...: 00833ba0 still uses it. The Erase one goes.
- 00833a70's recipe defines FABLE_RETAIL_CTHINGCREATUREBASE_ONCREATE, which no header reads: harmless, leave the line out.
- Fallback if the draft of 00833a10 does not grade: build 0079acc0 alone and leave 00833a70 and 00833a10 out.

## Read or inferred
- Read: recipe objects, HEAD objects, retail bytes, header lines. Inferred: that 00833a10 grades with the define set of 00834530 and 00833a70, whose copies have the retail bytes.

STATUS: READY TO TRY (compile drafts/00833a10.cpp; the two recipes graded)
