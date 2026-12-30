// CPlayerGui::HideScreenshotMessage() -- takes the screenshot message off the screen (counter of the NPC-name illustrator = -1)
// Leaf: ?HideScreenshotMessage@CPlayerGui@@QAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004379F0, 14 bytes.
// PDrawNPCName +0x248; CDrawNPCName::HideScreenshotMessage is expanded here. Sister rows: ShowScreenshotMessage 0x004379E0.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_SCREENSHOTMESSAGE
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HIDESCREENSHOTMESSAGE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawNPCName.h"

void CPlayerGui::HideScreenshotMessage()
{
    PDrawNPCName->HideScreenshotMessage();
}
