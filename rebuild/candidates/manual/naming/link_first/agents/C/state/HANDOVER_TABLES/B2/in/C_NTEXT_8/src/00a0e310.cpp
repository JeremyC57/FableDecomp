// std::_Deque_base::_M_initialize_map(size_t num_elements) -- (deque<C2DVector>) size and allocate the node map, allocate the centred run of 0x80-byte nodes, point start/finish at them
// Leaf: ?_M_initialize_map@?$_Deque_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@IAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0E310, 187 bytes, thiscall, `ret 4`.
// Identity (proven): 8-byte element (shift 4, mask 0xF); called by the CJoystickPositionTracker constructor 0x00A0E0A0 (Ego_r.pdb RecentPositions, deque<C2DVector>) and by the deque<C2DVector> copy helpers 0x00A0E460/0x00A0E850; the catalog binding is ?_M_initialize_map@?$_Deque_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXI@Z.
// Callees: malloc 0x00BFEA0E (the map, behind its n != 0 test, and every node: allocate(buffer_size())).
// Shape (family M009, representative 0x0040F4A0): STLport 4.6 _M_initialize_map with _M_create_nodes inlined (a speed TU,
//   unlike the landed size-TU twin 0x00493875): `(max)(size_t(_S_initial_map_size), num_nodes + 2)` through two by-reference
//   temporaries (the `sub esp,8` words), nstart/nfinish centred, the node loop (`cur < nfinish`), `_M_set_node` for both
//   ends, then the two cursors (`num_elements % buffer_size()`).
#include "fable_compiler.h"
#include "stlport/fable_deque.h"
#include "engine/C2DVector.h"
template void std::_Deque_base<C2DVector, std::allocator<C2DVector > >::_M_initialize_map(size_t);
