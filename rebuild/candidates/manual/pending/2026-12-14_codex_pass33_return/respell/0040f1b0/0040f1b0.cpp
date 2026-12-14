#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ?Reset@?$CCountedPointer@VCUserProfileManager@@@@QAEXPAVCUserProfileManager@@@Z
// Reset installs the deleter for the complete, polymorphic manager.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIRTUAL_DTOR
#include "engine/CUserProfileManager.h"
#include "engine/CCountedPointer.h"

template void CCountedPointer<CUserProfileManager>::Reset(CUserProfileManager*);
