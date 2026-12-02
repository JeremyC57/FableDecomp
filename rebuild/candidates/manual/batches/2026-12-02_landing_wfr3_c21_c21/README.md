# wfr3 landing (2026-12-02): closure pool C21, 2 binder rows, 2 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C21/` (29 units: 2 ported, 10 header_lane, 17 held; VERDICTS one reason each). Coordinator note in COORDINATOR_RULING.md there.

## Rows

- 0x009AD410 `CDefinitionManager::GetDefGlobalIndexFromName` (u7): the row-local `CSymbolMap::Lookup(name, long*)` stand-in is replaced by engine/CSymbolMap.h (FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS); the call binds the PDB `?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z`. Leaf RAW_EQUAL 141/141.
- 0x0093C420 `CAIStateGroup_StealthSeekEnemy::Cleanup` (u19): the row-local `CTCStealthState::SetState` stand-in for the emote-icon component is replaced by engine/CTCEmoteIcon.h; the call binds the PDB `?SetEmoteIcon@CTCEmoteIcon@@QAEXW4EEmotePriority@1@JMME@Z`. Leaf RAW_EQUAL 184/184.

Gates: lander 2 landed; tracker exactly the 2 expected moves; pk 0 NEQ; witness 2 of 2, control 1 of 1. Purity genuine.

## Moves

split_fixable -> agree_pdb: 0x009E5170 `CSymbolMap::FindSymbol`, 0x0071AAB0 `CTCEmoteIcon::SetEmoteIcon`. agree_pdb is now 32,997. T3 nf303 line 714 closed.

## Notes

- 0x009AD410 keeps the row-local `CSymbolMapPointer` text `CSymbolMap* Object` unchanged; its pointee is now the header class. That is the callee-class port (precedent C06), not an owner retype.
- Both rows keep HEAD's row-local CDefinitionManager / CAIBrain / CAIStateGroupBase / CAIStateGroup_StealthSeekEnemy models unchanged (DEBT C21-D2); HEAD mock tests (C21-D1).
- u4 (0x00F37390 / 0x00B27EE0, CSurface) graded RELOCATION_MATCH but was withdrawn by the porter: each retypes a row-local owner member while an engine header serves the owner (C21-F11 / F12).
