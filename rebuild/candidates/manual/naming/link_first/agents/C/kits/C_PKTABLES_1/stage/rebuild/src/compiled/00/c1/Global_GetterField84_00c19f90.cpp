// PKCDefaultFileManager::GetUnitSize() -- the sector size at +0x84.
// Leaf: ?GetUnitSize@PKCDefaultFileManager@@QAEKXZ
// Naming (R1, 2026-12-24): the self was ?Getter_Field84@@YIIPAUCObj@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19F90, 7 bytes.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#include "libpk/PKCDefaultFileManager.h"

unsigned long PKCDefaultFileManager::GetUnitSize()
{
    return m_unitSize;
}
