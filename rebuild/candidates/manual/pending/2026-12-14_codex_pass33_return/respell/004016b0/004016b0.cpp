// Leaf: ??_GCDiskFileWin32@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"

// Fidelity: scaffolding, not retail. Instantiate the concrete type so
// the compiler emits its vtable and the deleting destructor it selects.
template<class T> inline T* CreateInstance() { return new T; }
template CDiskFileWin32* CreateInstance<CDiskFileWin32>();
