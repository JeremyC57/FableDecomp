// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- (vector<CUnprovenElement_00b85ec0>) STLport growth insert for an 8-byte element STLport does not know to be POD: allocate size + max(size, fill_len) elements, copy-construct the head, x (once, or fill_len times) and the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCSortElement@CEngineSubPrimitiveRenderer@@V?$allocator@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@IAEXPAVCSortElement@CEngineSubPrimitiveRenderer@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B85EC0, 259 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CUnprovenElement_00b85ec0` -- DESCRIPTIVE element type: `CUnprovenElement_00b85ec0` is a placeholder for an unidentified 8-byte element; evidence: its callers are CEngineSubPrimitiveRenderer::AddSubPrimitive 0x00B84580 and its sort-key helpers (the landed 0x00B846E0 calls the key `SSortKey`, descriptive); the element is not named.
//   Family F008 (25 byte-identical bodies, each its own COMDAT next to the TU that first instantiated it): the manifest
//   label "std::vector_Realloc_And_Copy" is propagated and behavioural. STLport 4.6 vector.c `_M_insert_overflow(pos, x,
//   const __false_type&, fill_len, atend)` (no EH: _STLP_TRY/_STLP_UNWIND are empty) with every callee inlined.
// Callees: malloc 0x00BFEA0E (allocator::allocate), free 0x00BFEA14 (_M_clear's deallocate behind its null test); the
//   element's trivial copy constructor is two dword moves behind placement new's null test.
// TU: VC7.1 emits ?_M_insert_overflow@?$vector@VCSortElement@CEngineSubPrimitiveRenderer@@V?$allocator@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@IAEXPAVCSortElement@CEngineSubPrimitiveRenderer@@ABV34@ABU__false_type@2@I_N@Z as a pick-any COMDAT in the landed row 0x00B84580 (CEngineSubPrimitiveRenderer_AddSubPrimitive_00b84580.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/b8/CEngineSubPrimitiveRenderer_AddSubPrimitive_00b84580.cpp"
