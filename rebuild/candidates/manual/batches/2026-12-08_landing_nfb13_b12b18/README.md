# Landing nfb13_b12b18 (2026-12-08): account B's run 18 requests (0x0069E2E0 getters opt-in, 0x00A577B0 ContainedBy)

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A. Agent README: AGENT_README.md.
Serves account B's B12B run 18 requests (COORDINATION_LOG 2026-12-08).

## Rows (2 respelt / ported, 0 held)
- **0x0069E2E0:** the local getter lines are dropped and FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE (B's probe form) is defined instead.
  RELOCATION_MATCH non-strict and strict. This closes R-NFB12-2.
- **0x00A577B0:** the self is respelt from the made-up X_00a577b0 IntersectsWith to `?ContainedBy@C2DLineF@@QBE_NABVC2DBoxF@@@Z` (Ego_r +
  FableWin).
  - The row is ported onto engine/C2DVector.h / C2DBoxF.h / C2DLineF.h and calls OnLeft 0x00A56FF0 by its PDB spelling,
    `?OnLeft@C2DLineF@@QBE_NABVC2DVector@@@Z` (Ego_r 0x00BAED90 + FableWin).
  - Strict goes from HEADER_POLICY to MATCH.

## Header (one add-only opt-in)
- engine/C2DLineF.h: FABLE_RETAIL_C2DLINEF_FLOAT_CTOR declares the inline `??0C2DLineF@@QAE@MMMM@Z` (FableWin only: one PDB, used as proven).
- The header has no static asserts. The coordinator's ppid: 109 includers, 0 differ (logs/ppid.txt).

## Landing
- Lander: 2 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 2 expected moves (0x00A56FF0 and 0x00A577B0, split_fixable -> agree_pdb).
- reloc_bindings: 1 delete, the `?OnLeft@C2DLineF@X_00a577b0` stand-in. No add: B's run 18 line `?OnLeft@C2DLineF@@QBE_NABVC2DVector@@@Z 00a56ff0 00a57030`
  already binds it.
- Witness: 0 of 2 rows miss a pair, control 1 of 1.
- pk:
  - one RN564-2 debt line, identical in HEAD's 0x0069E2E0 object: the strong CStringAndCage ctor 0x0069DE30.
  - four gained NOADDR copies in 0x00A577B0, none leaf-referenced or reachable (R524-1, may land).
  - logs/UNEXPECTED.txt.
- Derived slot adds:
  - 2 applied (DERIVED_applied.tsv): GetModeType 0x0069DEA0 and CStringAndCageBase::Update 0x008728C0.
  - 1 skipped (DERIVED_skipped.tsv): the `??_E` line on 0x0069E6B0, whose self is another spelling.

## Debt and held (agent)
- D-NFB13-3: 0x00A577B0 keeps a strong OnLeft copy (R3, as B's 0x00A57030). The copy is EQ to retail.
- H-NFB13-1: 0x0143BDB0 g_OpenAL is not done here. It needs a 27-row family port off CAudioContext, and neither spelling is in a PDB set.
