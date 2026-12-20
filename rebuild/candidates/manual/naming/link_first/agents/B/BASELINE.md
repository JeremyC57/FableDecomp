# Grade baseline before account B's kits land (2026-12-20)

Census at c6de225b61 (FINAL_OK, $S/census/out/census/_summary.json): RELOCATION_MATCH 46,267; MATCH 12,187; LIBRARY_MATCH 351;
LIBRARY_UNPROVEN_LANE 105; EXC 42; DIFFER 1 (0x007E2A60, known). After each batch of B kits lands, A runs a census refresh: the
RELOCATION_MATCH / MATCH / LIBRARY counts must not drop and DIFFER must stay 1, and A posts the result in the coordination log.
