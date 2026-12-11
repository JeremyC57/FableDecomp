#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VSYNC_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST_POPBACK
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_MEMBERS
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_PENDINGQUERY
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_STATICS
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_ONPOSTSWAPSCREENS
#define private private: friend int main(); friend int exercise(int, long); private
#include "engine/CVsyncCallbackTimer.h"
#undef private
#define FABLE_RETAIL_D3D9_EVENT_QUERY
#include "engine/IDirect3DDevice9.h"

#ifndef FABLE_TEST_LINK_SUBJECT
#include "009f73c0.cpp"
#endif

std::_List_iterator_base::_List_iterator_base(std::_List_node_base* p) : _M_node(p) {}
void std::_List_iterator_base::_M_incr() { _M_node = _M_node->_M_next; }
void std::_List_iterator_base::_M_decr() { _M_node = _M_node->_M_prev; }
bool std::_List_iterator_base::operator!=(const _List_iterator_base& rhs) const { return _M_node != rhs._M_node; }

volatile CVsyncCallbackTimer::CGPUInfoBlock CVsyncCallbackTimer::GPUBlocks[2];
volatile long CVsyncCallbackTimer::LatestBlockIndex;
double CVsyncCallbackTimer::CPUTimeStamp;
double CVsyncCallbackTimer::CPUPrevTimeStamp;
long CVsyncCallbackTimer::CPUFrameCount;
#define CHECK(x) do { if (!(x)) { printf("check failed at line %d\n", __LINE__); return 1; } } while (0)
static double next_time;
double __fastcall GFGetTime() { return ++next_time; }

struct Query : IDirect3DQuery9 {
    int retries;
    long completion;
    long issue_result;
    int polls, issues, bad_calls;
    Query() : retries(0), completion(0), issue_result(0), polls(0), issues(0), bad_calls(0) {}
    long __stdcall QueryInterface(const _GUID&, void**) { return -1; }
    unsigned long __stdcall AddRef() { return 1; }
    unsigned long __stdcall Release() { return 1; }
    long __stdcall GetDevice(IDirect3DDevice9**) { return -1; }
    D3DQUERYTYPE __stdcall GetType() { return D3DQUERYTYPE_EVENT; }
    unsigned long __stdcall GetDataSize() { return 0; }
    long __stdcall Issue(unsigned long flags) {
        if (flags != D3DISSUE_END) ++bad_calls;
        ++issues;
        return issue_result;
    }
    long __stdcall GetData(void* data, unsigned long size, unsigned long flags) {
        if (data || size || flags != D3DGETDATA_FLUSH) ++bad_calls;
        ++polls;
        if (retries > 0) { --retries; return 1; }
        return completion;
    }
};

struct Device {
    void** table;
    Query* query;
    long result;
    int creations, bad_calls;
};
static long __stdcall CreateQuery(Device* dev, D3DQUERYTYPE type, IDirect3DQuery9** query)
{
    ++dev->creations;
    if (type != D3DQUERYTYPE_EVENT) ++dev->bad_calls;
    if (!dev->result) *query = dev->query;
    return dev->result;
}
static int clears;
void CVsyncCallbackTimer::ClearAllQueries()
{
    ++clears;
    while (PendingQueories.size()) PendingQueories.pop_back();
    while (FreeQueoryObjects.size()) FreeQueoryObjects.pop_back();
}
static CVsyncCallbackTimer::CPendingQuery record(Query* query, long frame)
{
    CVsyncCallbackTimer::CPendingQuery value = {query, frame, 20.0 + frame};
    return value;
}
int exercise(int scenario, long index)
{
    CVsyncCallbackTimer t;
    Query older, newer, unused;
    void* slots[119] = {0};
    slots[118] = (void*)&CreateQuery;
    Device device = {slots, &unused, scenario == 1 ? -1 : 0, 0, 0};
    t.SetDevice((IDirect3DDevice9*)&device);
    t.PendingFrame = 10;
    t.FinishedFrame = 2;
    t.LatestBlockIndex = index;
    t.CPUTimeStamp = 6; t.CPUPrevTimeStamp = 5; t.CPUFrameCount = 4;
    for (int i = 0; i != 2; ++i) {
        t.GPUBlocks[i].GPUTimeStamp = 10 + i; t.GPUBlocks[i].GPUPrevTimeStamp = -1;
        t.GPUBlocks[i].GPUFrameCount = 20 + i; t.GPUBlocks[i].Locked = 3 + i;
    }
    if (scenario >= 2) {
        t.PendingQueories.push_front(record(&older, 40));
        if (scenario == 3) older.retries = 2;
        if (scenario == 4) older.completion = -1;
        if (scenario == 5) {
            t.PendingQueories.push_front(record(&newer, 41));
            newer.issue_result = -1;
        }
        if (scenario == 6) t.FreeQueoryObjects.push_front(record(&unused, 11));
    }
    next_time = 100; clears = 0;
    t.OnPostSwapScreens();
    CHECK(t.PendingFrame == 11);
    CHECK(t.CPUTimeStamp == 102 && t.CPUPrevTimeStamp == 6 && t.CPUFrameCount == 5);
    CHECK(t.GPUBlocks[index].GPUTimeStamp == 101 && t.GPUBlocks[index].GPUPrevTimeStamp == 10 + index);
    CHECK(t.GPUBlocks[index].GPUFrameCount == 21 + index && t.GPUBlocks[index].Locked == 3 + index);
    CHECK(t.GPUBlocks[1-index].GPUTimeStamp == 11 - index && t.GPUBlocks[1-index].GPUFrameCount == 21-index);
    CHECK(device.creations == (scenario < 2) && !device.bad_calls);
    CHECK(!older.bad_calls && !newer.bad_calls && !unused.bad_calls);
    CHECK(older.polls == (scenario < 2 ? 0 : scenario == 3 ? 3 : 1));
    CHECK(t.FinishedFrame == (scenario < 2 || scenario == 4 ? 2 : scenario == 5 ? 41 : 40));
    CHECK(clears == (scenario == 4));
    if (scenario == 1 || scenario == 4) {
        CHECK(t.PendingQueories.size() == 0 && t.FreeQueoryObjects.size() == 0);
    } else {
        Query* expected = scenario == 0 ? &unused : scenario == 5 ? &newer : &older;
        CHECK(expected->issues == 1 && t.PendingQueories.size() == 1);
        CHECK(t.PendingQueories.back().Query == expected);
        if (scenario >= 2) CHECK(t.PendingQueories.back().Frame == t.FinishedFrame);
        CHECK(t.FreeQueoryObjects.size() == (scenario == 5 || scenario == 6));
    }
    return 0;
}
int main()
{
    for (int scenario = 0; scenario != 7; ++scenario)
        for (long i = 0; i != 2; ++i) if (exercise(scenario, i)) return 1;
    puts("009f73c0_TEST PASS"); return 0;
}
