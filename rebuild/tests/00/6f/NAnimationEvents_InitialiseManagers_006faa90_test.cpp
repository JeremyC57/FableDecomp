// Behaviour test for 0x006FAA90 NAnimationEvents::InitialiseManagers(const CMeshDataBank&), run on the object of the row:
// two managers of 0x40 bytes bound to the bank, the first with game_animation_events.h and embedded events, the second with sound_animation_events.h and
// without; empty extra-event maps, a clean saved-copy flag; each is given to Reset of its own counted pointer and every string temporary is destroyed.
// The class table of the managers (0x01264974 in Fable.exe) has GetEvents in its only slot: the slot is compared with GetEvents and called through.
// A manager that cannot be allocated: Reset gets null and nothing else of it runs.
#include <cstdio>
#include <cstdlib>
#include <cstring>

class CCharString { public: void* PStringData; };
class CMeshDataBank { public: int Id; };

// wide strings: a text in a fixed store; the live ones are counted
static int g_live = 0, g_bad = 0;
struct SText { unsigned short Text[64]; };
class CWideString { public: SText* PStringData; CWideString(SText* t) : PStringData(t) { } CWideString(const CWideString&); ~CWideString(); };
CWideString::~CWideString() { if (!PStringData) g_bad |= 1; std::free(PStringData); PStringData = 0; --g_live; }
static SText* NewText(const char* a, const unsigned short* b)
{
    SText* t = (SText*)std::calloc(1, sizeof(SText)); int n = 0;
    while (*a) t->Text[n++] = (unsigned char)*a++;
    while (b && *b) t->Text[n++] = *b++;
    ++g_live;
    return t;
}
CWideString::CWideString(const CWideString& o) : PStringData((SText*)std::malloc(sizeof(SText))) { *PStringData = *o.PStringData; ++g_live; }
namespace NResourceDirectoryNames { CWideString __fastcall GetDefDir(); }
// returned by a hidden pointer: the class has a destructor
CWideString __fastcall NResourceDirectoryNames::GetDefDir() { return CWideString(NewText("defs/", 0)); }
CWideString __fastcall operator+(const CWideString& left, const unsigned short* right)
{
    char a[64]; int i = 0;
    do a[i] = (char)left.PStringData->Text[i]; while (a[i++]);
    return CWideString(NewText(a, right));
}

// the symbol map inside the manager (+0x08, 0x24 bytes): its constructor and LoadFromFile leave their marks
static char g_file[2][64]; static void* g_map[2]; static int g_loads = 0;
class CSymbolMap { public: CSymbolMap(); bool LoadFromFile(const CWideString&); int Made; char* File; int Rest[7]; };
CSymbolMap::CSymbolMap() : Made(0x5A5A), File(0) { }
bool CSymbolMap::LoadFromFile(const CWideString& name)
{
    if (g_loads > 1) { g_bad |= 2; return false; }
    if (Made != 0x5A5A) g_bad |= 4;                                  // the constructor runs first
    for (int i = 0; (g_file[g_loads][i] = (char)name.PStringData->Text[i]) != 0; ++i) { }
    File = g_file[g_loads]; g_map[g_loads++] = this;
    return true;
}

namespace std {
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* First; T* Last; T* End; };
}
typedef std::vector<std::pair<CCharString, float> > EventList;
namespace NAnimationEvents {
class CManager { public:
    virtual void GetEvents(unsigned long anim, EventList& events) const;     // slot 0
    const CMeshDataBank* MeshDataBank;                                       // +0x04
    CSymbolMap EventSymbolMap;                                               // +0x08
    void* First; void* Last; void* End; unsigned char Compare; bool Dirty; char Pad[2];   // +0x2C AnimToExtraEventsMap
    bool DifferentToSavedCopy;                                               // +0x3C
    bool UseEmbeddedEvents;                                                  // +0x3D
};
}
using NAnimationEvents::CManager;
class CCPPointerInfo;
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; void Reset(T* data); };
namespace NAnimationEvents {
extern CCountedPointer<CManager> PGameEventManager, PSoundEventManager;
CCountedPointer<CManager> PGameEventManager = { 0, 0 }, PSoundEventManager = { 0, 0 };
void __fastcall InitialiseManagers(const CMeshDataBank& bank);
}
static int g_resets = 0; static void* g_reset_of[2];
template <> void CCountedPointer<CManager>::Reset(CManager* data) { if (g_resets < 2) g_reset_of[g_resets] = this; ++g_resets; Data = data; }

// GetEvents of the test: remembers how it was called
static const CManager* g_this = 0; static unsigned long g_anim = 0; static EventList* g_events = 0; static int g_calls = 0;
void CManager::GetEvents(unsigned long anim, EventList& events) const { g_this = this; g_anim = anim; g_events = &events; ++g_calls; }
extern "C" void GetEventsOfTheTest();                                         // the address of that function
#pragma comment(linker, "/alternatename:_GetEventsOfTheTest=?GetEvents@CManager@NAnimationEvents@@UBEXKAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z")

// operator new of the row: memory full of 0xCC, null when the test says so
static int g_news = 0, g_fail = 0; static size_t g_size[4];
void* __cdecl operator new(size_t size)
{
    if (g_news < 4) g_size[g_news] = size;
    ++g_news;
    if (g_fail) return 0;
    void* p = std::malloc(size + 16); std::memset(p, 0xCC, size + 16); return p;
}
void __cdecl operator delete(void* p) { std::free(p); }

#define CHECK(c) do { if (!(c)) { std::printf("line %d: %s\n", __LINE__, #c); g_bad |= 8; } } while (0)
static void CheckManager(CManager* m, const CMeshDataBank& bank, int n, const char* file, bool embedded)
{
    CHECK(m != 0); if (!m) return;
    CHECK(m->MeshDataBank == &bank); CHECK(g_map[n] == &m->EventSymbolMap); CHECK(m->EventSymbolMap.File == g_file[n]); CHECK(std::strcmp(g_file[n], file) == 0);
    CHECK(m->First == 0 && m->Last == 0 && m->End == 0); CHECK(*(unsigned char*)&m->Dirty == 0); CHECK(*(unsigned char*)&m->DifferentToSavedCopy == 0);
    CHECK(*(unsigned char*)&m->UseEmbeddedEvents == (embedded ? 1 : 0));
    CHECK((*(void***)m)[0] == (void*)&GetEventsOfTheTest);                    // the slot itself
    EventList events = { 0, 0, 0 }; int calls = g_calls;
    m->GetEvents(0x1234 + n, events);                                        // a call through the table
    CHECK(g_calls == calls + 1); CHECK(g_this == m); CHECK(g_anim == 0x1234ul + n); CHECK(g_events == &events);
}

int main()
{
    static CMeshDataBank bank = { 1 };
    CHECK((char*)&((CManager*)0)->UseEmbeddedEvents == (char*)0x3D);
    NAnimationEvents::InitialiseManagers(bank);
    CHECK(g_news == 2 && g_size[0] == 0x40 && g_size[1] == 0x40); CHECK(g_loads == 2); CHECK(g_live == 0);
    CHECK(g_resets == 2 && g_reset_of[0] == &NAnimationEvents::PGameEventManager && g_reset_of[1] == &NAnimationEvents::PSoundEventManager);
    CManager* game = NAnimationEvents::PGameEventManager.Data; CManager* sound = NAnimationEvents::PSoundEventManager.Data;
    CHECK(game != sound);
    CheckManager(game, bank, 0, "defs/game_animation_events.h", true);
    CheckManager(sound, bank, 1, "defs/sound_animation_events.h", false);
    g_fail = 1; g_resets = 0; g_loads = 0;
    NAnimationEvents::InitialiseManagers(bank);
    CHECK(g_resets == 2 && g_loads == 0 && g_live == 0);
    CHECK(NAnimationEvents::PGameEventManager.Data == 0 && NAnimationEvents::PSoundEventManager.Data == 0);
    if (g_bad) { std::printf("006faa90_TEST FAIL\n"); return 1; }
    std::printf("006faa90_TEST PASS\n");
    return 0;
}
