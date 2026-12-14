#ifndef FABLE_ENGINE_CBANKFILEASYNCDATA_H
#define FABLE_ENGINE_CBANKFILEASYNCDATA_H
#include "engine/CThreadedFileCallback.h"
#include "engine/CMovableResource.h"
#include "engine/CThreadedFileObjectDesc.h"
class CBankFileAsync;
class CMovableResourceMemoryPool;
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
template<class T> class CCountedPointer;
#endif
// Retail opt-in (Codex pass 17): Ego_r complete type c0a1 is 0x48; FableWin bd6b has the same core plus debug-only trailing fields.
// Both give CThreadedFileCallback@0, CMovableResource@4, and BankFile as a reference.
class CBankFileAsyncData : public CThreadedFileCallback, public CMovableResource {
public:
#if defined(FABLE_RETAIL_CBANKFILEASYNCDATA_PEEKDATA) && !defined(FABLE_RETAIL_C3DANIMATIONINFO_BUILD)
    // Retail opt-in (chunk 2004, row 0x009FED30 CGraphicDataBank::LoadGraphicFrame): Ego_r.pdb / FableWin.pdb
    // ?PeekData@CBankFileAsyncData@@QBEPBXXZ (out of line, 0x009D5580, landed) and the inline ?GetLength@CBankFileAsyncData@@QBEKXZ
    // (Length +0x10 read in place, 0x009FEE1F / 0x009FEFAD). No layout change.
    const void* PeekData() const;                                        // 0x009D5580
    unsigned long GetLength() const { return Length; }
#endif
#ifdef FABLE_RETAIL_C3DANIMATIONINFO_BUILD
// Retail opt-in (Codex pass19): original Ego_r/FableWin types and donor calls; native animation rows 00a24d70/00a26ad0. See NAMING_EVIDENCE.md.
    bool IsFinished()const;
    bool WaitUntilFinished();
    void* GetData();
    unsigned long GetLength()const{return Length;}
#endif
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
    // Ego_r and FableWin agree on the original member names and signatures.
    // Retail IsFinished 0x009D54E0, GetData 0x009D5530 and DiscardAsyncData 0x009D68A0.
#ifndef FABLE_RETAIL_C3DANIMATIONINFO_BUILD
    bool IsFinished() const;
    void* GetData();
#ifndef FABLE_RETAIL_CBANKFILEASYNCDATA_PEEKDATA
    unsigned long GetLength() const { return Length; }
#endif
#endif
    static void FABLE_FASTCALL DiscardAsyncData(CCountedPointer<CBankFileAsyncData>&);
#endif
#ifdef FABLE_RETAIL_BANK_WAIT_PASS33
private:
    bool SetupBuffer(bool allocate);
public:
#endif
    virtual ~CBankFileAsyncData();
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
    // wf22 (row 0x00A24520): Ego_r.pdb ?Sizeof@CBankFileAsyncData@@QBEKXZ (retail 0x009D5620, landed). Declaration only.
    unsigned long Sizeof() const;                                        // 0x009D5620
#endif
#if defined(FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED) && !defined(FABLE_RETAIL_C3DANIMATIONINFO_BUILD)
    // e17 (row 0x009FDE80): Ego_r.pdb ?WaitUntilFinished@CBankFileAsyncData@@QAE_NXZ (retail 0x009D5B60). Declaration only.
    bool WaitUntilFinished();                                            // 0x009D5B60
#endif
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_ABORT
    // chunkQ29 (2026-11-12): Ego_r.pdb ?Abort@CBankFileAsyncData@@QAE_NXZ (retail 0x009D6350). Declaration only.
    bool Abort();                                                        // 0x009D6350
#endif
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_CHANGELOADINGPRIORITY
    // Retail opt-in (chunk F2, row 0x00BE06B0 CEngineStaticMapFileBlockManager::AddRequest): Ego_r.pdb
    // ?ChangeLoadingPriority@CBankFileAsyncData@@QAEXW4EThreadedFilePriority@@@Z (retail 0x009D5630, landed). Declaration only.
    void ChangeLoadingPriority(EThreadedFilePriority priority);          // 0x009D5630
#endif
    virtual bool OnFileReadBegin(void**, EThreadedFilePriority);
    virtual void OnFileReadCompletion(bool);
    virtual void RelocateData(long,void*,void*,long);
    virtual bool CanRelocateData(long) const;
#ifdef FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER
    // Retail opt-in (chunk F2, row 0x009D5BF0 CBankFileAsync::HandleFailedAllocation, which resets a finished read and expands
    // FreeBuffer): Ego_r.pdb ?FreeBuffer@CBankFileAsyncData@@AAEXXZ (private; retail's out-of-line copy is 0x009D5410, landed). The
    // bank reads Finished / AllowRestart and calls the private FreeBuffer, so it is a friend (as CBankFileAsync befriends the data).
    friend class CBankFileAsync;
private:
    void FreeBuffer();                                                   // 0x009D5410
#endif
private:
    CBankFileAsyncData(void*,unsigned long,CBankFileAsync&);
    CBankFileAsyncData(unsigned long,unsigned long,CMovableResourceMemoryPool*,CBankFileAsync&);
    void* Data;
    void* Buffer;
    unsigned long Length;
    unsigned long SkipBytes;
    unsigned long ThreadedFileUID;
    CMovableResourceMemoryPool* MemoryPool;
    long MemoryHandle;
    unsigned long InternalAllocatedBufferSize;
    CBankFileAsync& BankFile;
    CThreadedFileObjectDesc LoadDesc;
    // Retail-volatile: Ego_r c09d / FableWin bd67 are LF_MODIFIER(T_BOOL, flags=2); +44/+45/+46 only. Completion 0x009D54C0 writes Finished and 0x009D54CC writes AllowRestart; native write 0x009D5566 writes BufferLocked.
    volatile bool Finished;
    volatile bool BufferLocked;
#ifdef FABLE_RETAIL_CBANK_ASYNC_FINISH_PASS33
    mutable
#endif
    volatile bool AllowRestart;
    bool Aborted;
};
FABLE_STATIC_ASSERT_AT(71, sizeof(CBankFileAsyncData)==0x48);
#if defined(FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER) && defined(FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER_BODY)
// HP3 opt-in (2026-11-29): the inline body of the private ?FreeBuffer@CBankFileAsyncData@@AAEXXZ declared in the FREEBUFFER block.
// With a pool and a live handle, the handle goes back to the movable pool, then the handle, the read buffer and the data pointer are
// reset. Retail expands it in CBankFileAsync::HandleFailedAllocation (row 0x009D5BF0), and its out-of-line copy is 0x009D5410.
// Needs the pool's FreeResource declaration (FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL + _FREERESOURCE, defined by the includer).
#include "engine/CMovableResourceMemoryPool.h"
inline void CBankFileAsyncData::FreeBuffer()                         // 0x009D5410
{
    if (MemoryPool && MemoryHandle != -1) {
        MemoryPool->FreeResource(MemoryHandle);
        MemoryHandle = -1;
        Buffer = 0;
        Data = 0;
    }
}
#endif
#endif
