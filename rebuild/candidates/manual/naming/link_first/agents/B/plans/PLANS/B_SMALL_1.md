# B_SMALL_1 VERTEX SHADER RANGES AND THE COLOUR FILTER'S DESTRUCTOR (K3_10B): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, waits for nothing. This is plan K3_10B of KITS3.md with 00b5a0d0; it waited for the name of 0x00987CF0. **That name is at HEAD since C_COMP_1 (324ee8a45c)**: `?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ`, slot 1 of the class tables of CShaderBase, CPixelShader and CVertexShader (Ego_r.pdb and FableWin.pdb). The switch FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE of engine/CVertexShader.h and engine/CPixelShader.h landed with it; the header draft of K3_10B is word for word the landed file and is not part of the kit any more. No header edit.

- 00b6b700 `std::__uninitialized_fill_n<CVertexShader*, unsigned int, CVertexShader>` and 00b6bab0 `std::__uninitialized_copy<CVertexShader*, CVertexShader*>`: explicit instantiations of the shared STLport templates, under the names that the landed callers 00b6c120 and 00b6c5d0 bind.
- 00b5a0d0 `CEngineScreenEffectColourFilter::~CEngineScreenEffectColourFilter()`: account C's text; the name is right already. It stores the class tables with retail's three slots.

The rows are B's (claims of 2026-12-23). If K3_10 (SR30) is not gated yet, 00b5a0d0 may go there instead, as account C proposes; then this kit is two rows.

Closes by OPEN.tsv: 00b6b700 00b6bab0 (2).

## Rows (3)

- 00b5a0d0 `<plans>/src_B_SMALL_1/00b5a0d0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - `virtual ~CEngineComponent()` loses its address comment only; the missing virtual functions are declared in slot order.
- 00b6b700 `<plans>/src_B_SMALL_1/00b6b700.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$__uninitialized_fill_n@PAVCVertexShader@@IV1@@std@@YIPAVCVertexShader@@PAV1@IABV1@ABU__false_type@0@@Z`
  - the local CVertexShader, CVertexShaderData and __false_type are gone, with the comment lines that describe them.
- 00b6bab0 `<plans>/src_B_SMALL_1/00b6bab0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$__uninitialized_copy@PAVCVertexShader@@PAV1@@std@@YIPAVCVertexShader@@PAV1@00ABU__false_type@0@@Z`
  - the same local models are gone.

Lines table: `<plans>/B_SMALL_1_lines.tsv` (3 self, 3 source, 3 test, 3 kind, 2 move).

## Names that stay open after this kit

None.

## Checks (texts compiled again at HEAD c62c8087c4)

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. vtpre: OK, 3 rows with a class table. split.py: no name that is right today becomes split.
- clash6b.py (B6): 0 STOP, no old debt listed.
- Newly emitted copies with a home outside the kit (nk): `??_GCShaderBase` 00987d10 (31 bytes, all three rows) and `??_GCVertexShader` 009c1ae0 (55 bytes, 00b6b700); both homes pick-any, all copies byte for byte equal to them.
- Outside copies of the two homes: 00b6c120 and 00b6c5d0 hold both functions, all four copies equal. 00b6bab0 goes from strong to pick-any.
- As at HEAD, not changed here: 00b5a1d0 holds a pick-any copy of 00b5a0d0, whose definition is strong (LNK2005). K3_10 cures it in 00b5a1d0.
- The test texts are unchanged.
