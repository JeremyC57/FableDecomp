// CEngineCamera::CEngineCamera(bool buildDebugScript) -- engine camera constructor: CEngineComponent base, vtable, member defaults; with the flag set it builds (and drops) a local eight-entry debug script array
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B31700, 151 bytes (+9 int3), __fastcall, ret 4, returns `this`.
// Leaf: ??0CEngineCamera@@QAE@_N@Z
// The catalog label (CAnimInit::Clear) is propagated: the vtable stored here, 0x012A12A4, is
// CEngineCamera's (rtti-vtables.tsv), the body returns `this` and both callers (0x00B26614, 0x00B2781A)
// construct the camera.
// Callees: CEngineComponent::CEngineComponent 0x00B59710 (vptr, a dword, two flags), CConsoleCommandParameters::AddParameterType
// 0x009EBD90, free 0x00BFEA14.
// Layout: engine/CEngineCamera.h (retail branch): the DebugScript array is 12 bytes, CurrentDebugScriptElement and DebugScriptRunning
// sit at +0x214 / +0x218. The unit also holds the class's implicit destructor (0x00B2AA50) and its deleting destructor (0x00B31C70).
// Shape: the embedded CEngineCameraDesc and the DebugScript array have inline constructors (the byte at
// desc+0x68 and the three array words are stored right after the vtable); the scalar defaults are body
// assignments in source order (both viewport overrides -1, the camera/window pointers, the debug state).
// The flag branch holds a local console command parameter list (three zero words at [esp+0Ch]) filled by eight AddParameterType(float)
// calls -- the constant temporary is re-stored every iteration in the dead flag argument slot -- and its
// inline destructor frees the storage when it is non-null.
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERADESC_DEFAULT_CTOR_PASS26
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CEngineCamera.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE
#include "engine/CConsoleCommandBase.h"

CEngineCamera::CEngineCamera(bool buildDebugScript)
{
    ConsoleOverrideViewPortWidth = -1;
    ConsoleOverrideViewPortHeight = -1;
    GameCamera = 0;
    GameWindow = 0;
    DebugScriptRunning = false;
    CurrentDebugScriptElement = 0;
    if (buildDebugScript) {
        CConsoleCommandParameters params;
        for (long i = 0; i < 8; ++i)
            params.AddParameterType(GENERIC_VAR_FLOAT);
    }
}
