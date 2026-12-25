// CCodeSectionManager scalar deleting destructor -- destroy the manager, optionally release its storage.
// Leaf: ??_GCCodeSectionManager@@UAEPAXI@Z
// Retail009F1540,28 bytes after padding trim. RTTI0129C764 identifies the owner;
// this wrapper calls the complete destructor009F1560 and operator delete00BFE9BC.
// Naming (NF481 gen): 0x009F1560 ??1CCodeSectionManager@@UAE@XZ (was ?DestroyCodeSectionManager@@YIXPAVCCodeSectionManager@@@Z, MEMBER)
// Body: compiler-made member of the class in the shared header
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include "engine/CCodeSectionManager.h"

namespace {
void EmitOne(const CCodeSectionManager* p)
{
    delete new CCodeSectionManager(*p);
}
}
