# 007304f0 physical owner

FableWin FrameUpdate +0606 calls two-argument std::random_shuffle on vector<CThingMarker*>::iterator. Ego_d records shuffled_markers type 26844 and i type 2688B. Retail STLport uses CThingMarker** as its unchecked iterator. The 0072FDCE call and its 64-byte instantiation with rand at 00BFEB16 establish the retail spelling.

The prior object exported ??$random_shuffle@PAPAVCUnprovenElement_007304f0@@@std@@YIXPAPAVCUnprovenElement_007304f0@@0@Z. The corrected object exports ??$random_shuffle@PAPAVCThingMarker@@@std@@YIXPAPAVCThingMarker@@0@Z. BINDINGS.tsv records the selected object size and every relocation. The parent row’s COMDATS.tsv covers this object’s selectable code and SELECTED.tsv records both integrated link orders.

The companion fixture executed 4,096 scenarios against the source and again with the linker map selecting the compiled owner. The 8,192-scenario dummy-villager fixture exercised the integrated production chain in each object order.
