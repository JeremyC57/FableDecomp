// Behaviour test for CCachedFile::SetPosition (0x00A5B020); runs the row's own code: a position past the disk file's length (slot 9) throws the class
// CBBBFileException (base CExceptionBase) with BAD_SEEK and leaves the position alone.
#include "../src/compiled/00/a5/CCachedFile_SetPosition_00a5b020.cpp"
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
static int g_asked;
void CAFile::v00() { } void CAFile::v01() { } void CAFile::v02() { } void CAFile::v03() { } void CAFile::v04() { } void CAFile::v05() { } void CAFile::v06() { } void CAFile::v07() { } void CAFile::v08() { }
long CAFile::GetSize() { ++g_asked; return 100; }
#define CHECK(x) if (!(x)) { std::printf("00a5b020 FAIL: %s\n", #x); return 1; }
int main()
{
    CAFile disk; CCachedFile file; std::memset(reinterpret_cast<char*>(&file) + 4, 0, sizeof file - 4); file.PDiskFile.m_pObject = &disk; file.Position = 5; file.BufferStartPosition = 33;
    CHECK(Thrown(file, 40) == 0 && file.Position == 40 && g_asked == 1);
    CHECK(Thrown(file, 100) == 0 && file.Position == 100 && g_said[0] == 0);
    CHECK(Thrown(file, 101) == 11 && file.Position == 100 && std::strcmp(g_said, "Cannot seek past end of file") == 0);
    CHECK(file.BufferStartPosition == 33 && !file.BufferValid);
    std::printf("00a5b020_TEST PASS\n");
    return 0;
}
