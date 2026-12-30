// Leaf: ?SetupEnableConsoleVariable@CEngineComponent@@QAEXXZ
// public: void __thiscall CEngineComponent::SetupEnableConsoleVariable(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59760.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT_SETUPENABLECONSOLEVARIABLE_ONE
#include "rebuild_abi.h"
// CEngineComponent::SetupEnableConsoleVariable @ 0x00b59760
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CEngineComponent.h"
void CEngineComponent::SetupEnableConsoleVariable()
{
    GetConsoleEnableFunctionName();   // the returned string is destroyed at once
}
