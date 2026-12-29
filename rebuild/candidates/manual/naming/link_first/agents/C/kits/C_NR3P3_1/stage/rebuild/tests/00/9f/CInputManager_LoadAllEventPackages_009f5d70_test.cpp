// Behaviour test for 0x009F5D70 CInputManager::LoadAllEventPackages(const CVersion&, CAFile&), linked with the row's object (the test only declares the function):
// the 12 bytes of the version are read, then packages up to the end of the file, each put at the end of the loaded ones (+0x4c); a package that throws ends the
// load; the index of the next package (+0x58) becomes 0.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char g_log[256]; static void Log(const char* f, long a) { char t[32]; sprintf(t, f, a); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static long g_position, g_length, g_bad; static int g_events;
class CASuspendableProcess;
class CAFile { public:                                     // the slots that Fable.exe calls: Read +0x0c, GetPosition +0x1c, GetLength +0x24
    virtual void Slot0() { Log("!0", 0); } virtual void Slot1() { Log("!1", 0); } virtual void Slot2() { Log("!2", 0); }
    virtual void Read(void* to, long size, CASuspendableProcess* process) { Log("r%ld ", process == 0 ? size : -1); memset(to, 0x11, size); g_position += size; }
    virtual void Slot4() { Log("!4", 0); } virtual void Slot5() { Log("!5", 0); } virtual void Slot6() { Log("!6", 0); }
    virtual long GetPosition() { return g_position; }
    virtual void Slot8() { Log("!8", 0); }
    virtual long GetLength() { return g_length; }
};
class CInputEvent { public: unsigned char Data[0x34]; ~CInputEvent(); };
CInputEvent::~CInputEvent() { Log("e%ld ", Data[0]); }
class CInputEventPackage { public: CInputEvent* First; CInputEvent* Last; CInputEvent* End; long Rest[9]; CInputEventPackage(CAFile& file); };   // 48 bytes; its destructor comes with the row's object
static CAFile g_file; static long g_made; static CInputEvent* g_block;
CInputEventPackage::CInputEventPackage(CAFile& file)       // 0x009F5690: here a package takes 48 bytes of the file and holds g_events events
{
    Log(&file == &g_file ? "c%ld " : "!c%ld ", ++g_made); if (g_made == g_bad) throw 1;
    First = Last = End = 0; if (g_events) { First = g_block = (CInputEvent*)malloc(g_events * 0x34); Last = End = First + g_events; for (int i = 0; i < g_events; ++i) First[i].Data[0] = (unsigned char)(i + 1); }
    Rest[0] = g_made; g_position += 48;
}
namespace std { template <class T> class allocator { }; template <class T, class A> class vector { public: T* First; T* Last; T* End; void push_back(const T&); }; }
static void* g_vector;
template <> void std::vector<CInputEventPackage, std::allocator<CInputEventPackage> >::push_back(const CInputEventPackage& package) { g_vector = this; Log("p%ld ", package.Rest[0]); }   // 0x009F6FE0
class CVersion;
class CInputManager { public:
    unsigned long Word[0x80 / 4];
    static void Run(CInputManager& m) { m.LoadAllEventPackages(*(const CVersion*)0, g_file); }          // the version is never read
protected:
    void LoadAllEventPackages(const CVersion& version, CAFile& file);
};
static CInputManager m;
static void Run(long length, long bad, int events)
{
    for (int i = 0; i < 0x20; ++i) m.Word[i] = 0x5A5A5A00 + i;
    g_log[0] = 0; g_position = 0; g_length = length; g_bad = bad; g_events = events; g_made = 0; g_vector = 0; CInputManager::Run(m);
}
static bool Kept() { for (int i = 0; i < 0x20; ++i) if (m.Word[i] != (i == 0x58 / 4 ? 0 : 0x5A5A5A00 + i)) return false; return true; }
int main()
{
    CHECK(sizeof(CInputEventPackage) == 48 && sizeof(CInputEvent) == 0x34);
    Run(12 + 3 * 48, 0, 0); CHECK(strcmp(g_log, "r12 c1 p1 c2 p2 c3 p3 ") == 0 && Kept() && g_vector == &m.Word[0x4c / 4]);
    Run(12 + 48, 0, 2); CHECK(strcmp(g_log, "r12 c1 p1 e1 e2 ") == 0 && Kept());                       // the local package is destroyed after the push
    Run(13, 0, 0); CHECK(strcmp(g_log, "r12 c1 p1 ") == 0 && Kept());                                   // one byte more than the header
    Run(12, 0, 0); CHECK(strcmp(g_log, "r12 ") == 0 && Kept());                                         // the header alone
    Run(12 + 3 * 48, 2, 0); CHECK(strcmp(g_log, "r12 c1 p1 c2 ") == 0 && Kept());                      // the second package is bad
    Run(12 + 3 * 48, 1, 0); CHECK(strcmp(g_log, "r12 c1 ") == 0 && Kept());
    printf("009f5d70_TEST PASS\n");
    return 0;
}
