// Behaviour test for CLandscapeBackgroundTreeNode::StartPatchLoadTask (0x00BF65B0), compiled from the row itself over the shared headers: the task is
// allocated through GPLandscapeRenderer's memory manager with this node as owner (16 bytes), filled as the ctor says (no split branch,
// the block manager, the file block position, the LOD and the patch flag), the block request goes to the manager with the
// low_priority flag, the task is marked BlockLoading and the call returns true; when the allocation fails nothing is requested,
// AsyncLoadTask is 0 and the call returns false.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNode_StartPatchLoadTask_00bf65b0.cpp"
#undef private
#undef protected

namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }
static double g_taskStore[4], g_rendererStore[0x6b8 / 8], g_nodeStore[0xE8 / 8];
static bool g_allocFails;
static long g_allocSize, g_reqPos, g_reqSize, g_allocCalls, g_reqCalls;
static CMovableResource* g_owner;
static bool g_reqPrio;
static CEngineStaticMapFileBlockManager* g_reqThis;
void* CEngineLandscapeMemoryManager::AllocVirtual(long size, CMovableResource* owner)
{ ++g_allocCalls; g_allocSize = size; g_owner = owner; if (g_allocFails) return 0; memset(g_taskStore, 0xAB, sizeof(g_taskStore)); return g_taskStore; }
void CEngineStaticMapFileBlockManager::AddRequest(long block, long size, bool low_priority)
{ ++g_reqCalls; g_reqThis = this; g_reqPos = block; g_reqSize = size; g_reqPrio = low_priority; }
static int Fail(int k) { printf("00bf65b0_TEST FAIL %d\n", k); return 1; }

int main()
{
    CEngineLandscapeRenderer* renderer = (CEngineLandscapeRenderer*)g_rendererStore;
    renderer->MemoryManager = (CEngineLandscapeMemoryManager*)0x5000;
    NEngineInternal::GPLandscapeRenderer = renderer;
    CEngineStaticMapFileBlockManager* manager = (CEngineStaticMapFileBlockManager*)0x6000;
    CLandscapeBackgroundTreeNode* n = (CLandscapeBackgroundTreeNode*)g_nodeStore;
    memset(g_nodeStore, 0, sizeof(g_nodeStore));
    n->FileBlockPos = 0x100; n->FileBlockSize = 0x80;
    for (int b = 0; b < 8; ++b) { n->LODLoadInfo[b].FileBlockPos = 0x1000 * (b + 1); n->LODLoadInfo[b].FileBlockSize = 0x10 * (b + 1); }
    if (!n->StartPatchLoadTask(3, manager, true)) return Fail(1);
    CLandscapeBackgroundLoadTask* t = n->AsyncLoadTask;
    if (t != (CLandscapeBackgroundLoadTask*)g_taskStore || g_allocSize != 16 || g_owner != (CMovableResource*)n) return Fail(2);
    if (t->LoadingTree || t->FileBlockManager != manager || t->FileBlockPos != 0x4000 || t->LOD != 3 || !t->IsPatchLoadTask || !t->BlockLoading) return Fail(3);
    if (g_reqCalls != 1 || g_reqThis != manager || g_reqPos != 0x4000 || g_reqSize != 0x40 || !g_reqPrio) return Fail(4);
    if (!n->StartPatchLoadTask(7, manager, false) || g_reqPrio || g_reqPos != 0x8000 || n->AsyncLoadTask->LOD != 7) return Fail(5);
    g_allocFails = true; g_reqCalls = 0;
    if (n->StartPatchLoadTask(0, manager, true) || n->AsyncLoadTask || g_reqCalls) return Fail(6);
    printf("00bf65b0_TEST PASS\n");
    return 0;
}
