# Overlay opt-ins for row 0x00BE37E0 (copied from the current repo headers, add-only; pin_asserts run)
- engine/CTesselationData.h: FABLE_RETAIL_CTESSELATIONDATA_BUFFER_ACCESSORS -- FableWin.pdb inline accessors GetIndexBuffer (0x02CBC8D0),
  Get/SetBridgeIndexBuffer (0x02CBCA20 / 0x02CBC2E0), Get/SetBridgeVertexBuffer (0x02CBC8F0 / 0x02CBC410); called by FableWin
  TesselateEdgeGeneric 0x02CBC6B0; inline in retail (0x00BE37E0 reads the members in place, no retail copy). Asserts compiled out.
- engine/CLandscapeTesselatorBase.h: FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS -- FableWin.pdb LF_ENUM W4LANDSCAPE_EDGE_STRIP_SIDE@@
  enumerators (START=0 LEFT=0 RIGHT=1 TOP=2 BOTTOM=3 COUNT=4; llvm-pdbutil on FableWin.4k.pdb). Not for a TU including
  engine/CLandscapeBackgroundPatch.h (empty stand-in definition there).
- engine/CLandscapeTesselatorBase.h: FABLE_RETAIL_CLANDSCAPETESSELATORBASE_SETBRIDGEINDEXBUFFERSIZE_INLINE -- FableWin.pdb
  ?SetBridgeIndexBufferSize@CLandscapeTesselatorBase@@IAEXJ@Z 0x02CBCBD0 body (BridgeIndexBuffer.resize(size)); inline in retail
  (0x00BE38D1..0x00BE38E5 call vector<unsigned short>::resize 0x00517900 directly). No landed row defines it.
- pin_asserts: CTesselationData.h FABLE_STATIC_ASSERT -> FABLE_STATIC_ASSERT_AT(37, ...) (line pin only).
