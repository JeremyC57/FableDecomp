// CEngineComponent::~CEngineComponent() -- clear the global pointer that the component is registered under
// Leaf: ??1CEngineComponent@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B59730, 20 bytes; stores the class table 0x012A2544.
// Name: Ego_r.pdb 0x009C59F0, FableWin.pdb 0x02CB6AA0 (virtual).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINECOMPONENT
#include "engine/CEngineComponent.h"

// The constructor 0x00B59710; its row includes this file, so that both functions of the class are written in one unit, as the inline destructor in the
// deleting destructor 0x00B59780 asks for.
CEngineComponent::CEngineComponent()
    : GlobalPointerAddress(0), RenderEnabled(true), KeepAlive(false)
{
}

CEngineComponent::~CEngineComponent()
{
    if (GlobalPointerAddress)
        *GlobalPointerAddress = 0;
}
