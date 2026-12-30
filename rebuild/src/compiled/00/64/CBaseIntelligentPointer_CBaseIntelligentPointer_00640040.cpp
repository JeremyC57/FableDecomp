// CDisplayViewManager::CDisplayViewManager() -- no current view
// Leaf: ??0CDisplayViewManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640040.
#define FABLE_RETAIL_CDISPLAYVIEWMANAGER_CTOR_ONE
#include "engine/CDisplayViewManager.h"

CDisplayViewManager::CDisplayViewManager()
    : PCurrentView_Data(0), PCurrentView_Info(0)
{
}
