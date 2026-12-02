# NEW 0x00A79B30 CNavQuadTreeNode::Initialise: gates (wfm4 NAVQT, 2026-12-02, current HEAD after wfr3 C08)

Lands after UNITS/NAVQT (land_all first, with HEADERS_NAVQT.diff), with verify_and_land. Every grade below was taken on top of the
unit: the header overlay for compiles, a tracker / name_gate sandbox with the unit applied. Full unit table: ../GATES.md.

| gate | result |
|---|---|
| self | `?Initialise@CNavQuadTreeNode@@IAEXABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z` (Ego_r 00bbfa50, FableWin 032851b0) |
| vland non-strict | RELOCATION_MATCH, test PASS (work/final.log, no landing marker) |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH, test PASS |
| test | the row's body pasted verbatim (checked mechanically) on the real engine headers; instrumented externals; behaviour checks (child events, types, ids, positions); mutation `QuadTreeLevel < 5` -> `< 4` in the pasted body: FAIL |
| purity | genuine (row and test) |
| pk_all `--leaf` (`--addrs` evidence/pk_addrs.tsv) | 18 EQ, 2 EQ_AMBIG (`??_GCANavQuadTreeNode`, equal lengths, R-WFB1-AMBIG), 69 NOADDR (none leaf-referenced), 0 NEQ. Leaf-referenced copies EQ: IsAreaClear 0x00A78E20 (1042 B), ??0CANavQuadTreeNode 0x00A76370; reach-y copies EQ: IsAreaBlockedByLines 0x00A76F30, both _M_insert_overflow (0x00A81590, 0x00617370); the header ctor copy EQ at 0x00A7A570 |
| name_gate (unit applied) | PASS; 2 DEBT lines: 0x0129DCAC g_QuadTreeLevelSizes (R-WFM4-3), 0x013D2D2C BlockedNode (F-M2P2-3) |
| `LEVEL_SIZE` in the object | absent (llvm-nm); g_QuadTreeLevelSizes is the one spelling |
| definer link | with the unit: added 0 (control: + HEAD 0x00A78E20.obj adds exactly 3, as written); pairs beside NoDuplicates owners are HEAD's own (D-NAVQT-4 / -5) |
| vftable slots | the object emits the full ??_7CANavQuadTreeNode / ??_7CNavQuadTreeNode tables, the same as the unit's 0x00A7A570 (its 13 untabled PDB pairs are the unit's hand lines; slots 20 / 22 D-NAVQT-6). The lander records leaf relocations only. |
| tracker | stage NEW on top of UNITS: no status move, 0x00A79B30 landed n -> y; 0 new splits. (The move agree_std -> agree_pdb comes with the unit's binder respell.) EXPECTED_MOVES.tsv is header-only for that reason. |
| T3 | no line names 0x00A79B30 or any of its relocation targets (re-grepped after C08); T3_PULL.tsv header-only |
| catalog | CATALOG.tsv: CNavQuadTreeNode / Initialise (the current catalog label) |
| flags | none beyond the base /O2 /Oy /W3 |

Source change against the wfm2 P2 draft: `LEVEL_SIZE[QuadTreeLevel] * 0.25f` -> `GetSize() * 0.25f` (the header inline; the same load),
plus `#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES` and header comment lines; the test's pasted body follows.
