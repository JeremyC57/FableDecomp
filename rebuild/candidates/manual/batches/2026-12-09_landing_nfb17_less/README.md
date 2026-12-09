# Landing nfb17_less (2026-12-09): 0x00AD9120 moves onto stlport/fable_map.h (F-NFB16-3)

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`), coordinator account A. Agent README: AGENT_README.md.

- Binder only, self unchanged: the row's local STLport model (`class less`) is replaced by stlport/fable_map.h with the existing opt-in
  FABLE_RETAIL_STLP_SET. It now calls the canonical U?$less insert_unique at 0x00512DA0 (and emits the U?$less _M_erase self of 0x004A9CB0).
- Table: the one-off V?$less insert_unique line (00512da0, witness 00ad9120) is deleted. The agent's TABLE_CHANGES also added the canonical
  U?$less line, which reloc_bindings already has (witness 0x00514230); the lander refused that duplicate, so the coordinator reverted the first
  attempt and re-landed with the delete only.
- Gates: pre PASS; lander 1 landed; multi-target 21 -> 21; tracker 0 moves; pk 0 NEQ; witness 0 missing pairs; post PASS.
