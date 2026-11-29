// CPlayerGui::IsOpen() const -- the GUI is open unless its mode is 1
// Leaf: ?IsOpen@CPlayerGui@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004374F0. Names: Ego_r.pdb / FableWin.pdb ?IsOpen@CPlayerGui@@QBE_NXZ (declared under
//   engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26; reads GuiMode +0x294 (_MEMBERS)).
// HP14 (2026-11-29, item 3, RHP12-3): was the flat stand-in T::HasPhysicsMesh (count +0x294 != 1); the class from engine/CPlayerGui.h.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"

bool CPlayerGui::IsOpen() const
{
    return GuiMode != 1;
}
