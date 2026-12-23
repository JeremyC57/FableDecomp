// Behaviour test for CDiskFileWin32::Open (0x0099A6A0); runs the row's own code with recording stand-ins for its callees: every access type asks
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
#define CHECK(x) if (!(x)) { std::printf("0099a6a0 FAIL: %s\n", #x); return 1; }
int main()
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
    std::printf("0099a6a0_TEST PASS\n");
    return 0;
}
