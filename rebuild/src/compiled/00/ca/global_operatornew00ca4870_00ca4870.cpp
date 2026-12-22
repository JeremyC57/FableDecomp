// CCritSec::~CCritSec() -- delete the critical section
// Leaf: ??1CCritSec@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA4870.
// Name: DirectShow base classes, wxutil.h: `~CCritSec() { DeleteCriticalSection(&m_CritSec); }` (inline there, emitted out of line).

#define FABLE_RETAIL_CCRITSEC_DTOR
#include "engine/CBaseVideoRenderer.h"

#pragma inline_depth(0)
namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void Destroy(CCritSec* object) { object->CCritSec::~CCritSec(); }
}
#pragma inline_depth()
