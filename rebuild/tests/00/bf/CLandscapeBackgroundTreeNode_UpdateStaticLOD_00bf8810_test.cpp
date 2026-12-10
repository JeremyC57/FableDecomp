// Behaviour test for CLandscapeBackgroundTreeNode::UpdateStaticLOD (0x00BF8810), compiled from the row itself over the shared headers:
// no sub-patch load info -> SUCCESS; over the time budget -> LOADING before anything is touched; otherwise the camera update threshold
// is reset; a pending task's non-SUCCESS status is returned; an empty node starts a tree (FirstNonSplitBand 8) or patch (remapped band of
// LastBand) load task, preloading only when the bounding box is outside the camera frustum, then returns ProcessLoadTask's status for the
// desired band (FAILED when the start fails); a patch reloads as a tree below FirstNonSplitBand, at the remapped band when its LODBand
// differs, else SUCCESS; a split branch reloads as a patch once the band reaches FirstNonSplitBand, else combines both halves' results
// (FAILED over LOADING over SUCCESS). The callees are recorders; the sub-nodes are raw objects with a vtable whose slot 4 is IsPatch.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNode_UpdateStaticLOD_00bf8810.cpp"
#undef private
#undef protected

static double g_timer;
static long g_desired;
static int g_processCalls, g_treeCalls, g_patchCalls, g_timerCalls;
static long g_processBand, g_patchBand;
static double g_processTimeout;
static bool g_processPreload, g_treePreload, g_patchPreload, g_startResult;
static CEngineStaticMapFileBlockManager* g_seenManager;
static CLandscapeBackgroundTreeNode* g_statusNode[4];
static LS_LOADING_STATUS g_statusFor[4];
static LS_LOADING_STATUS g_processStatus;

double __fastcall GFGetFastSubFrameTimer() { ++g_timerCalls; return g_timer; }
long CLandscapeBackgroundTreeNode::GetDesiredLODBand() { return g_desired; }
LS_LOADING_STATUS CLandscapeBackgroundTreeNode::ProcessLoadTask(long band, double timeout, bool preload, CEngineStaticMapFileBlockManager* m)
{
    ++g_processCalls; g_processBand = band; g_processTimeout = timeout; g_processPreload = preload; g_seenManager = m;
    for (int i = 0; i < 4; ++i) if (g_statusNode[i] == this) return g_statusFor[i];
    return g_processStatus;
}
bool CLandscapeBackgroundTreeNode::StartTreeLoadTask(CEngineStaticMapFileBlockManager*, bool preload) { ++g_treeCalls; g_treePreload = preload; return g_startResult; }
bool CLandscapeBackgroundTreeNode::StartPatchLoadTask(long band, CEngineStaticMapFileBlockManager*, bool preload)
{ ++g_patchCalls; g_patchBand = band; g_patchPreload = preload; return g_startResult; }

struct FakeSubNode {                                 // slot 4 (+0x10) = IsPatch, as CLandscapeBackgroundSubNodeBase; the vptr alone is copied
    virtual void S0() {} virtual void S1() {} virtual void S2() {} virtual void S3() {}
    virtual bool IsPatch() = 0;
};
struct FakePatch : FakeSubNode { virtual bool IsPatch() { return true; } };
struct FakeBranch : FakeSubNode { virtual bool IsPatch() { return false; } };
CEngineCamera* NEngineInternal::GPCamera;

static double g_patchStore[0x120 / 8], g_branchStore[0x1D8 / 8], g_nodeStore[0xE8 / 8], g_cameraStore[552 / 8];
static FakePatch g_patchV; static FakeBranch g_branchV;
static CEngineStaticMapFileBlockManager* const kManager = (CEngineStaticMapFileBlockManager*)0x1234;

static void ResetNode(CLandscapeBackgroundTreeNode* n)
{
    memset(n, 0, 0xE8);
    n->HasSubPatchLoadInfo = true; n->FirstNonSplitBand = 8; n->LastBand = 5;
    for (int b = 0; b < 8; ++b) n->LODLoadInfo[b].OptimizedBandRemap = (unsigned char)(10 + b);
    n->BoundingBox.MinCoord.X = -1.0f; n->BoundingBox.MinCoord.Y = -1.0f; n->BoundingBox.MinCoord.Z = -1.0f;
    n->BoundingBox.MaxCoord.X = 1.0f; n->BoundingBox.MaxCoord.Y = 1.0f; n->BoundingBox.MaxCoord.Z = 1.0f;
    n->CameraUpdateThreshold.Radius = 99.0f; n->CameraUpdateThreshold.Center.X = 5.0f;
}
static void Reset()
{
    g_timer = 0.0; g_desired = 3; g_processCalls = g_treeCalls = g_patchCalls = g_timerCalls = 0; g_processBand = g_patchBand = -1;
    g_processPreload = g_treePreload = g_patchPreload = true; g_startResult = true; g_seenManager = 0; g_processStatus = LS_LOADING_STATUS_LOADING;
    for (int i = 0; i < 4; ++i) { g_statusNode[i] = 0; g_statusFor[i] = LS_LOADING_STATUS_SUCCESS; }
}
static void SetPlanes(float d)                       // four planes x <= d, -x <= d, y <= d, -y <= d (normal . p <= distance is inside)
{
    CEngineCamera* c = NEngineInternal::GPCamera;
    float n[4][3] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 } };
    for (int i = 0; i < 4; ++i) {
        c->FrustrumPlanes[i].Normal.X = n[i][0]; c->FrustrumPlanes[i].Normal.Y = n[i][1]; c->FrustrumPlanes[i].Normal.Z = n[i][2];
        c->FrustrumPlanes[i].Distance = d;
    }
}
static int Fail(int k) { printf("BACKGROUND_TREE_STATIC_LOD_TEST FAIL %d\n", k); return 1; }

int main()
{
    NEngineInternal::GPCamera = (CEngineCamera*)g_cameraStore;
    CLandscapeBackgroundTreeNode* n = (CLandscapeBackgroundTreeNode*)g_nodeStore;
    CLandscapeBackgroundPatch* patch = (CLandscapeBackgroundPatch*)g_patchStore;
    CLandscapeBackgroundSubNodeSplitBranch* branch = (CLandscapeBackgroundSubNodeSplitBranch*)g_branchStore;
    memcpy(patch, &g_patchV, 4); memcpy(branch, &g_branchV, 4);
    SetPlanes(5.0f);

    Reset(); ResetNode(n); n->HasSubPatchLoadInfo = false;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_SUCCESS || g_timerCalls) return Fail(1);
    Reset(); ResetNode(n); g_timer = 2.0;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING || n->CameraUpdateThreshold.Radius != 99.0f) return Fail(2);

    // empty node, no split band: tree load, inside the frustum -> not preloading; threshold reset; desired band stays 8
    Reset(); ResetNode(n);
    if (n->UpdateStaticLOD(1.5, true, kManager) != LS_LOADING_STATUS_LOADING) return Fail(3);
    if (n->CameraUpdateThreshold.Radius != 0.0f || n->CameraUpdateThreshold.Center.X != 0.0f) return Fail(4);
    if (g_treeCalls != 1 || g_treePreload || g_processCalls != 1 || g_processBand != 8 || g_processTimeout != 1.5 || !g_processPreload || g_seenManager != kManager) return Fail(5);
    // outside one plane -> preloading; start fails -> FAILED
    Reset(); ResetNode(n); SetPlanes(-2.0f); g_startResult = false;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_FAILED || !g_treePreload || g_processCalls) return Fail(6);
    SetPlanes(5.0f);
    // split band known: patch load at LastBand's remap, desired band from GetDesiredLODBand
    Reset(); ResetNode(n); n->FirstNonSplitBand = 2; g_processStatus = LS_LOADING_STATUS_SUCCESS;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_SUCCESS || g_patchCalls != 1 || g_patchBand != 15 || g_patchPreload || g_processBand != 3) return Fail(7);
    // pending task: LOADING returned at once; SUCCESS goes on
    Reset(); ResetNode(n); n->AsyncLoadTask = (CLandscapeBackgroundLoadTask*)1; g_processStatus = LS_LOADING_STATUS_LOADING;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING || g_processCalls != 1 || g_treeCalls) return Fail(8);

    // patch sub-node
    n->AsyncLoadTask = 0;
    Reset(); ResetNode(n); n->SubNode = (CLandscapeBackgroundSubNodeBase*)patch; n->FirstNonSplitBand = 2; patch->LODBand = 13;  // remap(3) = 13
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_SUCCESS || g_patchCalls || g_treeCalls || g_processCalls) return Fail(9);
    Reset(); ResetNode(n); n->SubNode = (CLandscapeBackgroundSubNodeBase*)patch; n->FirstNonSplitBand = 4;            // desired 3 < 4
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING || g_treeCalls != 1 || g_treePreload || g_processBand != 3) return Fail(10);
    Reset(); ResetNode(n); n->SubNode = (CLandscapeBackgroundSubNodeBase*)patch; n->FirstNonSplitBand = 2; patch->LODBand = 14;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING || g_patchCalls != 1 || g_patchBand != 13 || g_patchPreload) return Fail(11);
    Reset(); ResetNode(n); n->SubNode = (CLandscapeBackgroundSubNodeBase*)patch; n->FirstNonSplitBand = 2; patch->LODBand = 12; g_startResult = false;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_FAILED || g_patchCalls != 1 || g_patchBand != 13 || g_processCalls) return Fail(12);

    // split branch sub-node
    Reset(); ResetNode(n); n->SubNode = (CLandscapeBackgroundSubNodeBase*)branch; n->FirstNonSplitBand = 2;              // desired 3 >= 2
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING || g_patchCalls != 1 || g_patchBand != 13) return Fail(13);
    CLandscapeBackgroundTreeNode* l = &branch->LeftBranch; CLandscapeBackgroundTreeNode* r = &branch->RightBranch;
    Reset(); ResetNode(n); ResetNode(l); ResetNode(r); n->SubNode = (CLandscapeBackgroundSubNodeBase*)branch;
    l->HasSubPatchLoadInfo = false; r->HasSubPatchLoadInfo = false;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_SUCCESS) return Fail(14);
    Reset(); ResetNode(l); ResetNode(r); l->AsyncLoadTask = r->AsyncLoadTask = (CLandscapeBackgroundLoadTask*)1;
    g_statusNode[0] = l; g_statusFor[0] = LS_LOADING_STATUS_LOADING; g_statusNode[1] = r; g_statusFor[1] = LS_LOADING_STATUS_FAILED;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_FAILED || g_processCalls != 2) return Fail(15);
    Reset(); ResetNode(l); ResetNode(r); l->HasSubPatchLoadInfo = false; r->AsyncLoadTask = (CLandscapeBackgroundLoadTask*)1;
    g_statusNode[1] = r; g_statusFor[1] = LS_LOADING_STATUS_LOADING;
    if (n->UpdateStaticLOD(1.0, false, kManager) != LS_LOADING_STATUS_LOADING) return Fail(16);

    printf("BACKGROUND_TREE_STATIC_LOD_TEST PASS\n");
    return 0;
}
