# STREAMINFO: vector<CVertexShaderInput::CStreamInfo> unit

## Names
- 00a5e900 ??$__destroy_aux@PAVCStreamInfo@CVertexShaderInput@@@std@@YIXPAVCStreamInfo@CVertexShaderInput@@0ABU__false_type@0@@Z. Element: Ego_d / Ego_r CVertexShaderInput::CStreamInfo, vtable 0129d578 CVertexStreamFormat (RTTI); STLport header form bound by landed 00a5e9c0, 00ab3b40, 00ab4640.
- 00a5e7f0 ??$__uninitialized_copy@PBVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PBV12@0PAV12@ABU__false_type@0@@Z. Element: Ego_d / Ego_r CVertexShaderInput::CStreamInfo, vtable 0129d578 CVertexStreamFormat (RTTI); STLport header form bound by landed 00a5e9c0, 00ab3b40, 00ab4640.
- 00ab4450 ??$__uninitialized_copy@PAVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@00ABU__false_type@0@@Z. Element: Ego_d / Ego_r CVertexShaderInput::CStreamInfo, vtable 0129d578 CVertexStreamFormat (RTTI); STLport header form bound by landed 00a5e9c0, 00ab3b40, 00ab4640.
- 00ab4490 ??$__uninitialized_fill_n@PAVCStreamInfo@CVertexShaderInput@@IV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@IABV12@ABU__false_type@0@@Z (right at HEAD). Element: Ego_d / Ego_r CVertexShaderInput::CStreamInfo, vtable 0129d578 CVertexStreamFormat (RTTI); STLport header form bound by landed 00a5e9c0, 00ab3b40, 00ab4640.
- 00ab4540 ?_M_insert_overflow@?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@IAEXPAVCStreamInfo@CVertexShaderInput@@ABV34@ABU__false_type@2@I_N@Z. Element: Ego_d / Ego_r CVertexShaderInput::CStreamInfo, vtable 0129d578 CVertexStreamFormat (RTTI); STLport header form bound by landed 00a5e9c0, 00ab3b40, 00ab4640.

## Rows to edit (9; symbols and opt-ins: rows.tsv)
- 00a5e900 (recipe: /opt/fable_lane/sr/SR13/recipes/00a5e900.cpp): thin port: explicit instantiation from the headers; the CArrayHolder pair model goes, correct the identity comment (CVertexShaderInput::CStreamInfo).
- 00a5e7f0 (recipe: /opt/fable_lane/sr/SR13/recipes/00a5e7f0.cpp): the same; const source iterator (the instance of operator= 00a5e9c0).
- 00ab4450 (recipe: /opt/fable_lane/sr/SR13/recipes/00ab4450.cpp): the same; mutable source iterator (the instance of _M_insert_overflow 00ab4540).
- 00ab4490 (recipe: /opt/fable_lane/sr/SR13/recipes/00ab4490.cpp): the same; self stays.
- 00ab4540 (recipe: /opt/fable_lane/sr/SR13/recipes/00ab4540.cpp): std::vector member from the header; Vector_00ab4540, its tag and three stand-in helpers go.
- 00a91180 (recipe: /opt/fable_lane/sr/SR13/recipes/00a91180.cpp): DestroyRange stand-in -> std::__destroy_aux of the header over the present row-local CVertexShaderInput; no new model.
- 00ab3b40 (recipe: /opt/fable_lane/sr/SR13/recipes/00ab3b40.cpp): AddStream from engine/CVertexShaderInput.h.
- 00ab4640 (recipe: /opt/fable_lane/sr/SR13/recipes/00ab4640.cpp): push_back from the header, overflow declaration only.
- 00a5e9c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STREAMINFO/src/00a5e9c0.cpp): its own copies of 00a5e900 and 00a5e7f0 are the ones the link takes; they call an out-of-line ~CVertexStreamFormat and copy constructor, retail and the recipes expand both. Port to the shared header, as landed 0052bff0.

## Settled: do not decide again
- No header edit; every opt-in exists.
- 00a5e0a0 is bound by the recipes under the std::vector copy constructor, its landed self.
- The recipes of 00a91180 keeps the row's own CVertexShaderInput: not wider than at HEAD.
- VERTEXSHADERINPUT (kit B_SH_SPLINEPOS_CTOR) edits 00a914b0 and 00a931f0 only: no shared row, any order.

## Read or inferred
- SR13 compiled eight rows: RELOCATION_MATCH each, copies IDENTICAL. None has changed since.
- 00a5e9c0: draft only read, NOT compiled. Its __copy pulls in vector<CDataElement>::operator=: compare that copy with 00a5e4d0 (landed under vector<SElement8>, a different name, so no clash at link).
- If the draft does not match, keep the unit back: with 00a5e9c0 unedited its two wrong copies carry the new home names.

STATUS: READY TO TRY (00a5e9c0 must be compiled first). Eight rows are claimed; claim 00a5e9c0.
