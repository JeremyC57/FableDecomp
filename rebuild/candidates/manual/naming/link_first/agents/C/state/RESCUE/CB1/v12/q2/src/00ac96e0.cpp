// QuadricOptimiserInternals::COptimisedPrimitive::UpdateContractions(const CSubContraction& sub) -- after a sub-pair contraction, recompute every pair contraction that references the sub-pair's first vertex and re-key its cost
// Leaf: ?UpdateContractions@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABVCSubContraction@2@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC96E0, 236 bytes (+4 int3), thiscall `ret 4`.
// Identity: Ego_r.pdb `?UpdateContractions@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABVCSubContraction@2@@Z`
//   (private); its only caller is the landed COptimisedPrimitive::PerformContraction 0x00ACD840 (third loop, declared
//   there as UpdateSubPair_00ac96e0). Callees by PDB signature: ComputeContraction(CVertexPairContraction&) 0x00AC92C0
//   (one pointer argument; tests Unsplit +1 and defers to ComputeSelfContraction 0x00AC7EB0) and
//   UpdateCost(const CCountedPointer<CVertexPairContraction>&) 0x00AC8A60; the count block's DeleteFunc, operator
//   delete 0x00BFE9BC. Catalog label "QuadricOptimiser_ProcessVertexContraction" is descriptive.
// Layout (retail, STLport 12-byte containers): COptimisedPrimitive Vertices +0x10 (0xB8-byte COptimisedVertex);
//   COptimisedVertex::PairContractions (map<unsigned long, CContractionReference>) +0xA8; node value +0x10 = key,
//   Contraction {Data +0x14, Info +0x18}, SubIndex +0x1C.
// Shape: the map walk re-reads end() (the header) every pass and inlines `_Rb_global<bool>::_M_increment`; per entry
//   two add-refs: the CContractionReference copy (kept in registers, released last with its dead zeroing removed) and
//   the counted-pointer local handed to UpdateCost (in the frame, released first, Data/Info zeroed). The two callees
//   carry same-TU `__declspec(noinline)` bodies (UpdateCost following its retail code, a ComputeContraction stand-in): with them
//   declaration-only, VC7.1 treats the frame local as escaped -- it re-reads Data for ComputeContraction and Info
//   after UpdateCost and in the release (252 bytes); with the bodies visible it keeps both in eax/esi as retail.
// Unit: the body is in the file of 0x00AC92C0, which it calls and needs visible; the row is that file, on the shared headers. Bytes unchanged.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_ComputeContraction_00ac92c0.cpp"
