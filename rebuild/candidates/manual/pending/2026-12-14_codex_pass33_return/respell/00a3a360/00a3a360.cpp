// Leaf: ??_GCWADBankStateBlock@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CWADBankStateBlock.h"
inline CBankStateBlock::~CBankStateBlock() {}
inline CWADBankStateBlock::~CWADBankStateBlock() {}

// Fidelity: scaffolding, not retail. Instantiate the concrete type so
// the compiler emits its vtable and the deleting destructor it selects.
template<class T> inline T* CreateInstance() { return new T; }
template CWADBankStateBlock* CreateInstance<CWADBankStateBlock>();
