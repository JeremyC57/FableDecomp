// std::vector<C2DVector>::vector(const vector&) -- STLport 4.6 _vector.h: room for the same number of points, then a copy of each
// Leaf: ??0?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBE1A, 72 bytes, thiscall, `ret 4`, compiled for size with a frame pointer. Calls at 0x004EBE0E in _Construct 0x004EBDF1 and in 0x004F9DF8.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: _Vector_base(size_type, const allocator&) 0x004EBE62.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27   // _Construct expanded in the copy loop
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/C2DVector.h"

template std::vector<C2DVector>::vector(const std::vector<C2DVector>&);
