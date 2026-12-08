# Landing def61_fill (2026-12-08): four `fill_ENavigatorType` chains get their element types (F60-4)

Agent DEF61 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF61.md`, queue `PRIORITY def61`), coordinator account A. Agent README: AGENT_README.md.

## Rows (14 respelt / ported, 0 held by the lander)
- Four chains in the `batches/2026-12-08_landing_nfb12_fillnav1` form: the fill, its `_M_fill_insert` caller and that caller's placeholder-spelt helpers.
  - 0x0098C120 (+ 0x0098D000, 0x0098CDE0): `const CVertexShaderConstantLayout*`.
  - 0x00A5DB30 (+ 0x00A5E3B0, 0x00A5E1B0): `CShaderBase*` (FableWin has the fill instance).
  - 0x00BED0F0 (+ 0x00BEDEC0, 0x00BEDBF0): `const CTexture*`.
  - 0x00AE4FC0 (+ 0x00AE6F90, 0x00AE4FE0, 0x00AE7830, 0x00AE4DE0): `C3DClothRenderVertex` by value, on engine/C3DClothRenderVertex.h (FableWin has
    the fill instance).
- Grades: 6 MATCH + 8 RELOCATION_MATCH, strict and non-strict, tests PASS. No header, flag or catalog change.

## Landing
- Lander: 14 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 12 expected moves (EXPECTED_MOVES.tsv).
- reloc_bindings: TABLE_CHANGES.tsv, 11 deletes (the `CUnprovenElement_0098cde0` / `_00a5e1b0` / `_00bedbf0` / `CUnprovenEnum4_00ae4fe0` placeholder
  spellings) and 11 adds (the same targets and witnesses, real spellings). None is B's.
- pk: 0 leaf-referenced NEQ, 0 debt lines. Witness: 0 of 14 rows miss a pair, control 11 of 11. No derived slot lines.

## Held (agent; queued under `PRIORITY def61`)
- 0x0085D6C0 (H61-1): element `NThingMap::CThingMapCell`. It needs a port onto the shared STLport vector (stlport/* is NFB16's this round).
- 0x00C13A80 / 0x00C13AA0: libpk `_Insert_n` chains; element types not identified.
- DEBT D61-1: 0x0098D000 / 0x00A5E3B0 / 0x00BEDEC0 keep only the stand-in `?InsertN@CRetailVector_<addr>@@` bindings of their resize rows
  (D-NFB12-1's shape).
