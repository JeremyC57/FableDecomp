// CInputProcessManager::AddInputProcess(CAInputProcess&) -- put a process at the end of the list
// Leaf: ?AddInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0D4F0. Name: FableWin.pdb and Ego_r.pdb.
// Shape: the list function is expanded in Fable.exe.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CLINKEDLISTPOSITION
#define FABLE_RETAIL_EXPRESSION_FRAME
class CEnginePrimitivePrepareInfo;
#include "engine/CAInputProcess.h"
#include "engine/CInputProcessManager.h"
inline void CLinkedList<CAInputProcess>::InsertAtTail(CAInputProcess* data, CLinkedListPosition* position)
{
    position->Next = 0;
    position->Previous = Tail;
    position->Data = data;
    if (Tail)
        Tail->Next = position;
    Tail = position;
    if (!Head)
        Head = position;
    ++NoEntries;
}
void CInputProcessManager::AddInputProcess(CAInputProcess& process)
{
    InputProcessList.InsertAtTail(&process, &process.InputProcessListPos);
}
