// CStreamCompletionQueue::CStreamCompletionQueue(CSoundEventManager* owner) -- its handler at +4, the worker that serves the handler at +0xC, and the owner
// Leaf: ??0CStreamCompletionQueue@@QAE@PAUCSoundEventManager@@@Z
// The handler is a polymorphic link {vptr, owner} at +4; the worker at +0x0c is constructed from its address; the owner stands
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26E90, length 45 bytes (+ int3 padding).
// Callee: the EH-framed worker constructor @ 0x00C27070 (takes the link's address; it builds a
// critical section @ 0x00C1C810 and more). Vtables (script module, no RTTI, named by address):
// 0x012B4030 = this class, 0x012B402C = the link member at +4 (inline constructor storing the
// owner at +8). No base constructor call. `this`'s vtable is stored first, then the members in
// declaration order; the owner is kept in edi for the final store at +0x3c. The twin @ 0x00C26A30
// is the same shape with vtables 0x012B401C / 0x012B4018 and worker @ 0x00C26C10.
// The manifest label "CConsoleVariable::CConsoleVariable" is propagated and rejected.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??0CVtable_012b4030@@QAE@PAX@Z. The class is that of libpk/CStreamQueues.h: the link at +0x04 is the landed handler
//   CStreamCompletionHandler, and the worker CStreamRequestWorker takes the handler's interface.
#include "libpk/CStreamQueues.h"

CStreamCompletionQueue::CStreamCompletionQueue(CSoundEventManager* owner)
    : m_handler(owner), m_worker(&m_handler), m_pOwner(owner)
{
}
