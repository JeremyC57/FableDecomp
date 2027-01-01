// PKCDefaultFileManager::PKCDefaultFileManager(unsigned long unitSize) -- makes the lock, the map on its own allocator, a queue of 40 requests with its mailbox and the semaphore (0, 1), starts the reading thread and waits 20 ms; no thread: line 234 and break
// Leaf: ??0PKCDefaultFileManager@@QAE@K@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1AC40, 337 bytes.
// Name: class proven by the traces ".\PKCDefaultFileManager.cpp"; class table 0x012B30E4; the unit size by GetUnitSize 0x00C19F90.
// Unit: all of libpk's PKCDefaultFileManager.cpp, 0x00C19F60-0x00C1B8A5; the other 38 rows of that range include this file. The twelve ordinary functions stand
//   here in the order of Fable.exe; the templates come from libpk/PKCTRRedblackMap.h, PKCStaticQueue.h and PKCMailbox.h, CRequestQueue from libpk/PKCDefaultFileManager.h.
// /Ob1: the library was compiled without automatic inlining; under /Ob2 the compiler writes other functions in place and six of the 39 differ.
// The compiler also writes five functions of Fable.exe that have no row; each comes out equal and has no call there, because every use is written in place:
//   0x00C1ADA0 constructor of PKCFileManager (stores 0x012B2FB8), 0x00C1AE00 CRequestQueue::GetMailbox, 0x00C1AE10 constructor of IMapNodeAllocator (0x012B2FC0),
//   0x00C1B1D0 constructor of PKCQueue<SFileRequest> (0x012B3084), 0x00C1B310 constructor of CMapNodeAllocator (0x012B30EC). The names are descriptive.
extern "C" {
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

#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_APPEND_UNSIGNED
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSTRING_APPEND_POINTER
#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#define FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_BODIES
#define FABLE_RETAIL_PKCTRREDBLACKMAP_BODIES
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/CDefaultAudioFile.h"
#include "engine/CString.h"

unsigned long PKCDefaultFileManager::GetUnitSize()
{
    return m_unitSize;
}

void PKCDefaultFileManager::ReleaseFileObject(CAudioFile* file)
{
    if (!file) {
        {
            CString line;
            line << ".\\PKCDefaultFileManager.cpp" << "(" << 91L << ") : " << "NULL File Object" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
        return;
    }
    delete file;
}

bool PKCDefaultFileManager::GetFileSize(unsigned long key, unsigned long* size)
{
    PKCProtectionInstance lock(&m_lock);
    SOpenFile* file;
    if (m_files.Find(&key, &file) != 0)
        return false;
    unsigned long result = ::GetFileSize(file->m_hFile, 0);
    *size = result;
    if (result == 0xFFFFFFFF)
        return false;
    return true;
}

bool PKCDefaultFileManager::QueueRead(unsigned long key, unsigned long offset, void* size, void* buffer, void* context, void* callback)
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
    if (m_requests.GetMailbox()->Send(&request) != 0) {
        PKCProtectionInstance lock(&m_lock);
        SOpenFile* file;
        if (m_files.Find(&key, &file) == 0)
            --file->m_refCount;
        return false;
    }
    return true;
}

PKCDefaultFileManager::~PKCDefaultFileManager()
{
    SFileRequest quit;
    quit.m_key = (unsigned long)-1;
    while (m_requests.GetMailbox()->Send(&quit) == 1) {
        Sleep(100);
        {
            CString line;
            line << ".\\PKCDefaultFileManager.cpp" << "(" << 247L << ") : " << "Wait to send quit command..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
    }
    m_done.Wait();
    CloseHandle(m_hThread);
}

void PKCDefaultFileManager::CloseFile(unsigned long key)
{
    SOpenFile* file;
    PKCProtectionInstance lock(&m_lock);
    if (m_files.Find(&key, &file) != 0) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 65L << ") : " << "something has gone wrong here" << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return;
    }
    if (file->m_refCount <= 0) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 68L << ") : " << "Reference count for file out of sync" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    if (--file->m_refCount == 0) {
        m_files.Remove(&key);
        CloseHandle(file->m_hFile);
        delete file;
    }
}

bool PKCDefaultFileManager::OpenFile(const unsigned short* fileName, unsigned long* key)
{
    PKCProtectionInstance lock(&m_lock);
    if (GetFileAttributesW(fileName) == (unsigned long)-1) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 101L << ") : " << "GetFileAttributes for file '" << (const void*)fileName
          << "' failed: " << (unsigned int)GetLastError() << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return false;
    }
    void* handle = CreateFileW(fileName, 0x80000000, 3, 0, 4, 0, 0);
    if (handle == (void*)-1) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 116L << ") : " << "CreateFile '" << (const void*)fileName
          << "' failed: " << (unsigned int)GetLastError() << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return false;
    }
    SOpenFile* file = new SOpenFile;
    if (!file) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 122L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    file->m_refCount = 1;
    file->m_hFile = handle;
    *key = m_nextKey;
    ++m_nextKey;
    long result = m_files.Insert(key, &file);
    if (result != 0) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 132L << ") : " << "Inserting tree item failed (EMEM or duplicate)" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    return true;
}

bool PKCDefaultFileManager::ReleaseFile(unsigned long key)
{
    PKCProtectionInstance lock(&m_lock);
    SOpenFile* file;
    if (m_files.Find(&key, &file) != 0)
        return false;
    if (!(file->m_refCount > 0)) {
        {
            CString line;
            line << ".\\PKCDefaultFileManager.cpp" << "(" << 145L << ") : " << "Reference count for file out of sync"
                 << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (--file->m_refCount == 0) {
        m_files.Remove(&key);
        CloseHandle(file->m_hFile);
        delete file;
    }
    return true;
}

void PKCDefaultFileManager::AsyncReadThread()
{
    bool quit = false;
    do {
        SFileRequest request = m_requests.GetMailbox()->Receive();
        if (request.m_key == (unsigned long)-1) {
            quit = true;
        } else {
            SetFilePointer(request.m_hFile, request.m_offset, 0, 0);
            unsigned int read;
            bool success = true;
            if (!ReadFile(request.m_hFile, request.m_pBuffer, request.m_size, (unsigned long*)&read, 0)) {
                {
                    CString s;
                    s << ".\\PKCDefaultFileManager.cpp" << "(" << 40L << ") : " << "win32 error" << "\n";
                    if (g_pfnAssertHook)
                        g_pfnAssertHook(s.m_pchData);
                }
                success = false;
            } else if (read != request.m_size) {
                {
                    CString s;
                    s << ".\\PKCDefaultFileManager.cpp" << "(" << 45L << ") : " << "asked for " << request.m_size
                      << "bytes, only read " << read << " bytes" << "\n";
                    if (g_pfnAssertHook)
                        g_pfnAssertHook(s.m_pchData);
                }
                success = false;
            }
            request.m_pCallback->ReplyToUser(success, request.m_context);
            CloseFile(request.m_key);
        }
    } while (!quit);
    m_done.Release();
}

CAudioFile* PKCDefaultFileManager::Open(const unsigned short* name)
{
    if (!OpenFile(name, reinterpret_cast<unsigned long*>(&name)))
        return 0;
    return new CDefaultAudioFile(this, reinterpret_cast<unsigned long>(name));
}

unsigned long __stdcall PKCDefaultFileManager::ThreadProc(void* manager)
{
    ((PKCDefaultFileManager*)manager)->AsyncReadThread();
    return 0;
}

PKCDefaultFileManager::PKCDefaultFileManager(unsigned long unitSize)
    : m_lock(), m_allocator(), m_files(&m_allocator), m_requests(0x28), m_done(0, 1), m_nextKey(0), m_unitSize(unitSize)
{
    m_hThread = CreateThread(0, 0x3000, ThreadProc, this, 0, 0);
    if (!m_hThread) {
        {
            CString line;
            line << ".\\PKCDefaultFileManager.cpp" << "(" << 234L << ") : " << "Could not create thread" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Sleep(20);
}
