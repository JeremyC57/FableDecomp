// CSalOutputKS::NotifyProc(void* parameter) -- the KS output's notify thread: wait on the frame events plus the terminate event; each signalled frame
//   event takes one frame off the queued count under the frame-count mutex; the terminate event (index m_nFrames) ends the thread (returns 0)
// Leaf: ?NotifyProc@CSalOutputKS@@CGKPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5E330, 96 bytes, private static `__stdcall`, `ret 4`. Callees: WaitForMultipleObjects (IAT 0x0143FEC8,
//   held in ebx), EnterCriticalSection / LeaveCriticalSection (IAT 0x0143FE0C / 0x0143FE10) on m_mutexFrameCount (+0x44 its CRITICAL_SECTION).
// New manifest row (missing-code inventory, kit MC3_CALLBACK_1): no manifest line held it; CSalOutputKS::CreateBuffer 0x00C5E650 starts it as the
//   notify thread (code pointer). Name: the exact GameCODA 2.10 SDK symbol (descriptive_names.tsv one-source:gamecoda-sdk, NF498); declared by
//   engine/CSalOutputKS.h. Layout: m_pEventTable +0x18, m_nFrames +0x20, m_nFrameCount +0x24, m_mutexFrameCount +0x40 (header).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#include "engine/CSalOutputKS.h"
extern "C" __declspec(dllimport) DWORD __stdcall WaitForMultipleObjects(DWORD count, const HANDLE* handles, BOOL waitAll, DWORD milliseconds);   // IAT 0x0143FEC8

unsigned long __stdcall CSalOutputKS::NotifyProc(void* parameter)
{
    CSalOutputKS* output = (CSalOutputKS*)parameter;
    while (WaitForMultipleObjects(output->m_nFrames + 1, output->m_pEventTable, 0, 0xFFFFFFFF) != output->m_nFrames) {
        if (output->m_nFrameCount) {
            output->m_mutexFrameCount.Enter();
            --output->m_nFrameCount;
            output->m_mutexFrameCount.Leave();
        }
    }
    return 0;
}
