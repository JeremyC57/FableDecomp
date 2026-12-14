// Leaf: ??1?$_Rb_tree_base@_KV?$allocator@_K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: the next two tree destructors release their header this way.
// The first owns the unsigned 64-bit key set copied at 00826000. The body
// cannot distinguish the map specialization from that set on its own.
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#ifdef _MSC_VER
typedef unsigned __int64 MapKey;
#else
typedef unsigned long long MapKey;
#endif
template std::_Rb_tree_base<MapKey,std::allocator<MapKey> >::~_Rb_tree_base();
