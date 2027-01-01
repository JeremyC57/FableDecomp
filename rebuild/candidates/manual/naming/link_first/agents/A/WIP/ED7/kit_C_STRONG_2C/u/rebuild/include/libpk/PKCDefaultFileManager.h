#ifndef FABLE_LIBPK_PKCDEFAULTFILEMANAGER_H
#define FABLE_LIBPK_PKCDEFAULTFILEMANAGER_H
class CAudioFile;
// Real library class: native trace PKCDefaultFileManager.cpp and factory00C1ABB0.
// External declarations only; no manager fields or complete size are asserted.
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#include "libpk/PKCFileManager.h"
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
// Opt-in (rows 0x00C1A510 and 0x00C1AC40): the members between the class table and the unit size. Descriptive names.
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#endif
#include "libpk/PKCMailbox.h"                  // with PKCStaticQueue, PKCSemaphore and PKCCriticalSection
#include "libpk/PKCTRRedblackMap.h"
#include "libpk/IUserCallback.h"
struct SOpenFile {                                       // the value of the open-file map, 8 bytes
    void* m_hFile;                                       // +0x00 Win32 handle
    unsigned long m_refCount;                            // +0x04
};
struct SFileRequest {                                    // 0x1C bytes: what the reading thread gets
    void* m_hFile;                                       // +0x00 Win32 handle
    unsigned long m_key;                                 // +0x04 of the file; -1 ends the thread
    unsigned long m_offset;                              // +0x08 from the start of the file, in bytes
    unsigned long m_size;                                // +0x0C in bytes
    void* m_pBuffer;                                     // +0x10
    void* m_context;                                     // +0x14, given back to the callback
    IUserCallback* m_pCallback;                          // +0x18
};
class CRequestQueue {                                    // 0x34 bytes: the queue and its mailbox
public:
    CRequestQueue(long capacity) : m_queue(capacity), m_mailbox(&m_queue, capacity) { }   // 0x00C1B6D0
    ~CRequestQueue() { }                                 // 0x00C1B2A0
    PKCMailbox<SFileRequest>* GetMailbox() { return &m_mailbox; }                          // 0x00C1AE00
    PKCStaticQueue<SFileRequest> m_queue;                // +0x00
    PKCMailbox<SFileRequest> m_mailbox;                  // +0x14
};
typedef PKCTRRedblackMap<unsigned long, SOpenFile*> COpenFileMap;
#endif
class PKCDefaultFileManager : public PKCFileManager {   // class table 0x012B30E4: slot 0 Open, slot 1 the deleting destructor
public:
    virtual CAudioFile* Open(const unsigned short* name);              // slot 0: 0x00C1ABB0
    virtual ~PKCDefaultFileManager();
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
    PKCDefaultFileManager(unsigned long unitSize);                     // 0x00C1AC40
#endif
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
    static unsigned long __stdcall ThreadProc(void* manager);   // 0x00C1AC30
    void AsyncReadThread();                          // 0x00C1A9C0
#endif
private:
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
    PKCCriticalSection m_lock;                       // +0x04
    CMapNodeAllocator<COpenFileMap::Node> m_allocator;                   // +0x1C, for the map
    COpenFileMap m_files;                            // +0x20, from file key to SOpenFile
    CRequestQueue m_requests;                        // +0x44
    PKCSemaphore m_done;                             // +0x78
    void* m_hThread;                                 // +0x7C
    unsigned long m_nextKey;                         // +0x80, of the next file
#else
    unsigned char _pad04[0x80];                     // members not modelled here
#endif
    unsigned long m_unitSize;                        // +0x84
public:
#else
class PKCDefaultFileManager {
public:
#endif
#if defined(FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS) || defined(FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS)
    bool OpenFile(const unsigned short* name, unsigned long* key);     // 0x00C1A510
    bool GetFileSize(unsigned long key, unsigned long* size);          // 0x00C1A070
    bool QueueRead(unsigned long key, unsigned long size, void* a, void* b, void* c, void* d);   // 0x00C1A110
    unsigned long GetUnitSize();                     // 0x00C19F90
#endif
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
    void CloseFile(unsigned long key);               // 0x00C1A370
#endif
    bool ReleaseFile(unsigned long key); // native00C1A870; existing landed method name.
    void ReleaseFileObject(CAudioFile* file); // native00C19FA0; descriptive member name.
};
#endif
