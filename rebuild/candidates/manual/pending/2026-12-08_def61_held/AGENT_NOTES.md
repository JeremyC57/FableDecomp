# Agent DEF61 (2026-12-08): hand-back notes

Brief: `pending/2026-12-06_alloc_factories/BRIEF_DEF61.md`. Worktree `$W = $S/w23/wt_T1B2` (read only). All runs gated against it.
Every orig/ source equals the main checkout.

## Runs (land in this order; they share no address, table line or header)
| run | rows | header change | tracker moves |
|---|---|---|---|
| fill (F60-4) | 14 respelt in 4 chains: 0x0098C120 / 0x0098D000 / 0x0098CDE0 (const CVertexShaderConstantLayout*), 0x00A5DB30 / 0x00A5E3B0 / 0x00A5E1B0 (CShaderBase*), 0x00BED0F0 / 0x00BEDEC0 / 0x00BEDBF0 (const CTexture*), 0x00AE4FC0 / 0x00AE6F90 / 0x00AE4FE0 / 0x00AE7830 / 0x00AE4DE0 (C3DClothRenderVertex) | none | 12 |
| iter (def58 rest) | 2 respelt: 0x0042A8BD std::__distance, 0x0042B44A std::distance (map<CComponent*, CComponent*> iterator) | none | 2 |
| invdef (D60-5) | none (header only) | engine/CInventoryDef.h: new add-only opt-in FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS | none |
| oncreate (D60-6) | 1 port: 0x00582944 CTCInventory::OnCreate onto the shared headers (self unchanged) | none | 1 |
| iterp (F61-4) | 2 source refreshes of the landed iter rows (size pragma below the include): the ??9_Rb_tree_base_iterator copy turns EQ at 0x0041C830; retires the 2 def61_iter T3 debt lines (T3_PULL.tsv) | none | 0 |

runs/EXPECTED_MOVES_ALL.tsv lists the 15 moves. Each run's README has its evidence and gate table.

## Held (HELD.tsv)
- fill: 0x0085D6C0 (CThingMapCell chain; needs the shared STLport vector, H61-1), 0x00C13A80 / 0x00C13AA0 (libpk).
- iter: the 11 iterator selves (nothing in the image references them); 0x004753B1 + 0x0047536C (only a __forceinline __distance gives the body:
  H61-2); D55-1 (ruling RN61-1).

## Other files
- RULINGS_NEEDED.tsv: RN61-1 (D55-1, a single-TU multi-row object form).
- HEADER_REQUESTS.tsv: H61-1, H61-2 (stlport/fable_containers.h, for NFB16).
- DEBT.tsv: D61-1 (the resize stand-ins and their InsertN bindings), D61-2. FLAGS.tsv: F61-1 .. F61-4.
- NAME_FIXES / DESCRIPTIVE_NAMES / R522_7 / FOLD_LIST_ADDS: none.

## Notes for the lander
- fill, iter and invdef were landed by the coordinator (batches 2026-12-08_landing_def61_{fill,iter,invdef}); oncreate is being landed.
  runs/iterp (F61-4) refreshes the two landed iter rows (orig/ = main checkout). Its land_check stale stage says orig differs from git HEAD
  although orig/ equals the main working tree (this agent runs no git): check the main checkout. followup/iter_pragma/ is superseded by runs/iterp.
  The landed 0x005B1AFD has the same pragma issue (F61-3).
- oncreate pk: HEAD's strong 27-byte stand-in GetSubDef<CCreatureDef> (NEQ at 0x00485815) is replaced by the shared template's pick-any
  copy, which is EQ.
- D60-6's premise did not hold. A null-testing CDefPointer destructor gives retail's untested `dec [edi+4] ; jne` once the pointer has been
  dereferenced (runs/oncreate/probe/pA_generic_dtor.cpp, EQ). Worth a GOTCHAS line.
