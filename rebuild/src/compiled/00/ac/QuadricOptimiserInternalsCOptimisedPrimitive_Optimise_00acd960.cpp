// QuadricOptimiserInternals::COptimisedPrimitive::Optimise(float max_error) -- contract vertex pairs cheapest first until the cheapest costs more than max_error: pop stale (non-existing) contractions, re-cost illegal fold-overs with the high penalty, perform the rest
// Fidelity: test legality, then handle fold-over in the nested branch at 0x00ACDA3C.
// Leaf: ?Optimise@COptimisedPrimitive@QuadricOptimiserInternals@@QAEXM@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe, 0x00ACD960, 383 bytes, thiscall, ret 4.
// Unit: the body is in the file of 0x00AC92C0, whose neighbour UpdateCost it calls and needs visible; the row is that file. Bytes unchanged.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_ComputeContraction_00ac92c0.cpp"
