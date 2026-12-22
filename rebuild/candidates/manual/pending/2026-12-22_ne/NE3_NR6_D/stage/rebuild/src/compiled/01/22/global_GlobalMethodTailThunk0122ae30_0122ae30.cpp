// GlobalMethodTailThunk_0122ae30() -- the exit-time destruction of the static CSalOpenAL object at 0x0143BDB0: `mov ecx,offset object ; jmp ~CSalOpenAL`
// Leaf: ?GlobalMethodTailThunk_0122ae30@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AE30, registered with atexit by the static initialiser 0x01224BC0.
// The object's data name and type are descriptive and stay as they are; its class is that of the destructor 0x00C56370.
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOpenAL.h"
struct AutoTinyThunkTarget;
extern AutoTinyThunkTarget g_AutoTinyThunkObject_0143bdb0;
void __fastcall GlobalMethodTailThunk_0122ae30()
{
    reinterpret_cast<CSalOpenAL&>(g_AutoTinyThunkObject_0143bdb0).CSalOpenAL::~CSalOpenAL();
}
