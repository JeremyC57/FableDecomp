// Behaviour test for 0x0098DFD0 CThreadedFile::CThreadedFile.
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
// The row's own object: constructor 0x0098DFD0 and deleting destructor 0x00991450 stand in one unit. The functions they call are models here.
typedef void* HANDLE; typedef unsigned long DWORD;
extern "C" __declspec(dllimport) int __stdcall GetHandleInformation(HANDLE handle, DWORD* flags);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* security, int manual, int set, const char* name);
static int calls, order[16];
static void Note(int what) { if (calls < 16) order[calls] = what; ++calls; }
class CBaseClassNonCopyable { protected: CBaseClassNonCopyable(); virtual ~CBaseClassNonCopyable(); };
CBaseClassNonCopyable::CBaseClassNonCopyable() { Note(1); }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { Note(2); }
class CWideString { public: void* m_pData; CWideString(); ~CWideString(); };
CWideString::CWideString() { m_pData = 0; Note(3); }
CWideString::~CWideString() { Note(4); }
class CThreadedFile;
class CThreadedFileManager { public: void CloseAllStreamsForFile(CThreadedFile* file); int Word; };
class CThreadedFile : public CBaseClassNonCopyable {
    static CThreadedFileManager Manager;
public:
    CThreadedFile();
    virtual ~CThreadedFile();
    long DeviceID; void* FileHandle; CWideString Filename; unsigned long Length, PhysicalSortKey; bool OpenedForWrite, OpenFlag;
    static bool IsManager(void* p) { return p == &Manager; }
};
CThreadedFileManager CThreadedFile::Manager;
static CThreadedFile* closing; static bool managerRight, handleStillOpen;
static bool IsOpen(void* handle) { DWORD flags; return GetHandleInformation(handle, &flags) != 0; }
void CThreadedFileManager::CloseAllStreamsForFile(CThreadedFile* file)
{
    closing = file; managerRight = CThreadedFile::IsManager(this); handleStillOpen = IsOpen(file->FileHandle); Note(5);
}
static void* freed;
void __cdecl operator delete(void* p) { freed = p; Note(6); }
void* __cdecl operator new(unsigned int, void* place) { return place; }
typedef void* (__fastcall* Destroy)(void* self, int, unsigned int flags);
static bool RowObject()
{
    unsigned char bytes[0x20]; int i;
    for (int pass = 0; pass < 4; ++pass) {
        bool open = (pass & 1) != 0; unsigned int flags = pass >> 1;
        for (i = 0; i < 0x20; ++i) bytes[i] = 0xCD;
        calls = 0; CThreadedFile* f = new (bytes) CThreadedFile;
        if (calls != 2 || order[0] != 1 || order[1] != 3) return false;
        if (f->FileHandle != (void*)-1 || f->OpenedForWrite || f->OpenFlag || f->Filename.m_pData != 0) return false;
        if (f->DeviceID != (long)0xCDCDCDCD || f->Length != 0xCDCDCDCD || f->PhysicalSortKey != 0xCDCDCDCD) return false;     // left unset
        for (i = 0x1A; i < 0x20; ++i) if (bytes[i] != 0xCD) return false;
        HANDLE handle = 0;
        if (open) { handle = CreateEventA(0, 0, 0, 0); f->FileHandle = handle; f->OpenFlag = true; f->OpenedForWrite = true; }
        calls = 0; closing = 0; freed = 0; managerRight = handleStillOpen = false;
        void* result = (*(Destroy**)bytes)[0](f, 0, flags);
        if (result != bytes || freed != (flags ? (void*)bytes : 0)) return false;
        i = 0;
        if (open) { if (order[i++] != 5 || closing != f || !managerRight || !handleStillOpen || IsOpen(handle)) return false; }
        if (order[i++] != 4 || order[i++] != 2) return false;
        if (flags && order[i++] != 6) return false;
        if (calls != i) return false;
        if (f->FileHandle != (void*)-1 || f->OpenFlag || f->OpenedForWrite) return false;
    }
    return true;
}
namespace model {
static int g_wideStrings = 0;
class CBaseClassNonCopyable {
public:  CBaseClassNonCopyable() {} virtual ~CBaseClassNonCopyable() {} };
class CWideString { public: CWideString() : m_pData(0) { ++g_wideStrings; } ~CWideString() { --g_wideStrings; } unsigned short* m_pData; };
class CThreadedFile : public CBaseClassNonCopyable {
public:
    CThreadedFile() : OpenedForWrite(false), OpenFlag(false) { FileHandle = (void*)-1; }
    long DeviceID; void* FileHandle; CWideString Filename; unsigned long Length; unsigned long PhysicalSortKey;
    bool OpenedForWrite; bool OpenFlag;
};
static bool Model()
{
    {
        CThreadedFile f;
        if (f.FileHandle != (void*)-1 || f.OpenedForWrite || f.OpenFlag || f.Filename.m_pData != 0 || g_wideStrings != 1) {
            return false;
        }
    }
    if (g_wideStrings != 0) { return false; }
    return true;
}
}
int main()
{
    if (!RowObject()) { std::printf("0098dfd0_TEST FAIL, the row's object\n"); return 1; }
    if (!model::Model()) { std::printf("0098dfd0_TEST FAIL\n"); return 1; }
    std::printf("0098dfd0_TEST PASS\n");
    return 0;
}
