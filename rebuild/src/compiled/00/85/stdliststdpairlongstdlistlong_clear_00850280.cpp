// void std::_List_base<std::pair<float, std::list<C3DVector, std::allocator<C3DVector>>>, std::allocator<std::pair<float, std::list<C3DVector, std::allocator<C3DVector>>>>>::clear... -- STLport clear of a list whose entries each hold a key and an inner list: free every inner node and sentinel, then every outer node, and reset the sentinel
//   Was the stand-in label: std::list<std::pair<long, std::list<long> > >::clear() -- STLport clear of a list whose entries each hold a key and an inner list: free every inner node and sentinel, ...
// Leaf: ?clear@?$_List_base@U?$pair@MV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@std@@V?$allocator@U?$pair@MV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00850280, 111 bytes (+ int3 padding).
// Label correction: the catalog name CNavigatorQueueManager::FrameUpdate is propagated. Its callers 0x008502F0 / 0x00850310
//   (`clear(); if (sentinel) free(sentinel);` = the list destructor) and the destructors at 0x00850330 / 0x00850360 call it on an
//   embedded list; the nodes are next/prev + an entry whose second word is an inner STLport list (sentinel pointer).
//   The entry types are not pinned by the bytes (key and inner element are trivially destructible words).
// Callees: free @ 0x00BFEA14 (STLport malloc allocator) for every node and the inner sentinel.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x00850310 keeps `?base_helper_850280@@YIXPAX@Z`; 0x008502F0 keeps `?clear@list_T_008502f0@std@@QAEXXZ`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ?clear@?$_List_base@U?$pair@MV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@std@@V?$allocator@U?$pair@MV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@std@@@2@@std@@QAEXXZ as a pick-any COMDAT in the landed row 0x00850330 (NCameraModesCPhysicsCollisionPointsObject_CPhysicsCollisionPointsObject_00850330.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/85/NCameraModesCPhysicsCollisionPointsObject_CPhysicsCollisionPointsObject_00850330.cpp"
