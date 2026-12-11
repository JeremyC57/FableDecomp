// Leaf: ?OnPostSwapScreens@CVsyncCallbackTimer@@QAEXXZ
// Flags: /O2 /Oy /W3
#pragma optimize("", off)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER
#define FABLE_RETAIL_STLP_MICROTHREAD_MALLOC_PASS30
#define FABLE_RETAIL_STLP_DISTANCE_CATEGORY_DISPATCH
// The placement-new owner at 00405C10 is external in this translation unit.
#ifdef _MSC_VER
#define __PLACEMENT_NEW_INLINE
void* __cdecl operator new(unsigned int, void*);
#endif
#define FABLE_RETAIL_STLP_VSYNC_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST_POPBACK
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_PENDINGQUERY
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_STATICS
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_MEMBERS
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_ONPOSTSWAPSCREENS
#include "engine/CVsyncCallbackTimer.h"
#define FABLE_RETAIL_D3D9_EVENT_QUERY
#include "engine/IDirect3DDevice9.h"
#include "engine/GFGetTime.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void CVsyncCallbackTimer::OnPostSwapScreens()
{
    unsigned long get_data_flag = D3DGETDATA_FLUSH;
    bool device_lost = false;
    while (PendingQueories.size() > 0) {
        long res = PendingQueories.back().Query->GetData(0, 0, get_data_flag);
        if (res == 0) {
            long ps = PendingQueories.size();
            long fs = FreeQueoryObjects.size();
            FinishedFrame = PendingQueories.back().Frame;
            FreeQueoryObjects.push_back(PendingQueories.back());
            PendingQueories.pop_back();
        } else if (res == 1) {
            Sleep(0);
        } else {
            ClearAllQueries();
            device_lost = true;
            break;
        }
    }
    if (!device_lost) {
        if (FreeQueoryObjects.size() == 0) {
            CPendingQuery query;
            long res = Device->CreateQuery(D3DQUERYTYPE_EVENT, &query.Query);
            if (res == 0)
                FreeQueoryObjects.push_back(query);
        }
        if (FreeQueoryObjects.size() > 0) {
            CPendingQuery new_query = FreeQueoryObjects.back();
            FreeQueoryObjects.pop_back();
            long issue_res = new_query.Query->Issue(D3DISSUE_END);
            // The debug build reports a failed Issue through CDebugManager::D3DError.
            PendingQueories.push_front(new_query);
        }
    }
    ++PendingFrame;
    GPUBlocks[LatestBlockIndex].GPUPrevTimeStamp = GPUBlocks[LatestBlockIndex].GPUTimeStamp;
    GPUBlocks[LatestBlockIndex].GPUTimeStamp = GFGetTime();
    ++GPUBlocks[LatestBlockIndex].GPUFrameCount;
    CPUPrevTimeStamp = CPUTimeStamp;
    CPUTimeStamp = GFGetTime();
    ++CPUFrameCount;
}
