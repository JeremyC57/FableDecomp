#ifndef FABLE_ENGINE_CENGINESTATICMAPFILEBLOCKMANAGER_H
#define FABLE_ENGINE_CENGINESTATICMAPFILEBLOCKMANAGER_H
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CBankFileAsyncEntry;
class CBankFileAsyncData;
// Layout: donor TPI supplies every field/type. Retail's three-word STLport
// tree replaces the donor four-word tree; owning CEngineMap's widths follow
// this member at +0x5c, corroborating the 20-byte retail manager.
class CEngineStaticMapFileBlockManager {
public:
#ifdef FABLE_RETAIL_STATIC_MAP_PRIORITY_PASS33
    void SetBlockToHighPriority(long index);
#endif
    ~CEngineStaticMapFileBlockManager();
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ADDREQUEST
    // Retail opt-in (chunk F2, row 0x00BE06B0): Ego_r.pdb ?AddRequest@CEngineStaticMapFileBlockManager@@QAEXJJ_N@Z. Declaration only.
    void AddRequest(long block, long size, bool lowPriority);            // 0x00BE06B0
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
    // NF172 opt-in (row 0x00BE0400): Ego_r.pdb / FableWin.pdb ?ReleaseRequest@CEngineStaticMapFileBlockManager@@QAEXJ@Z (find the block,
    // drop its RefCount). Declaration only.
    void ReleaseRequest(long block);                                     // 0x00BE0400
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETBLOCKDATA_CONST
    // NF172 opt-in (row 0x00BE04C0): Ego_r.pdb 0x00A41E20 / FableWin.pdb 0x02DF74B0 ?GetBlockData@CEngineStaticMapFileBlockManager@@QBEPBEJ@Z
    // (const; the block's async data buffer through CBankFileAsyncData::PeekData). Declaration only.
    const unsigned char* GetBlockData(long block) const;                 // 0x00BE04C0
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ISBLOCKLOADED
    // NF177 opt-in (PRIORITY q12088, row 0x00BE0480): Ego_r.pdb 0x00A41DE0 / FableWin.pdb 0x02DF7220
    // ?IsBlockLoaded@CEngineStaticMapFileBlockManager@@QBE_NJ@Z (const; the block's async data IsFinished, false when absent). Declaration only.
    bool IsBlockLoaded(long block) const;                                // 0x00BE0480
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_SETBANKFILEENTRY
    // NF76 opt-in (row 0x00B42530 CEngineMap::OpenDevelopmentStaticMap): Ego_r.pdb
    // ?SetBankFileEntry@CEngineStaticMapFileBlockManager@@QAEXV?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z (out of line at 0x00BE03A0; the
    // counted pointer by value: `sub esp,8 ; mov ecx,esp ; push ; call <copy ctor>` at 0x00B426B5). Declaration only.
    void SetBankFileEntry(CCountedPointer<CBankFileAsyncEntry> entry);   // 0x00BE03A0
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_DELETEUNUSEDBLOCKS
    // wfh1 opt-in (F568-6, row 0x00BDC180 CEngineLandscapeMap::UpdateBackgroundLOD): Ego_r.pdb 0x00A41ED0 / FableWin.pdb 0x02DF6340
    // ?DeleteUnusedBlocks@CEngineStaticMapFileBlockManager@@QAEXXZ (out of line at 0x00BE04F0, the landed self). Declaration only.
    void DeleteUnusedBlocks();                                           // 0x00BE04F0
#endif
#ifdef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETASYNCBANKENTRY
    // Retail opt-in (FIX5, row 0x00BDD0E0 CEngineLandscapeMap::OpenStaticMap; add-only, default off): FableWin.pdb
    // ?GetAsyncBankEntry@CEngineStaticMapFileBlockManager@@QAE?AV?$CCountedPointer@VCBankFileAsyncEntry@@@@XZ (FableWin 0x02CC748F calls it;
    // no Ego_r.pdb or retail out-of-line copy: retail 0x00BDD15D..0x00BDD166 expands the copy, AsyncBankEntry's Data / Info plus the
    // RefCount increment). Returns the bank entry by value.
    CCountedPointer<CBankFileAsyncEntry> GetAsyncBankEntry() { return AsyncBankEntry; }
#endif
private:
    struct CFileBlock {
        long RefCount;
        bool LowPriority;
        CCountedPointer<CBankFileAsyncData> LoadingData;
    };
    CCountedPointer<CBankFileAsyncEntry> AsyncBankEntry;
    std::map<long,CFileBlock> Blocks;
};
FABLE_STATIC_ASSERT_AT(26, sizeof(CEngineStaticMapFileBlockManager)==20);
#endif
