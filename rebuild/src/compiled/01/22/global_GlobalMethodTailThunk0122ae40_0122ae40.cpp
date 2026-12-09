// Leaf: ?GlobalMethodTailThunk_0122ae40@@YIXXZ
// atexit destructor thunk of the static at 0x0143BF88: `mov ecx,0143BF88h ; jmp 0x00C3E4C0`.
// Binder port (run e4c0, agent NFB20 2026-12-09, R-NFB19-2): the jump target 0x00C3E4C0 is spelt ??1CSalSwBuffer@@UAE@XZ (was the
//   stand-in ?Invoke_00c3e4c0@AutoTinyThunkTarget@@QAEXXZ). The static keeps its landed spelling (its respell is step 03 of the wave),
//   so it is viewed as the buffer through a cast.
#include "engine/CSalSwBuffer.h"
struct AutoTinyThunkTarget;
extern AutoTinyThunkTarget g_AutoTinyThunkObject_0143bf88;
void __fastcall GlobalMethodTailThunk_0122ae40()
{
    reinterpret_cast<CSalSwBuffer*>(&g_AutoTinyThunkObject_0143bf88)->CSalSwBuffer::~CSalSwBuffer();
}
