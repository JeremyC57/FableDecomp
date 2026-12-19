// CPlayerGui::GetPerceivedThings(vector<const CThing*>&) -- forward to the perceivers drawer through the counted pointer PDrawPerceivers (+0x1B8)
// Leaf: ?GetPerceivedThings@CPlayerGui@@QAEXAAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00437910, 11 bytes: `mov ecx,[ecx+1B8h] ; jmp 0x0064D3A5` (the reference passes through).
// CX1 (link-first group 1): moved off its pad forwarder stand-in onto the shared engine/CPlayerGui.h (the defines of the same-shape
//   neighbour 0x004378F0 AddPerceivingThing; opt-in FABLE_RETAIL_CPLAYERGUI_GETPERCEIVEDTHINGS) and engine/NPlayerGui_CDrawPerceivers.h.
//   Name: Ego_r.pdb 0x0044A5B0 + FableWin.pdb 0x01A800B0; the retail run AddPerceivingThing 0x004378F0, RemovePerceivingThing 0x00437900,
//   this row, AddRenownChange 0x00437920 is the Ego_r run 0x0044A590, 0x0044A5A0, 0x0044A5B0, 0x0044A5C0. The callee 0x0064D3A5 is
//   Ego_r.pdb / FableWin.pdb NPlayerGui::CDrawPerceivers::GetPerceivedThings (same parameter).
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
#define FABLE_RETAIL_CPLAYERGUI_PERCEIVERS
#define FABLE_RETAIL_CPLAYERGUI_GETPERCEIVEDTHINGS
#define FABLE_RETAIL_TRAP_PERCEIVED_THINGS_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"

#include "engine/NPlayerGui_CDrawPerceivers.h"

void CPlayerGui::GetPerceivedThings(std::vector<const CThing*>& things)
{
    PDrawPerceivers->GetPerceivedThings(things);
}
