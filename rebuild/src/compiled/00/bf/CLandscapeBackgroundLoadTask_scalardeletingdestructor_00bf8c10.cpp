// CLandscapeBackgroundLoadTask::`scalar deleting destructor'(unsigned int flags) -- delete the owned request object (+0, its virtual slot 0 with 1), release the file-block request (+8) from the block manager (+4, 0x00BE0400) when it was issued (+0xe), then free this task through the landscape memory manager (engine 0x01436EA8 -> +0x6b0, FreeVirtual @ 0x00BD9B90) for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF8C10, length 80 bytes.
// Leaf: ??_GCLandscapeBackgroundLoadTask@@QAEPAXI@Z
// Shape: no vtable (a non-polymorphic class with its own `operator delete`), `this` in esi, `ret 4`.
#include "engine/CLandscapeBackgroundLoadTask.h"

void KillLoadTask_00bf8c10(CLandscapeBackgroundLoadTask* task)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete task;
}