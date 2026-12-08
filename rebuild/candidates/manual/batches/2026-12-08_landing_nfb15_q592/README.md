# Landing nfb15_q592 (2026-12-08): the Q59-2 port (0x00616580 find<long>, 0x0075D8B0 onto set<long>)

Agent NFB15 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB15.md`), coordinator account A. Agent README: AGENT_README.md.
Account B was waiting on this (COORDINATION_LOG). Q59-2 itself had been moot since NFB1: the table has find@J only at 0x00616580 and find@K only at
0x00B2EB20.

## Rows (4 respelt / ported, 0 held)
- **0x00616580:** self -> STLport `_Rb_tree<long,...>::find<long>` const. It is an explicit instantiation on stlport/fable_map.h, like 0x00B2EB20.
  MATCH non-strict and strict.
- **0x0075D8B0:** self -> `?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z` (Ego_r + FableWin: const, const CThing&).
  Ported onto the header's set<long> ValidAnimList at +0xC0. RELOCATION_MATCH non-strict and strict.
- **0x0075C4F0:** self -> `?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ` (Ego_r + FableWin). The const respell forced it.
  - Its wrong descriptive_names line is removed (DESCRIPTIVE_REMOVES.tsv).
  - RELOCATION_MATCH non-strict and strict.
- **0x0085AFD0:** binder only (it passes *Thing). Strict stays HEADER_POLICY as at HEAD, so it lands non-strict (R-NFB11-3).

## Headers (two add-only opt-ins)
- engine/CTCCameraPointScriptedSpline.h FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST:
  - the set<long> member at +0xC0, with a pinned offsetof assert;
  - the const member declaration;
  - includes stlport/fable_map.h under the macro.
- engine/CTCCameraPointGeneralCase.h FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE: declaration only.
- Coordinator's ppid with HEAD's headers as overlay: 41 and 7 includers, 0 differ. pin_asserts: nothing moved.

## Landing
- The first pre held both rows because the coordinator's own NFB15 claim line named them. That claim is now released (the q592 part is handed
  back; the do-while probe is evidence only). Rerun: PASS.
- Lander: 4 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 3 expected moves.
- reloc_bindings: 3 deletes (the `?find@CAnimSet@@` slip line, the CTCCameraPointScriptedSpline IsCombatSpline stand-in, the QBE pointer binding) and
  2 adds. No find<long> add: B's 0x005FE840 line already holds that pair.
- pk: no NEQ. Witness: 0 of 4 rows miss a pair, control 3 of 3.
- B's 0x005FE840 and 0x006D1250 regraded clean with the after tables (agent evidence).
