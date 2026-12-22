# VERTEXBLEND2_ERASE: std::vector<C3DVertexBlend2>::erase(first, last) and C3DGroup2::Resize

## Names
- 00abea40 ?erase@?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAEPAVC3DVertexBlend2@@PAV3@0@Z. 00ac41d0 calls 00abea40 and then 00ac42f0, landed as vector<C3DVertexBlend2>::_M_fill_insert, on the vector at +4; ?Resize@C3DGroup2@@QAEXK@Z is in Ego_r.pdb and FableWin.pdb and landed 00ae3a60 binds it at 00ac41d0. Claim 00ac41d0.
- 00ac41d0 ?Resize@C3DGroup2@@QAEXK@Z. 00ac41d0 calls 00abea40 and then 00ac42f0, landed as vector<C3DVertexBlend2>::_M_fill_insert, on the vector at +4; ?Resize@C3DGroup2@@QAEXK@Z is in Ego_r.pdb and FableWin.pdb and landed 00ae3a60 binds it at 00ac41d0. Claim 00ac41d0.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00abea40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VERTEXBLEND2_ERASE/src/00abea40.cpp): STLport form on the real element type; new self.
- 00ac41d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VERTEXBLEND2_ERASE/src/00ac41d0.cpp): the shared class with a new declaration opt-in; new self.

## Settled: do not decide again
- If C3DVertexBlend2() writes zeros, add an opt-in with an empty constructor to engine/C3DVertexBlend2.h: FableWin.pdb has ??0C3DVertexBlend2@@QAE@XZ.

## Read or inferred
- Read: both rows, the headers, retail bytes.

STATUS: READY TO TRY (compile both; the default element is the open point)
