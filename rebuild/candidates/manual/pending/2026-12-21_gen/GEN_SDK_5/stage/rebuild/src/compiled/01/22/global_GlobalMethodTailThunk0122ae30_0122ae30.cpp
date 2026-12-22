// GlobalMethodTailThunk_0122ae30() -- the exit-time destruction of g_OpenAL: `mov ecx,offset object ; jmp ~CSalOpenAL`
// Leaf: ?GlobalMethodTailThunk_0122ae30@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AE30.
// Name: the object: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?g_OpenAL@@3VCSalOpenAL@@A.
// Registered with atexit by the static initialiser 0x01224BC0.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOpenAL.h"

void __fastcall GlobalMethodTailThunk_0122ae30()
{
    g_OpenAL.CSalOpenAL::~CSalOpenAL();
}
