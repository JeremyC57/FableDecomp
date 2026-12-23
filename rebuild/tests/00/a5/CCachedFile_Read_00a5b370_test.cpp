// Behaviour test for CCachedFile::Read (0x00A5B370); runs the row's own code over a disk file of 23 bytes and a buffer of 5: what is copied, how often the
// disk is read, and the class CBBBFileException (base CExceptionBase) with BAD_PARAMETERS or END_OF_FILE.
#include "../src/compiled/00/a5/CCachedFile_Read_00a5b370.cpp"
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
static unsigned char g_bytes[23]; static long g_at, g_reads, g_others, g_last; static CASuspendableProcess* g_process;
struct SDisk {                                              // a class table of its own, in the slot order of the file classes
    virtual long S0() { return ++g_others; } virtual long S1() { return ++g_others; } virtual long S2() { return ++g_others; }
    virtual void Read(void* to, long size, CASuspendableProcess* process) { std::memcpy(to, g_bytes + g_at, size); g_at += size; ++g_reads; g_last = size; g_process = process; }
    virtual long S4() { return ++g_others; }
    virtual void SetPosition(long position) { g_at = position; }
    virtual long S6() { return ++g_others; }
    virtual long GetPosition() { return g_at; }
    virtual long S8() { return ++g_others; }
    virtual long GetLength() { return 23; }
};
static long g_file[10]; static CASuspendableProcess* const PROCESS = reinterpret_cast<CASuspendableProcess*>(0x50);
static int Read(void* to, long size, bool asBase = false)
{
    CCachedFile* file = reinterpret_cast<CCachedFile*>(g_file);
    if (asBase) { try { file->CCachedFile::Read(to, size, PROCESS); } catch (CExceptionBase&) { return 100; } catch (...) { return -1; } return 0; }
    try { file->CCachedFile::Read(to, size, PROCESS); } catch (CBBBFileException& e) { return *reinterpret_cast<long*>(&e); } catch (...) { return -1; }
    return 0;
}
#define CHECK(x) if (!(x)) { std::printf("00a5b370 FAIL: %s\n", #x); return 1; }
int main()
{
    static unsigned char buffer[5], out[32]; SDisk disk; int i;
    for (i = 0; i < 23; ++i) g_bytes[i] = static_cast<unsigned char>(i * 7 + 1);
    g_file[3] = reinterpret_cast<long>(buffer); g_file[4] = g_file[5] = reinterpret_cast<long>(buffer + 5); g_file[7] = reinterpret_cast<long>(&disk);
    CHECK(Read(0, 3) == 1 && std::strcmp(g_said, "Null dst parameter") == 0 && Read(0, 3, true) == 100);
    CHECK(Read(out, 24) == 3 && std::strcmp(g_said, "Cannot read past end of file") == 0 && Read(out, 24, true) == 100);
    CHECK(Read(out, 0) == 0 && g_reads == 0 && g_file[1] == 0);
    CHECK(Read(out, 7) == 0 && std::memcmp(out, g_bytes, 7) == 0 && out[7] == 0 && g_file[1] == 7 && g_reads == 2 && g_process == PROCESS);
    CHECK(Read(out + 7, 16) == 0 && std::memcmp(out, g_bytes, 23) == 0 && out[23] == 0 && g_file[1] == 23 && g_reads == 5 && g_last == 3);   // the last read is clipped
    g_file[1] = 20; reinterpret_cast<unsigned char*>(g_file)[0x25] = 0;
    CHECK(Read(out, 2) == 0 && out[0] == g_bytes[20] && out[1] == g_bytes[21] && g_file[2] == 20 && g_reads == 6 && g_last == 3); g_file[1] = 23;
    CHECK(Read(out, 1) == 3 && g_file[1] == 23 && g_others == 0);
    std::printf("00a5b370_TEST PASS\n");
    return 0;
}
