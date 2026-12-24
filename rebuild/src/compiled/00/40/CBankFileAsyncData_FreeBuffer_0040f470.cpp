// std::_Deque_base<ETutorialCategory, std::allocator<ETutorialCategory> >::~_Deque_base() -- when the map exists: free the node buffers (_M_destroy_nodes 0x0040E130), then the map
// Leaf: ??1?$_Deque_base@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040F470, 46 bytes, thiscall, plain `ret`.
// Identity: it calls 0x0040E130 of the same deque and stands before _M_initialize_map of the same deque 0x0040F4A0; the same body for deque<C2DVector> is 0x0048CAF0, whose STLport 4.6 text this is.
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "engine/ETutorialCategory.h"
#include "stlport/fable_deque.h"
template std::_Deque_base<ETutorialCategory, std::allocator<ETutorialCategory> >::~_Deque_base();
