# BEH round four: 20 level-script Alloc factories (2026-12-06, Account A)

BEH b9 / b10 / b11: 20 `NScript::C*Script::Alloc` rows, all RELOCATION_MATCH strict with tests passing, in the AUTH30 R2 form (Alloc
and ctor declared in the class header's opt-in, Alloc defined in the class, an anonymous-namespace `GetScriptAlloc` helper takes its
address).

- **Form evidence (`SCRIPT_ALLOC_FORM.tsv`):** FableWin marks every level-script `<C>::Alloc` inline, in its class's `.hpp`; Ego_d's
  line agrees for every class; the control CScriptInfoManager::RegisterScripts is not inline. So the in-class form is retail's.
  The 70 landed level-script Alloc rows that define Alloc out of line would move to this form by the same evidence: open (not done here).
- **Headers:** 20 script headers, add-only (`_ALLOC_DECLS` blocks + pinned asserts), unchanged since the agent's base; hdrcheck2 cannot
  compile most script headers alone, so the agent's HEADER_DIFFCHECK and the coordinator's line diff were used.
- **Includers:** 175 landed rows regrade MATCH 55 / RELOCATION_MATCH 120, all PASS.
- **Object check:** leaf in a PDB set, externals only `operator new` + the PDB ctor, 4 sections; all 20 ctor rows were compiled and each
  defines exactly the referenced spelling. bindings_multi_check unchanged.

## Not landed from BEH round four
- `runs/basectors` (38 rows): the CModeStandBase 0x00861E00 half matches the nf314 unit; the CModeBase 0x0073EAC0 half nests a local
  `class CTCCreatureModeManager` in 16 rows, where T3 nf298 asks for a port onto engine/CTCCreatureModeManager.h (nesting can change
  RTTI / vtable names). Back to the agent: port that half.
- `runs/modeunits` (33 rows): waits on basectors. u3 0x00848730 stays held (RN-W2B-1: leaf-referenced reachable NEQ GetSubDef copy,
  held even when HEAD has it), and the CarryingGoodsStand unit 0x0073FCE0 with it.
