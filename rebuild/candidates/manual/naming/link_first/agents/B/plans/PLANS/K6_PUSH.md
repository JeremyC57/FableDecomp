# K6_PUSH PUSH_BACK OF A VECTOR OF THING POINTERS (004ad520): READY, 11 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, frozen (for B_LEFTOVER_2). B holds the claim on all eleven rows. Seven of them stand in name_risk/research/editors/ROWS.tsv with "B" in column 4: the editors leave them to B, no release is needed.

004ad520 is `std::vector<CIntelligentPointer<CThing> >::push_back` (FableWin); its own name is right. These eleven rows are all its wrong binders at HEAD: each had a local model of the vector and of the pointer. They take stlport/fable_containers.h and engine/CIntelligentPointer.h now. No header changes.

The drafts started from B7's (p9_b7/k_w2/p). Changed here: the empty local CBaseObject is gone everywhere (it made 13 new local models); where the row has its own CThing without a base class, one line `template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing*)` hands the item over by a cast (full specialization of an engine template of ours, not of the library; same bytes as 004a96f0). In four rows other wrong callees were put right on the way: 007f8890 (004be000 and 004bde90, both close), 008f5060 008f5220 008f5490 (004c08c0), 008f5220 (007fd4b0, 0080c500), 008f5490 (007fd4b0).

Closes by OPEN.tsv: 004ad520 (1).

## Rows (11)

- 0078839a `<plans>/src_K6_PUSH/0078839a.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004a96f0: `??0CIntelligentPointer@@QAE@PAVCThing@@@Z` becomes `??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z`
  - call 004ad520: `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointer@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 007898a3 `<plans>/src_K6_PUSH/007898a3.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004a96f0: `??0CIntelligentPointer@@QAE@PAVCThing@@@Z` becomes `??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z`
  - call 004ad520: `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointer@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 0078f4d0 `<plans>/src_K6_PUSH/0078f4d0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 01238c6c: `??_7CIntelligentPointer@@6B@` becomes `??_7?$CIntelligentPointer@VCThing@@@@6B@`
  - call 004ad520: `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointer@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 007949f0 `<plans>/src_K6_PUSH/007949f0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004ad520: `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 007cc2b0 `<plans>/src_K6_PUSH/007cc2b0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004ad520: `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 007cdd10 `<plans>/src_K6_PUSH/007cdd10.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004ad520: `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 007f8890 `<plans>/src_K6_PUSH/007f8890.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004be000: `?GetNoDummyObjects@CTCGraphicAppearance@@QAEJABVCCharString@@M@Z` becomes `?GetNoDummyObjects@CTCGraphicAppearance@NGraphicAppearance@@QBEJABVCCharString@@M@Z`
  - call 004bde90: `?GetNoHelperPoints@CTCGraphicAppearance@@QAEJABVCCharString@@M@Z` becomes `?GetNoHelperPoints@CTCGraphicAppearance@NGraphicAppearance@@QBEJABVCCharString@@M@Z`
  - call 004ad520: `?push_back@CParticleList@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
  - its CTCGraphicAppearance stands in namespace NGraphicAppearance now, the two members are const, as in both PDBs.
- 0080ca20 `<plans>/src_K6_PUSH/0080ca20.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004ad520: `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 008f5060 `<plans>/src_K6_PUSH/008f5060.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004c08c0: `?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@JKPAVC3DVector@@PAVCRightHandedSet@@M@Z` becomes `?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z`
  - call 01238c6c: `??_7CIntelligentPointerThing@@6B@` becomes `??_7?$CIntelligentPointer@VCThing@@@@6B@`
  - call 004ad520: `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointerThing@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
- 008f5220 `<plans>/src_K6_PUSH/008f5220.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004c08c0: `?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@JKPAVC3DVector@@PAVCRightHandedSet@@M@Z` becomes `?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z`
  - call 007fd4b0: `?CreateObstruction@@YIPAVCThing@@PBVC3DVector@@0M@Z` becomes `?Create@CTCDPhysicalObstruction@@SIPAVCThing@@ABVC3DVector@@0M@Z`
  - call 01238c6c: `??_7CIntelligentPointerThing@@6B@` becomes `??_7?$CIntelligentPointer@VCThing@@@@6B@`
  - call 004ad520: `?push_back@CIntelligentPointerVector@@QAEXABUCIntelligentPointerThing@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
  - call 0080c500: `?CreateThing@@YIPAVCThing@@JPBVC3DVector@@0@Z` becomes `?Create@CTCDExplosion@@SIPAVCThing@@JABVC3DVector@@0@Z`
  - calls CTCDPhysicalObstruction::Create and CTCDExplosion::Create by their PDB names; the free functions CreateObstruction and CreateThing are gone. The two classes had their PDB declarations in the row already, one member each was added.
- 008f5490 `<plans>/src_K6_PUSH/008f5490.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 004c08c0: `?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@JKPAVC3DVector@@PAVCRightHandedSet@@M@Z` becomes `?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z`
  - call 007fd4b0: `?CreatePhysicalBarrierThing@@YIPAVCThing@@ABVC3DVector@@0M@Z` becomes `?Create@CTCDPhysicalObstruction@@SIPAVCThing@@ABVC3DVector@@0M@Z`
  - call 004ad520: `?push_back@?$CRetailVector@V?$CIntelligentPointer@VCThing@@@@@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z` becomes `?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z`
  - calls CTCDPhysicalObstruction::Create in place of the free function CreatePhysicalBarrierThing.

Lines table: `<plans>/K6_PUSH_lines.tsv` (11 self, 11 source, 11 test, 24 call, 11 kind, 13 binding, 5 stays_open, 3 move).

## Names that stay open after this kit

- 004a96f0: stays: 004dabbc binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 004daee9 binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 00789238 binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 00961fb0 binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z
- 004c08c0: stays: 0080f5e0 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008db620 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008e9460 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008f3100 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J
- 007fd4b0: stays: 008c6b20 binds ?CreateObstruction@@YIPAVCThing@@PBVC3DVector@@0M@Z
- 0080c500: stays: 007fbe50 binds ?CreateThing@@YIPAVCThing@@JPBVC3DVector@@0@Z
- 01238c6c: stays: 006e4bd0 binds ??_7?$CIntelligentPointer@UCThing@N006e4bd0@@@N006e4bd0@@6B@ 006a31d0 binds ??_7?$CIntelligentPointer@VCThing@FableCopy_006a31d0@@@Fable 006a3300 binds ??_7?$CIntelligentPointer@VCThing@FableHeap_006a3300@@@Fable 007c6760 binds ??_7CCreatureIntelligentPointer@@6B@

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. vtpre: OK. split.py: no name that is right today becomes split.
- By the binders of the last build (all addresses, not only OPEN.tsv) the kit closes three: 004ad520, 004be000 and 004bde90.
- Copies: new unused ones of 004a96f0 (constructor) in 0078f4d0 008f5060 008f5220, of 004a9710 (deleting destructor) in the same three and of 004a9760 (assignment) in 0078f4d0; each is byte for byte the home. No new differing copy. Kept from HEAD, unchanged and unused: 00485033 and 0048550c (`CDefPointer<CDefClassBase>`, 27 bytes) in 007cc2b0 and 007cdd10.
- No name goes from strong to pick-any.
- 004a96f0, 01238c6c, 004c08c0, 007fd4b0 (last wrong binder 008c6b20) and 0080c500 (last wrong binder 007fbe50) stay open through other rows; none of the eleven is a wrong binder of them any more.
- Dropped lines of HEAD: only the local models of the two pointer classes and of the vector, and the comments that describe them.
