"""edit_tests.py : behaviour tests of ROW_FAULTS_1 (tree root, after edit.py). Four run the row's own source; the two menu rows keep their models with retail's texts"""
import glob
def put(a,text):
    p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(p)==1; open(p[0],'w').write(text)
def edit(a,*L):
    p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; t=open(p,encoding='utf-8',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for x,y,n in L: assert t.count(x)==n,(a,t.count(x),x); t=t.replace(x,y)
    open(p,'w',encoding='utf-8',newline='').write(t.replace('\n','\r\n') if crlf else t)
C='#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\n'
edit('0047eee4',('and the "."\n','and the ".hs"\n',1),('"<profile label>:<name>','"<profile label>: <name>',1),('<region label>:<region>','<region label>: <region>',1),
 ('std::string("Name") + ":"','std::string("Name") + ": "',1),('std::string("Region") + ":"','std::string("Region") + ": "',1),('"Name:Hero','"Name: Hero',3),('nRegion:','nRegion: ',3))
put('005da680','''// Behaviour test for CTCWeapon::IncrementNumThingsKilled (0x005DA680); runs the row's own code: only a living thing with type flag 8 counts.
#include "../src/compiled/00/5d/CTCWeapon_IncrementNumThingsKilled_005da680.cpp"
#include <cstdio>
#include <cstring>
'''+C%'005da680'+'''int main()
{
    long weaponBytes[sizeof(CTCWeapon) / 4], thingBytes[sizeof(CThing) / 4 + 1];
    std::memset(weaponBytes, 0, sizeof weaponBytes); std::memset(thingBytes, 0, sizeof thingBytes);
    CTCWeapon* weapon = reinterpret_cast<CTCWeapon*>(weaponBytes); CThing* thing = reinterpret_cast<CThing*>(thingBytes);
    unsigned char* raw = reinterpret_cast<unsigned char*>(thingBytes);
    raw[0x6c] = 0x08; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 1);
    raw[0x91] = 0xfe; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // the other bits of +0x91 do not matter
    raw[0x91] = 0x01; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // dead
    raw[0x91] = 0; raw[0x6c] = 0xf7; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // without flag 8
    weapon->IncrementNumThingsKilled(0); CHECK(weaponBytes[7] == 2);
    raw[0x6c] = 0xff; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 3);
    for (int i = 0; i < 10; ++i) CHECK(i == 7 || weaponBytes[i] == 0);
    std::printf("OK_0x005da680\\n");
    return 0;
}
''')
put('009944a0','''// Behaviour test for CBufferedFileDataOutputStream::CBufferedFileDataOutputStream (0x009944A0); runs the row's own code: the line end is CR LF,
// the buffer has the asked size and both positions come from slot 7 of the file, asked once.
#include "../src/compiled/00/99/CBufferedFileDataOutputStream_CBufferedFileDataOutputStream_009944a0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bases, g_strings, g_allocations, g_positions, g_others; static const char* g_text; static long g_textLength; static const void* g_string; static unsigned int g_size;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_bases; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CDataStream::~CDataStream() { }
CCharString::CCharString(const char* text, long length) { ++g_strings; g_string = this; g_text = text; g_textLength = length; }
CCharString::~CCharString() { }
void* __cdecl operator new[](unsigned int size) { ++g_allocations; g_size = size; return std::malloc(size); }
CBufferedFileDataOutputStream::~CBufferedFileDataOutputStream() { }
void CBufferedFileDataOutputStream::SetPosition(unsigned long) { }
unsigned long CBufferedFileDataOutputStream::GetPosition() const { return 0; }
void CBufferedFileDataOutputStream::Close() { }
void CBufferedFileDataOutputStream::Write(const void*, long) { }
struct SFile {                                              // a class table of its own: slot 7 answers the position, slot 9 the length
    virtual long Slot0() { ++g_others; return 1; } virtual long Slot1() { ++g_others; return 1; } virtual long Slot2() { ++g_others; return 1; }
    virtual long Slot3() { ++g_others; return 1; } virtual long Slot4() { ++g_others; return 1; } virtual long Slot5() { ++g_others; return 1; }
    virtual long Slot6() { ++g_others; return 1; } virtual long Slot7() { ++g_positions; return 4096; } virtual long Slot8() { ++g_others; return 1; }
    virtual long Slot9() { ++g_others; return 9999; }
};
'''+C%'009944a0'+'''int main()
{
    SFile raw; CAFile& file = reinterpret_cast<CAFile&>(raw);
    CBufferedFileDataOutputStream stream(file, 256);
    CHECK(g_bases == 1 && g_strings == 1 && g_string == reinterpret_cast<char*>(&stream) + 4);
    CHECK(std::strcmp(g_text, "\\r\\n") == 0 && g_textLength == -1);
    CHECK(stream.File == &file && g_allocations == 1 && g_size == 256 && stream.Buffer != 0 && stream.BufferSize == 256);
    CHECK(stream.BufferDataSize == 0 && stream.DataStartFilePtr == 0);
    CHECK(g_positions == 1 && g_others == 0 && stream.FileSize == 4096 && stream.FilePos == 4096);
    std::free(stream.Buffer);
    std::printf("009944a0_TEST PASS\\n");
    return 0;
}
''')
put('00cb09a0','''// Behaviour test for WaitDispatchingMessages (0x00CB09A0); runs the row's own code with the Win32 calls replaced by recording stand-ins:
// the wait goes on over messages, the thread's priority is raised once and put back, and a pending posted message is followed by one "AMUnblock".
#include <cstdio>
#include <cwchar>
#define dllimport nothrow
#define GetTickCount T_GetTickCount
#define WaitForMultipleObjects T_WaitForMultipleObjects
#define MsgWaitForMultipleObjects T_MsgWaitForMultipleObjects
#define PeekMessageW T_PeekMessageW
#define DispatchMessageW T_DispatchMessageW
#define GetCurrentThread T_GetCurrentThread
#define GetThreadPriority T_GetThreadPriority
#define SetThreadPriority T_SetThreadPriority
#define GetQueueStatus T_GetQueueStatus
#define RegisterWindowMessageW T_RegisterWindowMessageW
#define GetCurrentThreadId T_GetCurrentThreadId
#define PostThreadMessageW T_PostThreadMessageW
#include "../src/compiled/00/cb/global_WaitDispatchingMessages_00cb09a0.cpp"
static DWORD g_tick; static int g_waits, g_msgWaits, g_signalAt, g_priority, g_raised, g_restored, g_registered, g_posted, g_dispatched, g_windowMessages, g_oldOnes;
static DWORD g_queue, g_count, g_wake, g_timeOut, g_msgResult; static const WCHAR* g_name; static UINT g_postedMessage;
extern "C" {
DWORD WINAPI GetTickCount() { return g_tick += 3; }
DWORD WINAPI WaitForMultipleObjects(DWORD count, const HANDLE*, BOOL all, DWORD time) { ++g_waits; g_count = count; return !all && time == 0 && g_waits == g_signalAt ? 0 : 258; }
DWORD WINAPI MsgWaitForMultipleObjects(DWORD count, const HANDLE*, BOOL, DWORD time, DWORD wake) { ++g_msgWaits; g_wake = wake; g_timeOut = time; return g_msgResult == 1000 ? count : g_msgResult; }
BOOL WINAPI PeekMessageW(MSG* message, HWND window, UINT low, UINT high, UINT remove)
{
    if (window == (HWND)-1) return low == 0xC123 && high == low && remove == 1 && g_oldOnes-- > 0;
    if (window != 0) { message->message = low; return remove == 1 && g_windowMessages-- > 0; }
    return 0;
}
LONG WINAPI DispatchMessageW(const MSG*) { ++g_dispatched; return 0; }
HANDLE WINAPI GetCurrentThread() { return (HANDLE)-2; }
int WINAPI GetThreadPriority(HANDLE) { return g_priority; }
BOOL WINAPI SetThreadPriority(HANDLE, int priority) { if (priority == 2) ++g_raised; else if (priority == g_priority) ++g_restored; return 1; }
DWORD WINAPI GetQueueStatus(UINT) { return g_queue; }
UINT WINAPI RegisterWindowMessageW(const WCHAR* name) { ++g_registered; g_name = name; return 0xC123; }
DWORD WINAPI GetCurrentThreadId() { return 7; }
BOOL WINAPI PostThreadMessageW(DWORD thread, UINT message, WPARAM, LPARAM) { if (thread == 7) { ++g_posted; g_postedMessage = message; } return 1; }
}
static void Reset(int signalAt) { g_waits = g_msgWaits = g_raised = g_restored = g_posted = g_dispatched = 0; g_signalAt = signalAt; g_msgResult = 1000; }
'''+C%'00cb09a0'+'''int main()
{
    HANDLE object = (HANDLE)3, notify = (HANDLE)4; HWND window = (HWND)9;
    Reset(1); CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_count == 1 && g_msgWaits == 0 && g_raised == 0 && g_posted == 0 && g_registered == 0);
    Reset(3); g_queue = 0; g_windowMessages = 2;                                         // two rounds over messages, nothing left in the queue
    CHECK(WaitDispatchingMessages(object, INFINITE, window, 0x400, notify) == 0 && g_count == 2 && g_msgWaits == 2 && g_wake == 0x48 && g_timeOut == 10);
    CHECK(g_dispatched == 2 && g_raised == 1 && g_restored == 1 && g_posted == 0 && g_registered == 0);
    Reset(2); g_queue = 0x00080000; g_oldOnes = 2;                                       // a posted message is pending
    CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_wake == 0x40 && g_raised == 1 && g_restored == 1);
    CHECK(g_registered == 1 && std::wcscmp(g_name, L"AMUnblock") == 0 && g_oldOnes == -1 && g_posted == 1 && g_postedMessage == 0xC123);
    Reset(2); CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_registered == 1 && g_posted == 1);   // registered once only
    Reset(2); CHECK(WaitDispatchingMessages(object, 50) == 0 && g_msgWaits == 1 && g_timeOut == 10);                     // never more than 10 ms in one go
    Reset(99); g_msgResult = 258; CHECK(WaitDispatchingMessages(object, 5) == 258 && g_msgWaits == 1 && g_timeOut == 5);   // the time runs out
    std::printf("00cb09a0_TEST PASS\\n");
    return 0;
}
''')
put('0099a6a0','''// Behaviour test for CDiskFileWin32::Open (0x0099A6A0); runs the row's own code with recording stand-ins for its callees: every access type asks
// CreateFile in its own way, and both failures throw the class CBBBFileException (base CExceptionBase) with type 1 or 2 and the text.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#define dllimport nothrow
#define CreateFileW T_CreateFileW
#define GetFileSize T_GetFileSize
#define SetFilePointer T_SetFilePointer
#include "../src/compiled/00/99/CDiskFileWin32_Open_0099a6a0.cpp"
static char g_text[256];                                                                    // the text handed to the exception
CCharString::CCharString(const char* text, long) { PStringData = reinterpret_cast<CCharStringData*>(std::strcpy(static_cast<char*>(std::malloc(std::strlen(text) + 1)), text)); }
CCharString::CCharString(const CCharString& other) { PStringData = reinterpret_cast<CCharStringData*>(std::strcpy(static_cast<char*>(std::malloc(std::strlen(reinterpret_cast<const char*>(other.PStringData)) + 1)), reinterpret_cast<const char*>(other.PStringData))); }
CCharString::~CCharString() { std::free(PStringData); }
CCharString::operator const char*() const { return std::strcpy(g_text, reinterpret_cast<const char*>(PStringData)); }
static CCharString Join(const char* a, const char* b) { char joined[256]; std::strcpy(joined, a); std::strcat(joined, b); return CCharString(joined); }
static const char* Raw(const CCharString& s) { return *reinterpret_cast<const char* const*>(&s); }
CCharString FABLE_FASTCALL operator+(const char* a, const CCharString& b) { return Join(a, Raw(b)); }
CCharString FABLE_FASTCALL operator+(const CCharString& a, const char* b) { return Join(Raw(a), b); }
CCharString FABLE_FASTCALL operator+(const CCharString& a, const CCharString& b) { return Join(Raw(a), Raw(b)); }
CCharString __fastcall GFIntToCharString(long value) { char number[16]; std::sprintf(number, "%ld", value); return CCharString(number); }
CCharString __fastcall GFGetLastWindowsError() { return CCharString("no such file"); }
CWideString::CWideString() { PStringData = 0; }
CWideString::CWideString(const wchar_t* text) { PStringData = reinterpret_cast<CWideStringData*>(const_cast<wchar_t*>(text)); }   // the texts of this test are constants
CWideString::~CWideString() { }
const CWideString& CWideString::operator=(const CWideString& other) { PStringData = other.PStringData; return *this; }
CWideString::operator const wchar_t*() const { return PStringData ? reinterpret_cast<const wchar_t*>(PStringData) : L""; }
long CWideString::GetLength() const { return (long)std::wcslen(*this); }
CCharString CWideString::ToCharString() const { char narrow[128]; std::sprintf(narrow, "%ls", (const wchar_t*)*this); return CCharString(narrow); }
static int g_checked, g_made, g_opens, g_moves; static const wchar_t* g_full; static const wchar_t* g_asked;
bool __fastcall CAFile::ConvertPathToFullPath(const CWideString& path, CWideString& full) { g_asked = path; full = CWideString(g_full); return true; }
void __fastcall CAFile::ValidatePathnameIsOnWriteableDrive(const CWideString& path) { if ((const wchar_t*)path == g_full) ++g_checked; }
void __fastcall CAFile::CreateDirectoryForFile(const CWideString& path) { if ((const wchar_t*)path == g_full) ++g_made; }
static struct SOpen { const wchar_t* name; unsigned long access, share, disposition, attributes; } g_open; static void* g_handle = (void*)0x1234; static unsigned long g_methods;
extern "C" void* __stdcall CreateFileW(const wchar_t* name, unsigned long access, unsigned long share, void*, unsigned long disposition, unsigned long attributes, void*)
{ SOpen o = { name, access, share, disposition, attributes }; g_open = o; ++g_opens; return g_handle; }
extern "C" unsigned long __stdcall GetFileSize(void* file, unsigned long*) { return file == g_handle ? 777 : 0; }
extern "C" unsigned long __stdcall SetFilePointer(void* file, long distance, long*, unsigned long method) { if (file == g_handle && distance == 0) { ++g_moves; g_methods = g_methods * 10 + method; } return 0; }
static long g_file[7];                                                                      // AccessType, Position, Length, WinFileHandle, Opened, Pathname from +4 on
static void Open(const wchar_t* name, FileAccessType type, unsigned long flags) { CWideString path(name); reinterpret_cast<CDiskFileWin32*>(g_file)->CDiskFileWin32::Open(path, type, flags); }
static bool Asked(unsigned long access, unsigned long share, unsigned long disposition, unsigned long attributes)
{ return g_open.name == g_full && g_open.access == access && g_open.share == share && g_open.disposition == disposition && g_open.attributes == attributes; }
static int Thrown(const wchar_t* name, FileAccessType type)
{
    try { Open(name, type, 0); } catch (CBBBFileException& e) { return *reinterpret_cast<long*>(&e); } catch (...) { return -1; }
    return 0;
}
static bool ThrownAsBase(const wchar_t* name) { try { Open(name, FILE_ACCESS_READ, 0); } catch (CExceptionBase&) { return true; } catch (...) { } return false; }
'''+C%'0099a6a0'+'''int main()
{
    static const wchar_t name[] = L"data.bin"; g_full = L"C:/F/data.bin"; std::memset(g_file, 0x55, sizeof g_file); g_file[6] = 0;
    Open(name, FILE_ACCESS_READ, 2);
    CHECK(g_asked == name && Asked(0x80000000, 1, 3, 0x08000000) && g_checked == 0 && g_moves == 2 && g_methods == 1);      // to the start, then where are we
    CHECK(g_file[1] == 1 && g_file[2] == 0 && g_file[3] == 777 && g_file[4] == 0x1234 && (g_file[5] & 0xff) == 1 && g_file[6] == (long)name);
    Open(name, FILE_ACCESS_READ_WRITE, 1); CHECK(Asked(0xC0000000, 1, 3, 0) && g_checked == 1 && g_made == 0 && g_file[1] == 2);
    Open(name, FILE_ACCESS_READ_WRITE_CREATE, 0); CHECK(Asked(0xC0000000, 0, 4, 0) && g_checked == 2 && g_made == 0 && g_file[1] == 2);
    Open(name, FILE_ACCESS_CREATE, 0); CHECK(Asked(0xC0000000, 0, 2, 0) && g_checked == 3 && g_made == 1 && g_file[1] == 2);
    g_handle = (void*)-1; g_opens = 0;
    CHECK(Thrown(name, FILE_ACCESS_READ_WRITE) == 2 && g_opens == 1 && g_file[4] == 0);
    CHECK(std::strcmp(g_text, "Cannot open file 'C:/F/data.bin' (access type 2) - no such file") == 0);
    CHECK(ThrownAsBase(name));
    g_full = L""; g_opens = 0;
    CHECK(Thrown(L"", FILE_ACCESS_READ) == 1 && g_opens == 0 && std::strcmp(g_text, "Bad filename ") == 0);
    CHECK(ThrownAsBase(L""));
    std::printf("0099a6a0_TEST PASS\\n");
    return 0;
}
''')
