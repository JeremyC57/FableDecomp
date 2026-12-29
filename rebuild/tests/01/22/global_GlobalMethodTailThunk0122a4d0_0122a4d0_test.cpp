// Links the row object: the static CThreadedFile::Manager is constructed before main and destroyed at exit; this test defines the two members.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class __declspec(novtable) CThreadedFileManager { public: CThreadedFileManager(); virtual ~CThreadedFileManager(); };
class CThreadedFile { private: static class CThreadedFileManager Manager; public: static void* At() { return &Manager; } };
static int g_made; static const void* g_madeAt;
CThreadedFileManager::CThreadedFileManager() { ++g_made; g_madeAt = this; }
CThreadedFileManager::~CThreadedFileManager()
{
    if (g_made == 1 && (const void*)this == CThreadedFile::At()) printf("AUTO_TINY_0122a4d0_TEST PASS\n");
    else printf("0122a4d0_TEST FAIL at exit\n");
}
#define CHECK(x) if (!(x)) { printf("0122a4d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CHECK(g_made == 1 && g_madeAt == CThreadedFile::At())
    printf("constructed\n");
    return 0;
}
