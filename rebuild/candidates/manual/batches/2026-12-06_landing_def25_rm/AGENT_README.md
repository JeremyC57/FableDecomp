# runs/rm (DEF25, BRIEF_DEF25 scope 1): 0x0067CE50 fully onto the shared headers, + the three tree operator= respells it exposes

Worktree HEAD 13f2ab7337. No header changed (HEADERS/ empty; ppcheck `same` x8).

| row | kind | old self | new self |
|---|---|---|---|
| 0x0067CE50 COpinionReactionManagerDef::operator= | port | `??4COpinionReactionManagerDef@@QAEAAV0@ABV0@@Z` | unchanged (the `// Leaf:` line completed from the prefix) |
| 0x0067D030 | respell | `??4CRetailTree_0067d0f0@@QAEAAU0@ABU0@@Z` (stand-in) | STLport `??4?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@...` |
| 0x0067D190 | respell | `??4CRetailTree_0067d250@@...` | the same for `EOpinionTargetingConditionType` |
| 0x0067D2F0 | respell | `??4CRetailTree_0067d3b0@@...` | the same for `float` |

- **0x0067CE50** was a row-local def model (made-up `CReactionMatchList`, `CBlurredAttitudesDefVector`, `CRetailTree_0067d*` member types).
  It now includes engine/COpinionReactionManagerDef.h (FABLE_RETAIL_OPINION_STRENGTH_PASS26, the landed 0x00679560 / 0x00679740 prelude) with
  no operator= declared: the compiler-generated assignment, as the 0x004F914A CHeroExperienceDef and 0x00631720 CUIDef precedents
  (FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN; STLP_VECTOR_ASSIGN / STLP_LIST_ASSIGN_POPBACK_DECL declare the containers' operator= only; each map's
  implicit operator= is the tree's out-of-line operator=). Matched on the first compile (71 / 71). A scaffolding helper in an anonymous
  namespace emits the COMDAT (the 0x004F914A form).
- The full port makes 0x0067CE50 call the three PDB-shape maps' trees by their STLport spelling, but their rows were stand-ins
  (`CRetailTree_0067d*::operator=`, no Leaf line). They are respelt in this run with the NF64 form of 0x004E99AE / 0x0045DD2C (explicit
  instantiation of fable_map.h operator=, FABLE_RETAIL_STLP_TREE_ASSIGN_BODY; /O2: clear() expands inline), 75 / 75 instructions each, and
  call the already-landed STLport `_M_erase` (0x0067A7C0 / 0x0067A800 / 0x0067A840) and `_M_copy` (0x0067D0F0 / 0x0067D250 / 0x0067D3B0) selfs.
  Descriptive-by-library as 0x004E99AE (retail STLport; both PDBs are Dinkumware builds, whose `_Tree` / `map` `??4` spellings name the same
  assignments at FableWin 0x01FF8A60 / 0x01FF8D50 / 0x01FF9040); no descriptive_names line, as that precedent.
- Tests: the four HEAD tests unchanged (standalone models; each prints its registered pattern `<addr>_TEST PASS`).
- Grades (evidence/): strict RELOCATION_MATCH PASS x4 (HEAD strict: HEADER_POLICY for 0x0067CE50, LEAF_MISMATCH for the three stand-in
  selves); `WARN STANDIN_LEAF` on the three tree rows is the catalog module `CRetailTree_0067d*` (relabel.tsv fixes it).
- pk: new 0 NEQ x4 (HEAD's 0x0067CE50 pk_head is NOOBJ: its strict HEAD grade stops at HEADER_POLICY; irrelevant with 0 NEQ new). vtgate: no `??_7`. relsym: 3 UNDEF on 0x0067CE50 = exactly this run's three new tree selves (evidence/RELSYM_after.txt:
  0 problems once SELF_SYMBOLS applies).
- TABLE_CHANGES: 11 deletes (5 witnessed by 0x0067CE50: `??4CReactionMatchList`, `??4CBlurredAttitudesDefVector`, `??4CRetailTree_0067d*` x3;
  6 by the tree rows: `?Copy@` / `?Erase@CRetailTree_0067d*`). Census: no other landed source declares these types with these members
  (0x00700120 / 0x0067CB20 / 0x0067CC50 carry a `CBlurredAttitudesDefVector` struct but no operator=; the `_M_copy` rows name
  `CRetailTree_0067d*` in comments only).
- Derived lines to expect at the witness step (witness 0x0067CE50; each the target's own self or PDB spelling): the three `??4?$_Rb_tree`
  -> 0x0067D030 / 0x0067D190 / 0x0067D2F0, `??4?$list@PAVCReactionMatch@@...` -> 0x0067CF40, `??4?$vector@VCBlurredAttitudesDef@@...` ->
  0x0067D450. EXPECTED_MOVES measured with these applied too: unchanged (evidence/MOVES_with_derived.txt).
- Left (not this run): 0x0067A7C0 / 0x0067A800 / 0x0067A840 keep the stand-in binders `?Erase@CRetailTree_erase0067a*` (witnesses
  0x0067B630 / 0x0067B6C0 / 0x0067B750).
