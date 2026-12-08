# 0x00D6D080 NScript::CQ_HangingTreeEvilScript::Introduction -- matched, held by the coordinator (2026-12-08)

B12A run 4: RELOCATION_MATCH + test PASS (strict, clean vland) through the FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 opt-in, with an add-only
`FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION` declaration in engine/CQ_HangingTreeEvilScript.h (lane: $S/w22/b1208/00d6d080/).
Held because the PASS31 device makes VC7.1 emit a select-any COMDAT of
`?resize@?$vector@VCScriptGameResourceObjectScriptedThingBase@@...@@QAEXI@Z`, and the landed owner 0x00CD3DA4
(stdvectorCScriptGameResourceObjectScriptedThingBase_resize_00cd3da4.cpp) defines that instance as a strong explicit specialisation of a
local vector model. Linked together that is LNK2005 (GOTCHAS nf135), and the bodies differ (retail 0x29-byte frame-pointer form).
Unblock (nf135 remedy): re-author the owner 0x00CD3DA4 on the shared STLport body so its copy is pick-any (and grades against retail),
then land this row. When the merged header lands, add the Introduction block on top of the current header (T1B1 added
FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND there; the agent's overlay predates it).
