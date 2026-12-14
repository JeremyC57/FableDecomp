// Leaf: ??_GCVtable012b2ab0@@QAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: private implementation of LHA::CCustomDrivers at 012B2AB0.
#include "libpk/CVtable012b2ab0.h"

// Fidelity: scaffolding, not retail. Request the compiler-generated deleting
// destructor through the same typed delete expression as CSoundSystem.
namespace {
    template<class T> void Release(T* instance) { delete instance; }
    template void Release(CVtable012b2ab0*);
}
