"""mkunit.py : writes the stage's PKCMailbox.h, PKCDefaultFileManager.h and the unit file"""
import os,re,glob
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_STRONG_2C/u/rebuild/'; I=K+'include/libpk/'
def one(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
src=lambda a: re.sub(r'(?m)^//.*$','',open(glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())
def fn(a,sig):
    t=src(a); i=t.index(sig); return t[i:t.index('\n}',i)+2]
# 1. the mailbox's own functions
m=open(W+'rebuild/include/libpk/PKCMailbox.h').read()
send=fn('00c1b130','template<class T> long PKCMailbox<T>::Send')
recv=fn('00c1b030','template<class T> T* PKCMailbox<T>::Receive').replace('T* PKCMailbox<T>::Receive(T* item)','T PKCMailbox<T>::Receive()').replace('(long)63','63L')
recv=one(recv,'    m_pQueue->Pop(item);\n    return item;','    return m_pQueue->Pop();')
ctor=fn('00c1afd0','template<class T> PKCMailbox<T>::PKCMailbox(')
m=one(m,'''    PKCSemaphore m_available;                   // +0x1c counts the queued items
};
#endif
''','''    PKCSemaphore m_available;                   // +0x1c counts the queued items
};
#ifdef FABLE_RETAIL_PKCMAILBOX_BODIES
// Opt-in: the bodies. They belong in this file: the trace text of Receive names libpk\\PKCMailbox.h, line 63. Receive needs the complete item type and /EHsc.
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#ifndef FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#endif
#ifndef FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#endif
#include "engine/CString.h"
#include "libpk/PKCProtectionInstance.h"
'''+ctor+'\n\n'+recv+'\n\n'+send+'\n#endif\n#endif\n')
open(I+'PKCMailbox.h','w').write(m)
# 2. the manager
h=open(W+'rebuild/include/libpk/PKCDefaultFileManager.h').read()
a=h.index('struct SFileRequest {'); b=h.index('#endif\nclass PKCDefaultFileManager : public')
h=h[:a]+'''struct SFileRequest {                                    // 0x1C bytes: what the reading thread gets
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
'''+h[b:]
h=one(h,'#include "libpk/PKCTRRedblackMap.h"\n','#include "libpk/PKCTRRedblackMap.h"\n#include "libpk/IUserCallback.h"\n')
h=one(h,'    CMapNodeAllocator m_allocator;  ','    CMapNodeAllocator<COpenFileMap::Node> m_allocator;  ')
h=one(h,'    PKCTRRedblackMap m_files;                        // +0x20, from file key to SOpenFile','    COpenFileMap m_files;                            // +0x20, from file key to SOpenFile')
h=one(h,'    static unsigned long __stdcall ThreadProc(void* manager);   // 0x00C1AC30\n','    static unsigned long __stdcall ThreadProc(void* manager);   // 0x00C1AC30\n    void AsyncReadThread();                          // 0x00C1A9C0\n')
open(I+'PKCDefaultFileManager.h','w').write(h)
# 3. the unit
P='PKCDefaultFileManager::'
q='''bool PKCDefaultFileManager::QueueRead(unsigned long key, unsigned long offset, void* size, void* buffer, void* context, void* callback)
{
    SFileRequest request;
    {
        PKCProtectionInstance lock(&m_lock);
        SOpenFile* file;
        if (m_files.Find(&key, &file) != 0)
            return false;
        request.m_hFile = file->m_hFile;
        ++file->m_refCount;
    }
    request.m_key = key;
    request.m_offset = offset;
    request.m_size = (unsigned long)size;
    request.m_pBuffer = buffer;
    request.m_context = context;
    request.m_pCallback = (IUserCallback*)callback;
    if (m_requests.m_mailbox.Send(&request) != 0) {
        PKCProtectionInstance lock(&m_lock);
        SOpenFile* file;
        if (m_files.Find(&key, &file) == 0)
            --file->m_refCount;
        return false;
    }
    return true;
}'''
gs=fn('00c1a070','bool '+P+'GetFileSize').replace('(PKCCriticalSection*)m_section','&m_lock').replace('SOpenFile_00c1a070','SOpenFile').replace('(void**)&file','&file')
dt=one(fn('00c1a230',P+'~PKCDefaultFileManager'),'quit.m_pKey = (void*)-1','quit.m_key = (unsigned long)-1').replace('(long)247','247L')
cf=one(fn('00c1a370','void '+P+'CloseFile'),'(void**)&file','&file')
of=one(fn('00c1a510','bool '+P+'OpenFile').replace('wchar16','unsigned short'),'(void* const*)&file','&file')
rf=fn('00c1a870','bool '+P+'ReleaseFile').replace('(long)145','145L'); rf=one(one(rf,'    void* value;\n','    SOpenFile* file;\n'),'    SOpenFile* file = (SOpenFile*)value;\n',''); rf=one(rf,'&value)','&file)')
th=fn('00c1a9c0','void '+P+'AsyncReadThread').replace('        SFileRequest request;\n        m_mailbox.Receive(&request);','        SFileRequest request = m_requests.m_mailbox.Receive();').replace('CString s(_afxPchNil)','CString s').replace('s.m_pBuffer','s.m_pchData').replace('OnReadComplete','ReplyToUser')
ct=fn('00c1ac40',P+'PKCDefaultFileManager(').replace('(long)234','234L')
F=[fn('00c19f90','unsigned long '+P+'GetUnitSize'),fn('00c19fa0','void '+P+'ReleaseFileObject'),gs,q,dt,cf,of,rf,th,fn('00c1abb0','CAudioFile* '+P+'Open'),fn('00c1ac30','unsigned long __stdcall '+P+'ThreadProc'),ct]
D=''.join('#define FABLE_RETAIL_%s\n'%d for d in 'CSTRING_BUILDERS CSTRING_ALLOCCOPY CSTRING_DEFAULT_CTOR CSTRING_APPEND_UNSIGNED BANK_LOAD_WRAPPER_PASS23 CSTRING_APPEND_POINTER PKCFILEMANAGER_INLINE_DTOR PKCDEFAULTFILEMANAGER_CTOR PKCDEFAULTFILEMANAGER_VIRTUALS PKCDEFAULTFILEMANAGER_MEMBERS PKCDEFAULTFILEMANAGER_CLOSEFILE PKCSTATICQUEUE_PUSH_POP PKCSTATICQUEUE_CTOR_DTOR PKCMAILBOX_TEMPLATE PKCMAILBOX_BODIES PKCTRREDBLACKMAP_BODIES'.split())
WIN='''extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
__declspec(dllimport) int __stdcall CloseHandle(void* handle);
__declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stackSize, unsigned long (__stdcall* procedure)(void*), void* parameter, unsigned long flags, unsigned long* threadId);
__declspec(dllimport) unsigned long __stdcall GetFileSize(void* file, unsigned long* sizeHigh);
__declspec(dllimport) unsigned long __stdcall SetFilePointer(void* file, long distance, long* distanceHigh, unsigned long method);
__declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, unsigned long toRead, unsigned long* read, void* overlapped);
__declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const unsigned short* fileName);
__declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(dllimport) void* __stdcall CreateFileW(const unsigned short* name, unsigned long access, unsigned long share, void* security, unsigned long disposition, unsigned long attributes, void* templateFile);
}
'''
INC='#include "libpk/PKCDefaultFileManager.h"\n#include "libpk/CDefaultAudioFile.h"\n#include "engine/CString.h"\n\n'
open(K+'src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp','w').write('// UNIT HEAD\n'+WIN+'\n'+D+INC+'\n\n'.join(F).replace('m_requests.m_mailbox.','m_requests.GetMailbox()->')+'\n')
