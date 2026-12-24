// Behaviour test for 0x00401620 CAFile::~CAFile(): the compiler-generated destructor runs only the base destructor, once, on the same object
// (retail: `jmp ~CBaseClassNonCopyable`). Self-contained: the base members are defined here to record the calls.
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CAFile.h"
#include "engine/CFileInformation.h"
#include <cstdio>
#include <cstdlib>
static int g_base_dtors = 0; static const void* g_this = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_base_dtors; g_this = this; }
CWideString::CWideString() : PStringData(0) { }
CWideString::~CWideString() { }
bool CAFile::IsIOFinished() const { return true; }
long CAFile::GetAlignment() const { return 1; }
CFileInformation CAFile::GetFileInformation() { std::abort(); return CFileInformation(); }
struct FileUnderTest : CAFile {   // CAFile is abstract: the smallest class that can be made
    void Open(const CWideString&, FileAccessType, unsigned long) { }
    void Close() { }
    void Read(void*, long, CASuspendableProcess*) { }
    void Write(const void*, long, CASuspendableProcess*) { }
    void SetPosition(long) { }
    void MovePosition(long) { }
    long GetPosition() const { return 0; }
    void SetLength(long) { }
    long GetLength() const { return 0; }
    bool IsOpen() const { return false; }
    CWideString GetPathname() const { return CWideString(); }
    CAFile* Clone() const { return 0; }
};
int main()
{
    FileUnderTest file;
    CAFile* base = &file;
    base->CAFile::~CAFile();
    if (g_base_dtors != 1 || g_this != base) { std::printf("00401620_TEST FAIL\n"); return 1; }
    std::printf("00401620_TEST PASS\n");
    return 0;
}
