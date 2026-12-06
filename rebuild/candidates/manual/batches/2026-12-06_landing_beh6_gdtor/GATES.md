# runs/gdtor -- gates (agent BEH6)

| gate | HEAD | new |
|---|---|---|
| vland non-strict | RM PASS both; WARN SHARED_HEADER_AVAILABLE x2, RELOC_NAME (Dtor stand-in), STANDIN_LEAF | RM PASS both; WARN STANDIN_LEAF x2 (Talk 0 -> 1, Throw 1 -> 1; the catalog underscore form, cleared by relabel.tsv per standin_leaf.py) |
| vland strict | HEADER_POLICY both | RELOCATION_MATCH PASS both |
| leafcmp | - | raw EQUAL 43/43, 30/30; relocation offsets SAME; .drectve EQUAL; Throw: `?Dtor@..` stand-in -> ??1CCreatureActionBase@@UAE@XZ |
| pk_all --leaf | 0 NEQ | 0 NEQ; gained copies all EQ at their table addresses or NOADDR (leafref n, reach n) |
| xcheck | - | ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase 0x00693EF0 (PDB, bound); operator delete 0x00BFE9BC (landed CRT) |
| vftable slots | - | 68 / 70 equal to retail, 2 unmapped (??_E alias, unlanded PerformAction) |
| tracker dry run | 0062e0b0 / 0062d920 rtti_identified | exactly the 2 EXPECTED_MOVES (-> agree_pdb), 0 other moves (shadow includes the relabel) |
| land_check pre | - | PASS (screen, holds, results, stale, HEAD graded + pk) |
