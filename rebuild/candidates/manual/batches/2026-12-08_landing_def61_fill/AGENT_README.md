# Run fill (DEF61, F60-4): four more `fill_ENavigatorType` chains get their real element types

Queue `PRIORITY def61`, F60-4 (`batches/2026-12-08_landing_def60_inv/AGENT_FLAGS.tsv`). Of the 11 rows named there, NFB12's
`batches/2026-12-08_landing_nfb12_fillnav1` already landed 4 (0x009D1C10 / 0x00A7D010 / 0x00B283B0 / 0x00B955F0; they are in `$W`).
This run takes 4 of the remaining 7, in fillnav1's chain form (the fill, its `_M_fill_insert` caller, and the placeholder-spelt helpers
of that caller). 3 are held (below). 14 rows, all A's; none is in UNMATCHED_ROWS, T3_PORT_QUEUE or a claim other than DEF61's.

## Chains (14 rows)
| fill | other rows | was | element | evidence |
|---|---|---|---|---|
| 0x0098C120 | 0x0098D000 `_M_fill_insert`, 0x0098CDE0 `_M_insert_overflow` | CUnprovenElement_0098cde0* | `const CVertexShaderConstantLayout*` | Ego_r CShaderRenderManager +0x0C `CArray<const CVertexShaderConstantLayout*> VertexShaderConstantLayouts`; every retail caller of the resize 0x0098D870 passes `this+0xC` (0x0098AD40, 0x0098B258, 0x0098B2A0) or is the resize(n) wrapper 0x0098DA70; binder 0x0098ACF0 already binds 0x0098D870 as `vector<const CVertexShaderConstantLayout*>::resize`; FableWin.pdb lists the vector's members (one PDB set for the vector symbols; the member type is Ego_r's layout). No PDB has the fill instance: template spelling (as fillnav1's CSurface). |
| 0x00A5DB30 | 0x00A5E3B0, 0x00A5E1B0 | CUnprovenElement_00a5e1b0* | `CShaderBase*` | Ego_r CShaderResource +0x08 `CArray<CShaderBase*> Shaders`; CShaderResource::OpenShaderBank 0x00A5D7C0 resizes `this+8` (0x00A5D7D8..0x00A5D7E6); FableWin.pdb has `??$fill@PAPAVCShaderBase@@PAV1@@std@@YIX...`. (FableWin's other 4-byte candidate, fill<CShaderBankEntry**>, belongs to CShaderDataBank +372 and is not this caller's member.) |
| 0x00BED0F0 | 0x00BEDEC0, 0x00BEDBF0 | CUnprovenElement_00bedbf0* | `const CTexture*` | the resize 0x00BEE5D0 is called by CEnginePrimitiveManagerMeshBase::GetOverlaidTextures 0x00BEC950 on its `CArray<const CTexture*>&` argument (edx -> ecx at 0x00BEC96C; PDB spelling `AAV?$CArray@PBVCTexture@@@@`) and by the resize(n) wrapper 0x00BEEB30; FableWin.pdb lists vector<const CTexture*>'s members. No PDB fill instance: template spelling. |
| 0x00AE4FC0 | 0x00AE6F90 `_M_fill_insert`, 0x00AE4FE0 `uninitialized_fill_n`, 0x00AE7830 `resize`, 0x00AE4DE0 `__uninitialized_copy` | CUnprovenEnum4_00ae4fe0 (enum) | `C3DClothRenderVertex` (class by value, 4 bytes) | Ego_r CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices`; ReadFromFile 0x00AE3C30 already binds 0x00AE7830 as `vector<C3DClothRenderVertex>::resize(n, const T&)`; the only other caller 0x00AE7AFA is the unmanifested resize(n) 0x00AE7AF0; the overflow 0x00AE6B80's landed self is already `vector<C3DClothRenderVertex>::_M_insert_overflow`; FableWin.pdb has `??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIX...` (one PDB set). |

- Caller census by call site (not by manifest owner): each fill has exactly two `call` sites, both in its own `_M_fill_insert`
  (0x0098D094/0x0098D0EE, 0x00A5E444/0x00A5E49E, 0x00BEDF54/0x00BEDFAE, 0x00AE701D/0x00AE7077); 0x00AE4DE0's two sites are
  0x00AE6FE8/0x00AE7056 in 0x00AE6F90. The resize layer was checked site by site (above); no chain has callers of two element types.
- COMDAT uniqueness: no proposed spelling is a self, a Leaf or a bound name of any other address (self_symbols, reloc_bindings, landed
  sources). Retail keeps the byte-identical fill / overflow bodies at separate addresses (no ICF), so each address is the one instance its
  caller names.
- Const-ness comes from the PDB members / parameter (PBV), and every new spelling was read from cl's output (evidence/LEAVES.tsv), not hand-mangled.

## How the rows changed
- fill rows: rewritten in the fillnav1 / 0x0050E500 form (STLport `fill` template, `__fastcall`, one explicit instantiation); the
  pointer ones forward-declare the class, 0x00AE4FC0 includes `engine/C3DClothRenderVertex.h` (complete type; strict rejects a local one).
- `_M_fill_insert` / `_M_insert_overflow` / `uninitialized_fill_n` / `resize`: only the placeholder element changes (forward declaration, or
  the shared C3DClothRenderVertex header in place of the local enum), the Identity line is rewritten, and the Leaf lines give the full spelling.
- 0x00AE4DE0: the made-up `UninitCopy_00ae4de0` POD model becomes STLport `__uninitialized_copy(.., const __false_type&)` over
  C3DClothRenderVertex (`<new>`'s throw() placement new keeps the null test), the spelling its binder 0x00AE6F90 calls. MATCH.
- Tests: unchanged (standalone models; PassPatterns unchanged). No header, flag or catalog CompilerFlags change.

## Tables
- TABLE_CHANGES.tsv: 11 deletes (the placeholder fill / overflow / uninitialized_fill_n / __uninitialized_copy / _M_fill_insert lines) and
  11 adds (same target and witness, real spelling). None of the add pairs exists already. HAND_TABLE_CHANGES.tsv: none.
- reloc_bindings lines this run deletes (for account B's log): the 11 `delete` lines of TABLE_CHANGES.tsv, all `CUnprovenElement_0098cde0` /
  `_00a5e1b0` / `_00bedbf0` / `CUnprovenEnum4_00ae4fe0` spellings; none is B's.
- relabel.tsv: the 4 fills -> `std` / `fill`; 0x00AE6F90 / 0x00AE7830 -> `std::vector<C3DClothRenderVertex, ...>`; 0x00AE4FE0 /
  0x00AE4DE0 -> `std` (`uninitialized_fill_n`, `__uninitialized_copy`). This clears the STANDIN_LEAF warning on 0x00AE4FE0.
- SELF_SYMBOLS.tsv: 14 lines. No descriptive_names line exists for any of them (STL spellings track agree_std / agree_pdb, Q57-2).
- T3_PULL.tsv / CATALOG_CHANGES.tsv: none.

## Gates (evidence/)
| gate | result |
|---|---|
| grade non-strict | 6 MATCH (4 fills, uninitialized_fill_n, __uninitialized_copy) + 8 RELOCATION_MATCH, tests PASS |
| grade strict | the same 14; HEAD strict was LEAF_MISMATCH on 10 (the placeholder / truncated leaves) |
| pk_all | EQ / NOADDR counts equal HEAD's on every object; no NEQ; GAINED = the same COMDATs under the real element; no `??_G` / `??_E` (nothing to symeq) |
| relsym | 1 "problem": 0x00AE6F90's undefined `_M_insert_overflow@?$vector@VC3DClothRenderVertex...` is not yet bound; it is 0x00AE6B80's own landed self and TABLE_CHANGES adds it (witness stage reproduces it) |
| purity | genuine x14 (HEAD and new) |
| ppcheck | same x14 (worktree v main include trees) |
| witness | 11 table lines reproduced (leaf too); 0 of 14 rows miss a pair; 0 adds; no slots |
| land_check pre | screen / holds(rows) / results / stale OK; stops at the DEF61 claim (coordinator's); lcrest PASS |
| tracker | exactly EXPECTED_MOVES.tsv (12 moves): 9 split_unknown -> agree_std, 2 -> agree_pdb (0x00A5DB30 and 0x00AE4FC0, FableWin fill instances), 2 standin -> agree_std; 0x00AE6B80 moves too (its placeholder binding is respelt to its own self) |

0x0098D000 / 0x00A5E3B0 / 0x00BEDEC0 do not move: their only bindings are the stand-in `?InsertN@CRetailVector_<addr>@@QAEXPAJKABJ@Z`
lines of the resize rows 0x0098D870 / 0x00A5E6A0 / 0x00BEE5D0 (D-NFB12-1's shape; DEBT D61-1).

## Held (HELD.tsv)
- 0x0085D6C0: element `NThingMap::CThingMapCell` by value (binder 0x0085E8D0 already binds `vector<NThingMap::CThingMapCell>::_M_fill_insert`
  at 0x0085E6C0; the overflow 0x0085E2F0's self is already vector<CThingMapCell>). engine/NThingMap_CThingMap.h is the only shared model and
  it includes stlport/fable_containers.h, which collides with the rows' local `std` model, and strict rejects a local CThingMapCell; the
  chain needs a port onto the shared STLport vector (stlport/* is NFB16's).
- 0x00C13A80 / 0x00C13AA0: libpk Dinkumware `_Insert_n` chains (libpk/* is not in this agent's set), element types not identified.
