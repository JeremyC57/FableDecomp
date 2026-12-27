// std::vector<C2DVector>::~vector -- STLport 4.6 _vector.h: frees the storage of the vector when there is one
// Leaf: ??1?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440D60, 14 bytes, compiled for size; one call, at 0x004EBE9C in 0x004EBE96, on the member CCardPositionsDef::Offset +0x3C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: free 0x00BFEA14. A C2DVector needs no destructor, so no loop over the elements is left.
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#pragma optimize("s", on)

template std::vector<C2DVector>::~vector();
