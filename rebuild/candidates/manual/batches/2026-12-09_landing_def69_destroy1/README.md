# Landing def69_destroy1 (2026-12-09): 0x00519F50 is std::_Destroy<CStaticMapGenerationVisibiilityInfo::CMapDesc>

Agent DEF69 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF69.md`, scope item 2), coordinator account A. Agent README: AGENT_README.md.

- 0x00519F50 `??1CRetailTree_erase004a9cb0@@QAE@XZ` (stand-in, held since NFB17 for want of a name) ->
  `??$_Destroy@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@Z`.
  Name: FableWin.pdb only (**one PDB**, used as proven per the 2026-11-30 rule; no descriptive line). Retail side: the row grades
  RELOCATION_MATCH PASS strict on the unchanged stlport/fable_containers.h, and the landed `__destroy_aux<CMapDesc*>` row 0x0051AC70 emits
  the same function as a pick-any copy that reads EQ at 0x00519F50.
- 0x0051AC70: self and bytes unchanged; its row-local `_Destroy` is now `__fastcall` (one word), which is what makes that copy EQ.
- No header, table, T3 or descriptive change. Catalog label fixed (relabel.tsv).
- The unchanged behaviour test of 0x00519F50 still models the old stand-in destructor (same bytes).
- Gates: in GATES.txt.
