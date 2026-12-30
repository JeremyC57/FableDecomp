// CTCCameraPointDefinitionBase::StatRegisterClass() -- Clear the camera state flag.
// Leaf: ?StatRegisterClass@CTCCameraPointDefinitionBase@@SIXXZ
// Identity: descriptive. Only true caller004ee281 resets during level transition; read0075d8f0 gates camera-point activation. Existing descriptive global spelling retained. Original function name/scope unproven; descriptive namespace/free-function spelling. Propagated $E2 label is not an atexit destructor: own callers use it at runtime.
// Layout: one global boolean, no receiver.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_STATREGISTERCLASS_ONE
#include "engine/CTCCameraPointGeneralCase.h"
extern bool g_cameraPointsEnabled;                       // 0x013BAD7C

void __fastcall CTCCameraPointDefinitionBase::StatRegisterClass()
{
    g_cameraPointsEnabled = false;
}