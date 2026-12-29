// CSalRenderHrtfMMX::~CSalRenderHrtfMMX() -- nothing of its own: stores the class table and goes on to the base destructor
// Leaf: ??1CSalRenderHrtfMMX@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C701D0, 11 bytes, slot 0 (through its deleting destructor) of the class table 0x012BEDCC. The deleting destructor calls the destructor instead of having it in line, hence /Ob1.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 2 instructions, all the same.
// Callees: CSalRender::~CSalRender 0x00C6E630.
// Flags: /Ob1
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfMMX.h"
CSalRenderHrtfMMX::~CSalRenderHrtfMMX()
{
}
