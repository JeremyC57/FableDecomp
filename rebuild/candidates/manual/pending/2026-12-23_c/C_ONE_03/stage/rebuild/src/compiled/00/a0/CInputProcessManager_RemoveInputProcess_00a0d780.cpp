// CInputProcessManager::RemoveInputProcess(CInputProcessBase* process) -- unlink the process's list node (+8: owner, next, prev) from the manager's process list, first moving every registered list cursor that sits on it to its neighbour
// Leaf: ?RemoveInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0D780, length 132 bytes.
// Model: the list as the landed CInputProcessManager::AddInputProcess 0x00A0D4F0 (+4 first, +8 last, +0xc count, node at
// +8 of every process); +0x10 heads a chain of live cursors (forward position +4, backward position +8, next cursor
// +0x10) that iterate the list while processes run, so removing the current node steps them to next / prev.
// Callers: CAInputProcess::RemoveFromInterface 0x00A0D2D0 (landed). Shape: the node address in eax, the cursor in edx;
// each cursor test is `pos == node && pos` (the redundant null test survives); the final clears store next, prev, owner.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CLINKEDLISTPOSITION
#include "engine/CAInputProcess.h"
struct SProcessCursor {                            // a live iteration over the process list
    unsigned char   _pad00[4];
    CLinkedListPosition*   m_pForward;                    // +0x04
    CLinkedListPosition*   m_pBackward;                   // +0x08
    unsigned char   _pad0c[4];
    SProcessCursor* m_pNextCursor;                 // +0x10
};
class CInputProcessManager { public:
    virtual void v00();
    CLinkedListPosition*   m_pFirst;                      // +0x04
    CLinkedListPosition*   m_pLast;                       // +0x08
    long            m_count;                       // +0x0c
    SProcessCursor* m_pCursors;                    // +0x10
    protected: void RemoveInputProcess(CAInputProcess& process);
};

void CInputProcessManager::RemoveInputProcess(CAInputProcess& process)
{
    CLinkedListPosition* node = &process.InputProcessListPos;
    for (SProcessCursor* cursor = m_pCursors; cursor; cursor = cursor->m_pNextCursor) {
        if (cursor->m_pForward == node && cursor->m_pForward)
            cursor->m_pForward = node->Next;
        if (cursor->m_pBackward == node && cursor->m_pBackward)
            cursor->m_pBackward = node->Previous;
    }
    if (m_pFirst == node)
        m_pFirst = node->Next;
    if (m_pLast == node)
        m_pLast = node->Previous;
    if (node->Previous)
        node->Previous->Next = node->Next;
    if (node->Next)
        node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->Data = 0;
    --m_count;
}
