# 0x00BE37E0 CLandscapeTesselatorBase::TesselateEdgeGeneric -- MATCHED (b1208 run 19, 1 grade)
What made it match (symptom -> source form):
- Old local-model drafts (285v287/289): x / y colouring swapped, `test edi,edi` for retail `cmp edi,ebp`. Not compile order
  (GOTCHAS / COORDINATION_LOG 2026-11-24: object-order twins compile identically in any order) -- the FableWin 0x02CBC6B0 form fixes it:
  bridge buffers read into named locals through the CTesselationData accessors, world_x / world_y read, the two flags set false, then
  strip_x / strip_y copied from world_x / world_y; opposite_edge set in every arm; pindex local; success local; inline SetBridgeIndexBufferSize
  + virtual SetBridgeVertexBufferSize(0).
- Memory manager read as `GPLandscapeRenderer->MemoryManager` (landed 0x00BE6090 spelling) instead of FableWin's GetMemoryManager()
  (that accessor sits under FABLE_RETAIL_PASS22_WATER_PATCH_LOAD, which also changes fable_containers.h). Same code.
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN. Overlay: hdr/README.md (3 new add-only opt-ins).
Pick-any: leaf references only ?resize@?$vector@GV?$allocator@G@std@@@std@@QAEXIABG@Z -> EQ 0x00517900 (bound). Other COMDATs
(Peek*/Get*/Set* accessors, SetBridgeIndexBufferSize, vector<unsigned short> begin/end/size/erase/resize(I), STLport copy/destroy
helpers) are not bound at HEAD and not referenced by the leaf. No NEQ copy.
Run 19 follow-up (advisor checks):
- b1 hand-back: FableWin's GetMemoryManager() accessor (existing FABLE_RETAIL_PASS22_WATER_PATCH_LOAD; elsewhere it only touches the
  undefined STLP_VECTOR_N_OUTOFLINE branch) -- RELOCATION_MATCH; vland strict PASS no WARN; resize EQ 0x00517900; GetMemoryManager COMDAT unbound.
- "No out-of-line copy": none of the five CTesselationData accessors, SetBridgeIndexBufferSize or GetMemoryManager is in
  ghidra_out/egor_pdb_names.tsv, the manifest or reloc_bindings (Ego_r keeps no copy: inline).
- Coordinator: FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS defines the enum that engine/CLandscapeBackgroundPatch.h defines as an
  empty stand-in `{ }`; the landed 0x00BE3970 (likely this row's retail object mate) includes that header, so the two rows cannot share one
  header configuration in object mode until the stand-in takes the enumerators. The row does not need the enumerators for its bytes
  (enumerator constants emit no code; not separately graded); they are there for the FableWin spelling.
