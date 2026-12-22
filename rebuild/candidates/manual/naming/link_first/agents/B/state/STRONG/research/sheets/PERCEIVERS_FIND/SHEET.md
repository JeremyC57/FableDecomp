# PERCEIVERS_FIND
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names
- 00655cdc `std::find<std::list<CIntelligentPointer<const CThing> >::iterator, CThing*>`: STLport _algobase.h form; landed 0064a2db binds it. Descriptive line, basis `one-source:caller-binding`.
- 0064639c `NPlayerGui::CDrawPerceivers::RemovePerceivingThing(CThing&)`: Ego_r and FableWin; landed 00437900 already binds it.

## Rows to edit (3)
- 00655cdc: sr/SR7/try/00655cdc.cpp (explicit instantiation of the shared STLport body; strong -> pick-any).
- 0064639c: recipe sr/SR7/recipes/0064639c.cpp. Drop the line `#define FABLE_RETAIL_STLP_LIST_ERASE_DECL`: no header reads it (read). Keep `#pragma optimize("s", on)` after the includes.
- 0064a2db AddPerceivingThing (claim), by hand. It compiles its own std::list model and find body under `/O1 /Oy-`; its copy of 00655cdc is 53 bytes against 40 and its own code calls it, so the home cannot go pick-any while it stands (screen). Replace everything above the function by the define, include and pragma block of recipe 0064639c (incl. FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER and engine/NPlayerGui_CDrawPerceivers.h, which declares the method and `Things`). Function body as landed. Calls that must stay: 00655cdc, 0056c860 (CIntelligentPointer constructor), 0065617d (list::push_back, out of line), 00a01c10. push_back needs an opt-in that only declares it or keeps it out of line.
  First try without `/O1 /Oy-`, with the size pragma after the headers, as 0064639c; if the row moves, restore the flag.

## Settled
- 0064639c's copy of 00655cdc: IDENTICAL to the SR7 home object (read). 0064a2db's new copy must be IDENTICAL as well; that is the condition for the home change.
- No other landed row defines or binds the home.
- If 0064a2db cannot be made equal: land nothing of this group (home strong means 0064639c's copy stops at 6b).
- 0065617d keeps a wrong self (ListWrapper_0065617d); group ENEMYLIST (B_STRONG_5's left list) respells it. No order needed.

STATUS: READY TO TRY (compile 0064a2db; its copy of 00655cdc decides)
