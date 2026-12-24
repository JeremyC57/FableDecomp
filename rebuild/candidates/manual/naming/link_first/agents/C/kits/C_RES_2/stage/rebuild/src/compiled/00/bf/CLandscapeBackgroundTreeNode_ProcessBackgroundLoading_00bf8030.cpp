// CLandscapeBackgroundTreeNode::ProcessBackgroundLoading(double, bool, CEngineStaticMapFileBlockManager*, bool, bool) -- background-load this node: past the deadline report still-loading; work out the wanted LOD band and mark the node visible; drop a pending load task that no longer suits the band; with no sub-node yet, start a patch or tree load task (unless its block is not yet resident), then once the block is resident build the patch (loaded with the node's Z range) or split branch from it; a loaded patch is done, a split branch is loaded recursively (LS_LOADED 1 / LS_LOADING 2 / LS_FAILED 3)
// Leaf: ?ProcessBackgroundLoading@CLandscapeBackgroundTreeNode@@QAE?AW4LS_LOADING_STATUS@@N_NPAVCEngineStaticMapFileBlockManager@@00@Z
// NF131 (2026-11-20, q6182): the row-local CMemoryDataInputStream ctor declaration respelled in place to the PDB (const void*, unsigned long):
//   ??0CMemoryDataInputStream@@QAE@PBXK@Z (Ego_r.pdb 0x00AFCA20 + FableWin.pdb 0x030849C0), the spelling the other landed callers of 0x00994930 bind.
//   Also GetBlockData 0x00BE04C0 respelled to the PDB ?GetBlockData@CEngineStaticMapFileBlockManager@@QBEPBEJ@Z (const, const unsigned char*), was QAEPBDJ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF8030, 1022 bytes, `ret 18h`.
// Callees: GFGetFastSubFrameTimer 0x009E1C70; the LOD band calculation 0x00BF7DF0; StartTreeLoadTask 0x00BF6530 and
//   StartPatchLoadTask 0x00BF65B0 (FableWin.pdb names); the sub-node's slot 4 (+0x10, is-patch test); the file-block manager
//   0x00BE0420 (prioritise), 0x00BE0480 (is loaded), 0x00BE04C0 (block data); CMemoryDataInputStream(data, size) 0x00994930 /
//   dtor 0x00993B10; patch operator new 0x00BE5BB0 / ctor 0x00BE5FA0 / LoadCompressed 0x00BE8920; the landscape renderer's
//   MemoryManager (NEngineInternal::GPLandscapeRenderer 0x01436EA8, +0x6B0): CEngineLandscapeMemoryManager::AllocVirtual 0x00BD9AF0 (the split branch's operator new, expanded inline here); split-branch ctor
//   0x00BF8C80 / Load 0x00BF7B90 / ProcessBackgroundLoading 0x00BF8430; load-task scalar deleting destructor 0x00BF8C10.
// Layout: as ProcessLoadTask 0x00BF84C0 (Ego_r.pdb CLandscapeBackgroundTreeNode shifted -8 from LODLoadInfo on; FileBlockPos
//   +0x8c, FirstNonSplitBand +0xe1).
// Shape: the GetPatch / GetSplitBranch accessors are inline (the first GetPatch result is dropped but its virtual call stays);
//   the split branch is placement-constructed in the pool block (the new-expression keeps its null test); the load task's
//   delete is the named scalar-deleting-destructor stand-in, as in ProcessLoadTask.
// NF188 (2026-11-20, q4251): the row-local CMemoryDataInputStream stand-in (a user-declared destructor that bound a
//   CMemoryDataInputStream dtor spelling at 0x00993B10) is replaced by the shared engine/CMemoryDataInputStream.h class, whose
//   compiler-generated destructor calls ~CDataStream 0x00993B10 directly (??1CDataStream@@UAE@XZ, Ego_r.pdb 0x00AFBBB0 +
//   FableWin.pdb 0x03080440; engine/CDataInputStream.h retry11a note).
// FIX3 (2026-12-10): the call to 0x00BE8920 respelled to the PDB ?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z
//   (Ego_r.pdb 009caa80, FableWin.pdb 02cdf170; FableWin's ProcessBackgroundLoading 02de2150 calls LoadCompressed at 02de2918). It was the
//   ?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z spelling, which is the PDB name of 0x00BE7D70 (the function LoadCompressed calls).
// FIX3 r4 (2026-12-10): callee spellings to the PDB: 0x00BF7B90 is ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z
//   (Ego_r 00a3f490, FableWin 02de6c20; was ...AAVCDataInputStream...), and StartTreeLoadTask 0x00BF6530 / StartPatchLoadTask 0x00BF65B0 are
//   private (AAE) in both PDB name sets (Ego_r 00a3d800 / 00a3d880, FableWin 02de1c00 / 02de1f40; were public QAE). No code change.
typedef unsigned int size_t;
double __fastcall GFGetFastSubFrameTimer();         // 0x009E1C70
enum LS_LOADING_STATUS { LS_NONE, LS_LOADED, LS_LOADING, LS_FAILED };
class CDataInputStream;
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
// Callee respelled (NF177, PRIORITY q12088): 0x00BE0480 was ?IsBlockLoaded@CEngineStaticMapFileBlockManager@@QAE_NJ@Z; now the Ego_r.pdb
//   0x00A41DE0 / FableWin.pdb 0x02DF7220 const ?IsBlockLoaded@CEngineStaticMapFileBlockManager@@QBE_NJ@Z (the self row's spelling).
class CEngineStaticMapFileBlockManager { public:
    void UnlockBlock(long pos);                     // 0x00BE0400
    void SetBlockToHighPriority(long pos);          // 0x00BE0420 ?SetBlockToHighPriority@CEngineStaticMapFileBlockManager@@QAEXJ@Z (Ego_r / FableWin; donor ProcessBackgroundLoading calls it)
    bool IsBlockLoaded(long pos) const;             // 0x00BE0480
    const unsigned char* GetBlockData(long pos) const;   // 0x00BE04C0 Ego_r.pdb 0x00A41E20 + FableWin.pdb 0x02DF74B0 (NF131)
};
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
class CEngineLandscapeMap;
class CLandscapeBackgroundTreeNode;
struct CLandscapeBackgroundSubNodeBase {
    virtual ~CLandscapeBackgroundSubNodeBase();     // slot 0 (scalar deleting)
    virtual void n1(); virtual void n2(); virtual void n3();
    virtual bool IsPatch();                         // slot 4 (+0x10)
};
class CLandscapeBackgroundSubNodeSplitBranch : public CLandscapeBackgroundSubNodeBase { public:
    static void* operator new(size_t size, void* place) { return place; }
    static void operator delete(void* p, void* place) { }
    CLandscapeBackgroundSubNodeSplitBranch(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long flags);   // 0x00BF8C80
    void Load(CMemoryDataInputStream& stream);      // 0x00BF7B90 ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z (FIX3 r4: was CDataInputStream&)
    unsigned char _body[0x1d4 - 4];
    LS_LOADING_STATUS ProcessBackgroundLoading(double time, bool abort, CEngineStaticMapFileBlockManager* manager, bool visible, bool hidden);   // 0x00BF8430
};
class CLandscapeBackgroundPatch : public CLandscapeBackgroundSubNodeBase { public:
    static void* __fastcall operator new(size_t size, CMovableResource* owner);   // 0x00BE5BB0
    static void __fastcall operator delete(void* p, CMovableResource* owner);
    CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent);   // 0x00BE5FA0
    bool LoadCompressed(CMemoryDataInputStream& stream, float minz, float maxz);   // 0x00BE8920 (FIX3: was the made-up Load(CDataInputStream&, float, float))
    unsigned char _body[0x11c - 4];
};
struct CLandscapeBackgroundLoadTask {               // 16 bytes
    CLandscapeBackgroundSubNodeSplitBranch* LoadingTree;   // +0x00
    CEngineStaticMapFileBlockManager*       FileBlockManager;   // +0x04
    long                                    FileBlockPos;  // +0x08
    unsigned char                           LOD;           // +0x0c
    bool                                    IsPatchLoadTask;   // +0x0d
    bool                                    BlockLoading;  // +0x0e
    void* ScalarDeletingDestructor(unsigned int flags);   // 0x00BF8C10 (delete: release LoadingTree, unlock the block, pool free)
    void StartLoading();                            // 0x00BF6410
};
struct CLODLoadInfo { long FileBlockPos, FileBlockSize, OffsetIntoFileBlock; unsigned char OptimizedBandRemap; };
class CLandscapeBackgroundTreeNode { public:
    void*                            vptr;
    unsigned char                    _pad4[8];
    CLODLoadInfo                     LODLoadInfo[8];    // +0x0c
    long                             FileBlockPos;      // +0x8c
    long                             FileBlockSize;     // +0x90
    long                             OffsetIntoFileBlock;   // +0x94
    CLandscapeBackgroundLoadTask*    AsyncLoadTask;     // +0x98
    CLandscapeBackgroundTreeNode*    Parent;            // +0x9c
    CLandscapeBackgroundSubNodeBase* SubNode;           // +0xa0
    CEngineLandscapeMap*             Map;               // +0xa4
    float                            BoundingBox[6];    // +0xa8 (min xyz, max xyz)
    float                            CameraUpdateThreshold[4];   // +0xc0
    long                             OcclusionTestHandle;   // +0xd0
    long                             CreationFlags;     // +0xd4
    unsigned short                   MapX, MapY, Width, Height;   // +0xd8
    unsigned char                    FirstBand, FirstNonSplitBand, LastBand;   // +0xe0
    bool                             TesselationValid;  // +0xe3
    bool                             VisibleLastFrame;  // +0xe4
    bool                             VisibleLastFrameHasBeenUpdated;   // +0xe5
    float PeekMinZ() const { return BoundingBox[2]; }
    float PeekMaxZ() const { return BoundingBox[5]; }
    long GetDesiredLODBand();                       // 0x00BF7DF0 ?GetDesiredLODBand@CLandscapeBackgroundTreeNode@@QAEJXZ (Ego_r / FableWin; donor ProcessBackgroundLoading calls it)
private:                                            // FIX3 r4: private in Ego_r.pdb / FableWin.pdb (AAE spellings)
    bool StartTreeLoadTask(CEngineStaticMapFileBlockManager* manager, bool block);   // 0x00BF6530
    bool StartPatchLoadTask(long lod, CEngineStaticMapFileBlockManager* manager, bool block);   // 0x00BF65B0
public:
    CLandscapeBackgroundPatch* GetPatch() { return SubNode && SubNode->IsPatch() ? static_cast<CLandscapeBackgroundPatch*>(SubNode) : 0; }
    CLandscapeBackgroundSubNodeSplitBranch* GetSplitBranch() { return SubNode && !SubNode->IsPatch() ? static_cast<CLandscapeBackgroundSubNodeSplitBranch*>(SubNode) : 0; }
    LS_LOADING_STATUS ProcessBackgroundLoading(double time, bool abort, CEngineStaticMapFileBlockManager* manager, bool visible, bool block);
};


LS_LOADING_STATUS CLandscapeBackgroundTreeNode::ProcessBackgroundLoading(double time, bool abort, CEngineStaticMapFileBlockManager* manager, bool visible, bool block)
{
    if (GFGetFastSubFrameTimer() > time)
        return LS_LOADING;
    bool wasUpdated = VisibleLastFrameHasBeenUpdated;
    long band = GetDesiredLODBand();
    VisibleLastFrame = true;
    VisibleLastFrameHasBeenUpdated = true;
    GetPatch();
    if (VisibleLastFrameHasBeenUpdated) {
        if (VisibleLastFrame) {
            if (band >= FirstNonSplitBand && FirstNonSplitBand < 8) {
                if (AsyncLoadTask && AsyncLoadTask->IsPatchLoadTask && LODLoadInfo[band].OptimizedBandRemap < AsyncLoadTask->LOD) {
                    AsyncLoadTask->ScalarDeletingDestructor(1);
                    AsyncLoadTask = 0;
                }
            } else if (band < FirstNonSplitBand) {
                if (AsyncLoadTask && AsyncLoadTask->IsPatchLoadTask) {
                    AsyncLoadTask->ScalarDeletingDestructor(1);
                    AsyncLoadTask = 0;
                }
            }
        } else if (!wasUpdated) {
            if (band >= FirstNonSplitBand && FirstNonSplitBand < 8 && AsyncLoadTask
                && (!AsyncLoadTask->IsPatchLoadTask || LODLoadInfo[band].OptimizedBandRemap > AsyncLoadTask->LOD)) {
                AsyncLoadTask->ScalarDeletingDestructor(1);
                AsyncLoadTask = 0;
            }
        }
    }
    if (SubNode == 0) {
        if (AsyncLoadTask == 0) {
            if (band >= FirstNonSplitBand && FirstNonSplitBand != 8) {
                long lod = LODLoadInfo[band].OptimizedBandRemap;
                if (!VisibleLastFrameHasBeenUpdated && !manager->IsBlockLoaded(LODLoadInfo[lod].FileBlockPos))
                    return LS_LOADING;
                if (!StartPatchLoadTask(lod, manager, block))
                    return LS_FAILED;
            } else {
                if (!VisibleLastFrameHasBeenUpdated && !manager->IsBlockLoaded(FileBlockPos))
                    return LS_LOADING;
                if (!StartTreeLoadTask(manager, block))
                    return LS_FAILED;
            }
        }
        if (!block)
            manager->SetBlockToHighPriority(AsyncLoadTask->FileBlockPos);
        if (!manager->IsBlockLoaded(AsyncLoadTask->FileBlockPos))
            return LS_LOADING;
        if (AsyncLoadTask->IsPatchLoadTask) {
            CLODLoadInfo& info = LODLoadInfo[AsyncLoadTask->LOD];
            CMemoryDataInputStream stream(manager->GetBlockData(AsyncLoadTask->FileBlockPos) + info.OffsetIntoFileBlock, info.FileBlockSize - info.OffsetIntoFileBlock);
            CLandscapeBackgroundPatch* patch = new ((CMovableResource*)this) CLandscapeBackgroundPatch(this);
            if (!patch) {
                if (AsyncLoadTask) AsyncLoadTask->ScalarDeletingDestructor(1);
                AsyncLoadTask = 0;
                return LS_FAILED;
            }
            if (!patch->LoadCompressed(stream, PeekMinZ(), PeekMaxZ())) {
                if (AsyncLoadTask) AsyncLoadTask->ScalarDeletingDestructor(1);
                AsyncLoadTask = 0;
                delete patch;
                return LS_FAILED;
            }
            SubNode = patch;
            if (AsyncLoadTask) AsyncLoadTask->ScalarDeletingDestructor(1);
            AsyncLoadTask = 0;
            return LS_LOADED;
        } else {
            CMemoryDataInputStream stream(manager->GetBlockData(AsyncLoadTask->FileBlockPos) + OffsetIntoFileBlock, FileBlockSize - OffsetIntoFileBlock);
            CLandscapeBackgroundSubNodeSplitBranch* branch = new (NEngineInternal::GPLandscapeRenderer->MemoryManager->AllocVirtual(0x1d4, (CMovableResource*)this)) CLandscapeBackgroundSubNodeSplitBranch(Map, this, CreationFlags);
            if (!branch) {
                if (AsyncLoadTask) AsyncLoadTask->ScalarDeletingDestructor(1);
                AsyncLoadTask = 0;
                return LS_FAILED;
            }
            branch->Load(stream);
            SubNode = branch;
            if (AsyncLoadTask) AsyncLoadTask->ScalarDeletingDestructor(1);
            AsyncLoadTask = 0;
        }
    }
    if (GetPatch())
        return LS_LOADED;
    return GetSplitBranch()->ProcessBackgroundLoading(time, abort, manager, VisibleLastFrame, block);
}