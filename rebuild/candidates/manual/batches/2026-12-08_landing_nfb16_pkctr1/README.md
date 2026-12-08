# Landing nfb16_pkctr1 (2026-12-08): the virtual PKCTRRedblackTree destructor 0x00C19250 and its deleting destructor 0x00C19660 (R-NFB13-1)

Agent NFB16 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB16.md`, queue `PRIORITY nfb16`), coordinator account A. Agent README: AGENT_README.md.

## Gates before the port (brief scope 2)
- Gates 1-2: the 15 slots of retail vtable 0x012B2F0C match libpk/PKCTRRedblackTree.h through its base (evidence/VTABLE.tsv).
- Gate 3: evidence/CENSUS.tsv lists 56 rows and accounts for all 69 retail call sites into 0x00C19250. 46 QAE binders on local models are left for
  the pkctr2+ sub-runs.

## Rows (4)
- 0x00C19250 -> `??1PKCTRRedblackTree@@UAE@XZ` (virtual: slot 14 of 0x012B2F0C is the scalar deleting destructor 0x00C19660). It is ported onto
  libpk/PKCTRRedblackTree.h + engine/CString.h. Its EH funclets 0x012120AC / 0x012120B4 follow it.
- 0x00C19660 -> `??_GPKCTRRedblackTree@@UAEPAXI@Z`. It was the free stand-in `CLandscapeBackgroundPatch_vector_deleting_destructor`. The row includes
  the self TU.
- All 4 strict RELOCATION_MATCH; HEAD strict was HEADER_POLICY on 2.
- Names: no PDB set names libpk classes. Both are best-evidence names (the file string `.\PKCTRRedblackTree.cpp` plus the libpk header), with
  descriptive_names lines (DESCRIPTIVE_NAMES.tsv).

## Header and catalog
- libpk/PKCTRList.h gets the add-only opt-in `FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE` (retail inlines the interface destructor). Coordinator ppid:
  169 files at depth 7, 0 differ (logs/ppid.txt). B's includers are among them.
- Catalog: 0x00C19660 takes `CompilerFlags = '/O2 /Oy /W3 /EHsc'`, the flags of the 0x00C19250 TU it includes (CATALOG_CHANGES.tsv; applied by
  logs/catalog_pkctr1.py after pre).

## Landing
- **First attempt held 0x00C19250** (DIFFER 236 v 227, logs/run1_held.log): the coordinator had not copied the run's header opt-in into
  rebuild/include before land. The partial landing was reverted, the header was installed and ppid-checked, and the run was relanded.
- Lander (second run): 4 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 3 expected moves.
- reloc_bindings (TABLE_CHANGES.tsv): the two made-up vtable spellings at 0x012B2F0C / 0x012B2DB0 are replaced by `??_7PKCTRRedblackTree@@6B@` and
  `??_7PKCContainer_00c17b70@@6B@` (witness 0x00C19250). Other made-up names at those two vtables, bound by other rows, stay until those rows are
  ported.
- pk: three R524-1 findings, all the reachable 10-byte `__ehhandler$??1PKCTRRedblackTree@@UAE@XZ` static. The coordinator accepts them as
  rename-only (nfb12_pkdtor / def60_c298 precedent): HEAD's object has the same stub under the old self name, the same bytes, and only the `$T`
  label number differs (evidence/EHHANDLER.txt).
- Witness (run separately after the pk FAIL): 0 of 4 rows miss a pair, control 2 of 2.

## Open
- R-NFB16-1 (AGENT_RULINGS_NEEDED.tsv): B's landed 0x00C2CC60 still calls `??1PKCTRRedblackTree@@QAE@XZ` on a local model. 0x00C19250 keeps that
  second spelling until that B row is ported (asked in COORDINATION_LOG).
- The 46 QAE binders: pkctr2+ (agent NFB16).
