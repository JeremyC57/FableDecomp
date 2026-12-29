// Links the row object: the scalar deleting destructor of CThreadedFileManager, reached through slot 0 of an object that the constructor of the same object file made.
#include <stdio.h>
#include <string.h>
#include <new>
extern "C" unsigned long __cdecl _beginthread(void (__cdecl* start)(void*), unsigned int, void* argument);
static int g_threads, g_dtor, g_delete; static const void *g_dtorThis, *g_deleted;
extern "C" unsigned long __cdecl _beginthread(void (__cdecl*)(void*), unsigned int, void*) { ++g_threads; return 1; }
class __declspec(novtable) CBaseClassNonCopyable { protected: CBaseClassNonCopyable(); public: virtual ~CBaseClassNonCopyable(); };
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
class __declspec(novtable) CThreadedFileManager : public CBaseClassNonCopyable {
public:
    CThreadedFileManager();
    virtual ~CThreadedFileManager();
private:
    static void __cdecl BeginThread(void*);
};
CThreadedFileManager::~CThreadedFileManager() { ++g_dtor; g_dtorThis = this; }
void __cdecl CThreadedFileManager::BeginThread(void*) {}
void operator delete(void* pointer) { ++g_delete; g_deleted = pointer; }
class CCaller { public: void* Call(unsigned int flags) { return (this->*(*(TSlot**)this)[0])(flags); } typedef void* (CCaller::*TSlot)(unsigned int); };
#define CHECK(x) if (!(x)) { printf("00991330_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static double storage[0x40];
    CThreadedFileManager* manager = new (storage) CThreadedFileManager;
    CHECK(g_threads == 1 && g_dtor == 0)
    CHECK(((CCaller*)manager)->Call(0) == manager && g_dtor == 1 && g_dtorThis == manager && g_delete == 0)
    CHECK(((CCaller*)manager)->Call(1) == manager && g_dtor == 2 && g_delete == 1 && g_deleted == manager)
    CHECK(((CCaller*)manager)->Call(6) == manager && g_dtor == 3 && g_delete == 1)
    printf("CLandscapeBackgroundPatch_00991330_TEST PASS\n");
    return 0;
}
