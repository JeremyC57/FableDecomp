// PKCFileManager::~PKCFileManager() -- interface base destructor
// Leaf: ??1PKCFileManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19F60.
// Name: libpk/PKCFileManager.h: the base of PKCDefaultFileManager (retail file name .\PKCDefaultFileManager.cpp); class table 0x012B2FB8 = Open (pure), deleting destructor 0x00C19F70.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR
#include "libpk/PKCFileManager.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void Destroy(PKCFileManager* object) { object->PKCFileManager::~PKCFileManager(); }
}
