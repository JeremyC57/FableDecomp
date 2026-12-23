// Behaviour test for CMemoryFile::SetPosition (0x009E90C0); runs the row's own code: a position past the end throws the class CBBBFileException
// (base CExceptionBase) with BAD_SEEK and leaves the position alone.
#include "../src/compiled/00/9e/CMemoryFile_SetPosition_009e90c0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_alive; static char g_said[128];                               // living strings; the last text read as const char*
#define TEXT_OF(s) (*reinterpret_cast<char* const*>(&(s)))
static char* Copy(const char* text) { ++g_alive; return std::strcpy(static_cast<char*>(std::malloc(std::strlen(text) + 1)), text); }
CCharString::CCharString(const char* text, long length) { *reinterpret_cast<char**>(this) = Copy(length == -1 ? text : "wrong length"); }
CCharString::CCharString(const CCharString& other) { *reinterpret_cast<char**>(this) = Copy(TEXT_OF(other)); }
CCharString::~CCharString() { --g_alive; std::free(TEXT_OF(*this)); }
CCharString::operator const char*() const { return std::strcpy(g_said, TEXT_OF(*this)); }
CCharString __fastcall operator+(const CCharString& left, const char* right) { char both[128]; std::strcpy(both, TEXT_OF(left)); std::strcat(both, right); return CCharString(both, -1); }
template <class T> static int Thrown(T& file, long position)       // 0: none, the type when both retail types can catch it, -1: another type
{
    int type = 0;
    try { file.SetPosition(position); } catch (CBBBFileException& e) { type = *reinterpret_cast<long*>(&e); } catch (...) { return -1; }
    if (type) { try { file.SetPosition(position); } catch (CExceptionBase&) { return type; } catch (...) { } return -1; }
    return 0;
}
void CMemoryFile::v00() { }
#define CHECK(x) if (!(x)) { std::printf("009e90c0 FAIL: %s\n", #x); return 1; }
int main()
{
    CMemoryFile file; file.AccessType = 77; file.Position = 5; file.Length = 100;
    CHECK(Thrown(file, 40) == 0 && file.Position == 40);
    CHECK(Thrown(file, 100) == 0 && file.Position == 100 && g_said[0] == 0);
    CHECK(Thrown(file, 101) == 11 && file.Position == 100 && std::strcmp(g_said, "Cannot seek past end of file") == 0);
    CHECK(Thrown(file, -3) == 0 && file.Position == -3 && file.Length == 100 && file.AccessType == 77);
    std::printf("009e90c0_TEST PASS\n");
    return 0;
}
