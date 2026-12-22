# GETDEF_CHEROABILITYDEF
## Name
- 005f89f2 ??$GetDef@VCHeroAbilityDef@@@CDefinitionManager@@QBE_NABVCCharString@@JPAV...: FableWin.pdb 0x01EE02EF (one PDB, read); 008111f0 and 00811830 pass "HERO_ABILITY" (read). Twin 004858b7: other T, other class-name string.
## Rows to edit
- 005f89f2: sr/SR7/try/005f89f2.cpp (matched there), explicit instantiation, size mode, 101 bytes; strong -> pick-any.
- 008111f0, 00811830: sr/SR7/recipes/<addr>.cpp (RELOCATION_MATCH on the merged headers); their strong stand-ins (25 bytes) become IDENTICAL copies.
- 005eede2 (no recipe, no claim): it defines the right name with a wrong body (StandInSink, 40 bytes) and calls it. Rule 3 needs it equal in the same kit. Edit: drop the local CCharString, CDefPointeeBase, CDefPointer, CHeroAbilityDef, CDefinitionManager and CGameDefinitionManager; take the define set of sr/SR7/try/005f89f2.cpp (it has PASS22_GETDEF_INDEX_BODY and SETDYNAMICCAST_REREAD, with both optimize pragmas ABOVE the includes, as this size-mode row needs), plus FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED, FABLE_RETAIL_CGAMEDEFINITIONMANAGER, engine/CHeroAbilityDef.h and engine/CGameDefinitionManager.h. Do not use the ..._CHEROABILITYDEF_SIZE_BODY opt-in of the two callers: it is for rows with no pragma. Keep the leaf text.
- 005eede2 also has a stand-in body of GetMiscThingsDef 005ee3b3 in the same form. Make it a declaration if the leaf still matches, else leave it as it is at HEAD.
## Settled
- If 005eede2 does not match in one round, do not land the group: with the wrong copy reached the gate stops, and the callers need the new name.
- Other binders are right. No other sheet touches these rows.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile 005eede2 on the shared headers; the other three match)
