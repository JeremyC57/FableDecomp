// Flags: /O2 /Oy /W3
// Leaf: ?CaptureBackBufferToTexture@CTCInventoryBase@NInventory@@QAEXXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CUserProfileManager.h"

void NInventory::CTCInventoryBase::CaptureBackBufferToTexture()
{
    CUserProfileManager::Get().CaptureBackBufferForUIBackground();
}
