# MAP_CLEAR_CUTSCENE: std::map<CCharString, CCharString>::clear in five scripts

## Names
- 009aace0 ?clear@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEXXZ (right at HEAD). Sources: both PDB name sets, five landed binders. Self right.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 00d823a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MAP_CLEAR_CUTSCENE/src/00d823a0.cpp): the argument map derives from the shared std::map; its clear is declared as a member specialization, as landed 00d39330 line 45 does.
- 00e2a900 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MAP_CLEAR_CUTSCENE/src/00e2a900.cpp): the argument map derives from the shared std::map; its clear is declared as a member specialization, as landed 00d39330 line 45 does.
- 00e3e720 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MAP_CLEAR_CUTSCENE/src/00e3e720.cpp): the argument map derives from the shared std::map; its clear is declared as a member specialization, as landed 00d39330 line 45 does.
- 00ee2db0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MAP_CLEAR_CUTSCENE/src/00ee2db0.cpp): the argument map derives from the shared std::map; its clear is declared as a member specialization, as landed 00d39330 line 45 does.
- 00e80d60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MAP_CLEAR_CUTSCENE/src/00e80d60.cpp): the argument map derives from the shared std::map; its clear is declared as a member specialization, as landed 00d39330 line 45 does.

## Settled: do not decide again
- Deriving instead of a typedef leaves the bound names of RunCutsceneMacro / RunScriptedCutscene alone. Full typing of those calls is another fix (0x00CBFB7D).
- The member order and the 12-byte size do not change; no constructor or destructor of the owning script class is emitted in these rows.

## Read or inferred
- Read: sources, landed 00d39330.
- Inferred: that stlport/fable_map.h compiles after the row-local CCharString. If it does not, put the include above the row's own std declarations.

STATUS: READY TO TRY (compile 00ee2db0 and 00e80d60: they have row-local std names)
