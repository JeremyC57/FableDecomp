// 00c4e2f0 CCodaEAX::CreateEAXListener
// Leaf: ?CreateEAXListener@CCodaEAX@@AAEHXZ
// GameCODA 2.10 CodaEAX.obj (SDK symbol, Codex pass 30): the software-EAX context allocates its translation listener.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4E2F0, 91 bytes, /EHsc. `new` goes through the CCodaObjectBase class operator
// (CodaMalloc @ 0x00C3C360, 0x4f0 bytes = sizeof(CEAXListener)); `push 1` is EAX1, the EAXVERSION argument of the listener
// constructor @ 0x00C604E0; the result is stored in m_pEAXListener (+0xe4, released by 0x00C4E2D0). EH state 0 covers the
// constructor call; its funclet (0x012160C0, which includes this file) hands the block to the class operator delete
// (0x00C33100, `jmp CodaFree`).
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::CreateEAXListener()
{
    m_pEAXListener = new CEAXListener(EAX1);
    return 0;
}
