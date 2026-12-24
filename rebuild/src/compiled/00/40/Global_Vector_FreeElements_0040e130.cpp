// std::_Deque_base<ETutorialCategory, std::allocator<ETutorialCategory> >::_M_destroy_nodes(nstart, nfinish) -- free every node buffer in [nstart, nfinish)
// Leaf: ?_M_destroy_nodes@?$_Deque_base@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@IAEXPAPAW4ETutorialCategory@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040E130, 43 bytes, thiscall `ret 8` (this unused).
// Identity: the landed ~deque<ETutorialCategory> 0x00412210 binds this name here; the same body for deque<C2DVector> is 0x0048C820, whose STLport 4.6 text this is.
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "engine/ETutorialCategory.h"
#include "stlport/fable_deque.h"
template void std::_Deque_base<ETutorialCategory, std::allocator<ETutorialCategory> >::_M_destroy_nodes(ETutorialCategory**, ETutorialCategory**);
