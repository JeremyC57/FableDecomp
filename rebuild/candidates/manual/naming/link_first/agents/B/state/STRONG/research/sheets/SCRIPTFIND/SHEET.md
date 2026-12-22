# SCRIPTFIND

## Names
- 008ab5d0 std::__find<CScriptThing*, CScriptThing>: right at HEAD, no edit.
- 008a80f0 CGameScriptInterface::GetFollowingEntityList(const CScriptThing&, std::vector<CScriptThing>&) const, ?GetFollowingEntityList@CGameScriptInterface@@UBE_NABVCScriptThing@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z. Sources: the PDB name in the Leaf line at HEAD (Ego_r / FableWin); slot of the script interface table.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 008a80f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SCRIPTFIND/src/008a80f0.cpp): use the draft in src/. Against SR4's recipe: the row-local CScriptThingRef is gone, the parameter is const CScriptThing& of engine/CScriptThing.h, and leader.GetThing() is leader.GetPThing() (virtual slot 11, +0x2C, 0x004AAA60). Nothing else changed.

## Headers
- FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL is landed (B_STRONG_HDR_1). No header edit.

## Settled: do not decide again
- The row keeps its row-local CThing, CThingVector and one-slot CGameScriptInterface: it has them at HEAD (BUILD_NOTES, SR10 ruling narrowed). List them in the README. engine/CGameScriptInterface.h exists; moving to it is not needed for this kit.
- No landed row binds 008a80f0, so only its own self changes.

## Read or inferred
- Read: HEAD source, recipe, slot table in engine/CScriptThing.h.
- SR4's recipe graded RELOCATION_MATCH, but its object defines the function under the old parameter type. Inferred: that the draft matches (same virtual slot, same call).

STATUS: READY TO TRY (compile 008a80f0 from src/)
