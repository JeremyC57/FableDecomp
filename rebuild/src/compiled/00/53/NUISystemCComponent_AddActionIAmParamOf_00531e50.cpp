// NUISystem::CComponent::AddActionIAmParamOf(CCountedPointer<CAction>&) -- remember an action that takes this component as a parameter
// Leaf: ?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Retail 0x00531E50, 63 bytes, ret 4. CComponent vftable slot 96 (Ego_r + FableWin). An inline STLport list::push_back onto
// ActionsIAmParamOf (+0xE0): the 16-byte node from malloc (the CRT import thunk 0x00BFEA0E), the counted pointer copied in (count
// incremented), linked before the head.
// PRIORITY def20 (DEF19): was a row-local model (the counted pointer spelled as a struct, AAU); now the shared
// engine/NUISystem_CComponent.h with the add-only opt-in FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF (Ego_r's member type).
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::AddActionIAmParamOf(CCountedPointer<NUISystem::CAction>& action)
{
    ActionsIAmParamOf.push_back(action);
}
