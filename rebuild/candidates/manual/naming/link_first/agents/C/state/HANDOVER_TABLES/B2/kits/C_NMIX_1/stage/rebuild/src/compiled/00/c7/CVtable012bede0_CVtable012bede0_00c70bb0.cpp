// CSalRenderHrtfSSE2::~CSalRenderHrtfSSE2() -- nothing of its own: stores the class table and goes on to the base destructor
// Leaf: ??1CSalRenderHrtfSSE2@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70BB0, 11 bytes, slot 0 (through its deleting destructor) of the class table 0x012BEDE0. The deleting destructor calls the destructor instead of having it in line, hence /Ob1.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 2 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C701D0.
// Callees: CSalRender::~CSalRender 0x00C6E630.
// Flags: /Ob1
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfSSE2.h"
CSalRenderHrtfSSE2::~CSalRenderHrtfSSE2()
{
}
