# hdr3.py: the three shared descriptions of this pass; mkhdr3.py runs it. NAME -> text
N2='SCRATCH/lanes/CD2/n2/hdr/libpk/'; T0='SCRATCH/lanes/CD2/n3/%s/libpk/'
def sub(t,*E):
    for a,b in E: assert t.count(a)==1,(a[:70],t.count(a)); t=t.replace(a,b)
    return t
MAP='''#ifndef FABLE_LIBPK_PKCTRREDBLACKMAP_H
#define FABLE_LIBPK_PKCTRREDBLACKMAP_H
// libpk's second red-black container, from a number to a pointer; the file manager keeps its open files in one (PKCDefaultFileManager +0x20). It has no class
// table: it takes its nodes from an allocator. Descriptive names (libpk has no PDB and no RTTI). Declarations only.
struct PKCTRRedblackMapNode {                              // 0x18 bytes
    PKCTRRedblackMapNode* Left;                            // +0x00
    PKCTRRedblackMapNode* Right;                           // +0x04
    PKCTRRedblackMapNode* Parent;                          // +0x08
    long Colour;                                           // +0x0C
    unsigned long Key;                                     // +0x10
    void* Value;                                           // +0x14
};
class CMapNodeAllocator {                                  // class table 0x012B30EC
public:
    virtual void Free(void* node);                         // slot 0: 0x00C1B320
    virtual void* Allocate();                              // slot 1: 0x00C1B330, one node
};
class PKCTRRedblackMap {                                   // 0x24 bytes
public:
    enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };
    PKCTRRedblackMap(CMapNodeAllocator* allocator);        // 0x00C1AE20
    long Insert(const unsigned long* key, void* const* value);   // 0x00C1B720: 0 done, 1 no memory, 2 the key is there already
    void InsertFixup(PKCTRRedblackMapNode* x);             // 0x00C1B470
    void RotateLeft(PKCTRRedblackMapNode* x);              // 0x00C1B200
    void RotateRight(PKCTRRedblackMapNode* x);             // 0x00C1B250
    CMapNodeAllocator* PAllocator;                         // +0x00
    PKCTRRedblackMapNode Sentinel;                         // +0x04, stands for every missing child
    PKCTRRedblackMapNode* Root;                            // +0x1C
    PKCTRRedblackMapNode* LastFound;                       // +0x20, the node that Find 0x00C1AE50 gave last
};
#endif
'''
def reader(t):
    i=t.index('class PKCBufferedReader {'); return t[:i]+'''#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
// Opt-in (the constructor 0x00C4B300 and the destructor 0x00C4B270): the whole class, 0x70 bytes, class table 0x012B8458. The constructor proves which
// block is which: +0x04 gets one byte per buffer, all 0xFF, +0x1C the memory, block size times number of buffers. Descriptive names.
#include "libpk/PKCStaticQueue.h"
#include "libpk/PKCBufferedReaderParams.h"
class PKCReadSource {                                    // where the data comes from
public:
 virtual bool GetSize(unsigned long* size) = 0;          // slot 0
};
class PKCBufferedReader {
public:
 PKCBufferedReader(void* source,const PKCBufferedReaderParams& params);   // 0x00C4B300
 ~PKCBufferedReader();                                   // 0x00C4B270
 virtual void OnReadComplete(bool success,unsigned char* pRequestId);     // slot 0: 0x00C4AB90
 void ReturnAllBuffers();                                // 0x00C4B010
 unsigned char* m_pBufferStates;                         // +0x04 one byte per buffer: 0xFF free or read, 0xFE claimed, else the first buffer of its read
 unsigned long m_blockSize;                              // +0x08
 unsigned long m_lookAhead;                              // +0x0C blocks
 unsigned long m_lookBehind;                             // +0x10 blocks
 unsigned long m_bufferCount;                            // +0x14
 PKCReadSource* m_pSource;                               // +0x18
 unsigned char* m_pBufferMemory;                         // +0x1C
 unsigned long m_size;                                   // +0x20 of the source, in bytes
 unsigned long m_firstBlock;                             // +0x24 of the window
 unsigned long m_firstBuffer;                            // +0x28 the buffer of that block
 unsigned long m_blockCount;                             // +0x2C in the window
 unsigned long m_position;                               // +0x30 in the window, in bytes
 PKCStaticQueue<unsigned long> m_requests;               // +0x34 the ids of the finished reads
#ifdef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
 PKCMailbox<unsigned long> m_mailbox;                    // +0x48
#else
 PKCMailbox m_mailbox;                                   // +0x48
#endif
 long m_outstanding;                                     // +0x68 reads that are under way
 long m_completedReadOffset;                             // +0x6C
};
#else
'''+t[i:][:t[i:].rindex('#endif\n#endif')]+'#endif\n#endif\n#endif\n'
def manager(t):
    return sub(t,('#include "libpk/PKCFileManager.h"\nclass PKCDefaultFileManager : public PKCFileManager {','''#include "libpk/PKCFileManager.h"
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
// Opt-in (rows 0x00C1A510 and 0x00C1AC40): the members between the class table and the unit size. Descriptive names.
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#endif
#include "libpk/PKCMailbox.h"                  // with PKCStaticQueue, PKCSemaphore and PKCCriticalSection
#include "libpk/PKCTRRedblackMap.h"
struct SOpenFile {                                       // the value of the open-file map, 8 bytes
    void* m_hFile;                                       // +0x00 Win32 handle
    unsigned long m_refCount;                            // +0x04
};
struct SFileRequest {                                    // 0x1C bytes: handle, key and five qualifiers
    void* m_hFile;
    void* m_pKey;
    long m_a;
    long m_b;
    long m_c;
    long m_d;
    long m_e;
};
class CRequestQueue {                                    // 0x34 bytes: the queue and its mailbox
public:
    CRequestQueue(long capacity);                        // 0x00C1B6D0
    ~CRequestQueue();                                    // 0x00C1B2A0
    PKCStaticQueue<SFileRequest> m_queue;                // +0x00
    PKCMailbox<SFileRequest> m_mailbox;                  // +0x14
};
#endif
class PKCDefaultFileManager : public PKCFileManager {'''),
 ('private:\n    unsigned char _pad04','''#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
    static unsigned long __stdcall ThreadProc(void* manager);   // 0x00C1AC30
#endif
private:
    unsigned char _pad04'''),
 ('    unsigned char _pad04[0x80];                     // members not modelled here\n','''#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
    PKCCriticalSection m_lock;                       // +0x04
    CMapNodeAllocator m_allocator;                   // +0x1C, for the map
    PKCTRRedblackMap m_files;                        // +0x20, from file key to SOpenFile
    CRequestQueue m_requests;                        // +0x44
    PKCSemaphore m_done;                             // +0x78
    void* m_hThread;                                 // +0x7C
    unsigned long m_nextKey;                         // +0x80, of the next file
#else
    unsigned char _pad04[0x80];                     // members not modelled here
#endif
'''))
