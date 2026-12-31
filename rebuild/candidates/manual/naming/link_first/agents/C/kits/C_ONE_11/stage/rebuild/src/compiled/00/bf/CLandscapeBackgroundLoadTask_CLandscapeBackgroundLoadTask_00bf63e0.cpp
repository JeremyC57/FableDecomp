// Leaf: ??1CLandscapeBackgroundLoadTask@@QAE@XZ
// CLandscapeBackgroundLoadTask::~CLandscapeBackgroundLoadTask() -- delete the owned request object (+0, its virtual slot 0 with 1) and release the file-block request (+8) from the block manager (+4, 0x00BE0400) when it was issued (+0xe)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF63E0, length 48 bytes.
// Callees: the owner's deleting destructor (slot 0), CEngineStaticMapFileBlockManager::ReleaseRequest @ 0x00BE0400. The 0x00BF8C10 deleting destructor (agent53) inlines this body. Shape: no vtable (a non-polymorphic 16-byte task), `this` in esi, `ret`.
#include "engine/CLandscapeBackgroundLoadTask.h"

// Fidelity: scaffolding, not retail: makes the compiler write the pick-any destructor of the header; internal to this TU, never called.
namespace { void DestroyLoadTask(CLandscapeBackgroundLoadTask* task) { task->~CLandscapeBackgroundLoadTask(); } }
