# Landing nfb12_fillnav1 (2026-12-08): four of the eleven `fill_ENavigatorType` rows (def61, F60-4)

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`), coordinator account A. Agent README: AGENT_README.md; the triage of all 11
is in AGENT_TRIAGE.tsv.

## Rows (12, as four chains)
Each chain is a fill, its `_M_fill_insert` caller and that caller's `_M_insert_overflow`. The made-up placeholder element becomes the Ego_r vector type:

| fill | _M_fill_insert | _M_insert_overflow | element |
|---|---|---|---|
| 0x009D1C10 | 0x009D3300 | 0x009D2C10 | CBankFileEntryUpdateData* |
| 0x00A7D010 | 0x00A81890 | 0x00A80AA0 | CANavQuadTreeNode* |
| 0x00B955F0 | 0x00B97250 | 0x00B96C60 | CEngineSceneGridCell* |
| 0x00B283B0 | 0x00B29560 | 0x00B291A0 | CSurface* |

Evidence for each type:
- Ego_r has the vector type.
- FableWin has the fill instance. CSurface's fill takes the STLport template spelling, as the landed 0x0050E500 does.
- The caller binder already binds the `_M_fill_insert` by that type.

Fold check, both ways: each fill has exactly 2 call sites, both inside its own `_M_fill_insert`. Retail has no ICF here, and no spelling collides
with another address.

## Grades, tables, gates
- **Grades:** 4 MATCH + 8 RELOCATION_MATCH, both strict and non-strict. At HEAD, strict was LEAF_MISMATCH on the 8 vector rows.
- **Headers:** none changed.
- **reloc_bindings:** 8 deletes and 8 adds, each witnessed in the run. relabel.tsv makes the 4 fills `std::fill`.
- **Gates:** pre PASS; lander 12 landed / 0 held; tracker exactly the 11 expected moves (agree_pdb 34,275, agree_std 5,576); pk_all OK; re-witness 8 / 8;
  post PASS.

## Open
- **D-NFB12-1:** 0x00B97250 is still bound as the stand-in `InsertN@CRetailVector_00b97a80` by binder 0x00B97A80. That binder needs a port.
- **The other seven fills (AGENT_TRIAGE.tsv):**
  - 0x0085D6C0: needs CThingMapCell modelled first.
  - 0x0098C120, 0x00A5DB30, 0x00BED0F0, 0x00AE4FC0: element type not yet identified.
  - 0x00C13A80, 0x00C13AA0: libpk.
