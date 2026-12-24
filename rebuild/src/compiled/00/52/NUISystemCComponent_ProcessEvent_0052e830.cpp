// NUISystem::CComponent::ProcessEvent(EEvent) -- does nothing
// Leaf: ?ProcessEvent@CComponent@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E830, 3 bytes, thiscall; slot 1 of the CObserver part of 17 class tables, CComponent's 0x01246064 among them.
// Name: Ego_r.pdb and FableWin.pdb. Was a method of a class named after the address.
#define FABLE_RETAIL_CUIINTERFACE
#define FABLE_RETAIL_COBSERVER
#define FABLE_RETAIL_CACTIONPARAM
#include "engine/NUISystem_CComponent.h"

void NUISystem::CComponent::ProcessEvent(NUISystem::EEvent)
{
}
