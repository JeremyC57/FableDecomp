// Behaviour test of 0x00C094A0, the parent of the unwind row 0x01210BAE, run on the object of the row: the words of the settings record, the calls in their order, five objects with this system as argument, every member; the file manager is a wrapper around the game's own or the default one; on an exception all that lives is destroyed
#include <new>
#define ROW "01210bae"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
struct CSoundSystem; class CStreamSoundBank; class PKCFileManager; struct CSteeringWorldEntry; struct PKCTRAllocator; struct CSoundSystemSetup { long m_words[11]; };
namespace LHA { class CBinaryDataWriter; class CInitialiseAtmosOptions; class CInitialiseMusicOptions; class CLoadBankOptions; class CAtmosSystem; class CMusicSystem; class CEngine; class CMixer; class CEventTriggers; class CCustomDrivers; class CBank; class CDebugSystem; }
struct CSoundSystem {
    virtual void Process(); virtual bool ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&); virtual void EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&); virtual LHA::CAtmosSystem* GetAtmosSystem();
    virtual void EnableMusicSystem(const LHA::CInitialiseMusicOptions&); virtual LHA::CMusicSystem* GetMusicSystem(); virtual LHA::CEngine* GetEngine(); virtual LHA::CMixer* GetMixer(); virtual LHA::CEventTriggers* GetEventTriggers(); virtual LHA::CCustomDrivers* GetCustomDrivers();
    virtual LHA::CBank* LoadBank(const unsigned short*, const LHA::CLoadBankOptions&); virtual void SetBankParsingBufferSize(unsigned int); virtual LHA::CDebugSystem* GetDebugSystem(); virtual void DeleteMe(); virtual ~CSoundSystem(); CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*); long m_body[0x20];
};
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_body[6]; }; class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection*); ~PKCProtectionInstance(); };
template <class T> class PKCTRList { public: virtual void MorphToArray(); virtual void MorphToTree(); virtual T* Find(const T*); virtual void Remove(T*); virtual void Add(T*); virtual void ForEach(void*); virtual T* GetFirst(); virtual T* GetLast(); virtual T* GetItemByIndex(long); virtual void Reserve(long); virtual long GetCount(); };
template <class T> class PKCTRUnkeyedList { public: virtual int IsEqual(const void*, const void*) const; virtual int IsLess(const void*, const void*) const; virtual int IsKeyEqual(const void*, const void*) const; virtual int IsKeyLess(const void*, const void*) const; virtual void TransferAllFrom(PKCTRList<T>*); };
struct CAudioParamBlock { CAudioParamBlock(CSoundSystem*); }; static long g_s[0x84 / 4]; static int g_at; static void* g_this[12]; static long g_arg[12]; static void Rec(void* self, const void* arg, const char* what) { g_this[g_at] = self; g_arg[g_at++] = (long)arg; Step(what); Throw(); }
CAudioParamBlock::CAudioParamBlock(CSoundSystem* s) { Fuse(); Rec(this, s, "p"); } class CItemDispatcher { public: CItemDispatcher(); ~CItemDispatcher(); }; CItemDispatcher::CItemDispatcher() { Fuse(); CHECK((void*)this == g_s + 15); Step("i"); } CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); }
class CForwardingFileManager { public: CForwardingFileManager(PKCFileManager*); }; CForwardingFileManager::CForwardingFileManager(PKCFileManager* f) { Fuse(); Rec(this, f, "f"); } class PKCDefaultFileManager { public: PKCDefaultFileManager(unsigned long); }; PKCDefaultFileManager::PKCDefaultFileManager(unsigned long n) { Fuse(); Rec(this, (void*)n, "g"); }
struct CSoundEventManager { CSoundEventManager(CSoundSystem*, long, long, long, float, float, CSteeringWorldEntry*); }; CSoundEventManager::CSoundEventManager(CSoundSystem* s, long events, long players, long heap, float a, float b, CSteeringWorldEntry* e) { Fuse(); CHECK(events == 512 && players == 64 && heap == 0xa00000 && a == 100.0f && b == 100.0f && e == (CSteeringWorldEntry*)0x77); Rec(this, s, "e"); }
class PKCEventTriggers { public: PKCEventTriggers(CSoundSystem*); }; PKCEventTriggers::PKCEventTriggers(CSoundSystem* s) { Fuse(); Rec(this, s, "t"); } class PKCCustomDrivers { public: PKCCustomDrivers(void*); }; PKCCustomDrivers::PKCCustomDrivers(void* s) { Fuse(); Rec(this, s, "c"); }
class PKCTRRedblackTree { public: PKCTRRedblackTree(PKCTRAllocator*); virtual ~PKCTRRedblackTree(); }; PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* a) { Fuse(); CHECK((void*)this == g_s + 3 && !a); Step("T"); } PKCTRRedblackTree::~PKCTRRedblackTree() { CHECK((void*)this == g_s + 3); Step("X"); }
typedef PKCTRList<CStreamSoundBank> L; typedef PKCTRUnkeyedList<CStreamSoundBank> U;
static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); } static char g_mem[6][0x900]; static unsigned g_size[6]; static int g_n, g_none; void* __cdecl operator new(unsigned int size) { Fuse(); int k = g_n++; g_size[k % 6] = size; return g_none ? 0 : g_mem[k % 6]; }
CSoundSystem::~CSoundSystem() { CHECK((void*)this == g_s); Step("~"); }
bool g_SoundSystemActive; void (__fastcall* g_pfnAssertHook)(const char*); PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { } PKCCriticalSection g_soundSystemLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* l) { Fuse(); CHECK(l == &g_soundSystemLock); Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { Step("U"); Late(); }
static float g_f[3]; void __fastcall NullAssertHook(const char*);
void __fastcall SetSteeringWorld(void* d) { Fuse(); CHECK(d == (void*)0x2828 && !g_s[13] && !g_s[14] && !g_s[23] && !g_s[24] && !g_s[25] && !g_s[26] && !g_s[27]); Step("w"); } void __fastcall SetSteeringOption(int o, bool on) { Fuse(); CHECK(on && g_pfnAssertHook == NullAssertHook); Step(o == 0 ? "0" : o == 1 ? "1" : "!"); } void __fastcall SetSteeringMode(int a, int b, int c) { Fuse(); CHECK(a == 2 && b == 8 && c == 1 && !g_SoundSystemActive); Step("m"); } void __stdcall SetRolloffCurve(float c) { Fuse(); CHECK(g_SoundSystemActive); g_f[0] = c; Step("r"); } void __stdcall SetDefaultRange(float a, float b) { Fuse(); g_f[1] = a; g_f[2] = b; Step("d"); } void __fastcall NullAssertHook(const char*) { }
// the functions that the constructor in the same object and the class tables name; of the table only three slots are used here
void CSoundSystem::Process() { Fuse(); Step("P"); } bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { return false; } void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) { } LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return 0; } void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { }
LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { return 0; } LHA::CEngine* CSoundSystem::GetEngine() { return 0; } LHA::CMixer* CSoundSystem::GetMixer() { return 0; } LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { return 0; } LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { return 0; }
LHA::CBank* CSoundSystem::LoadBank(const unsigned short*, const LHA::CLoadBankOptions&) { return 0; } void CSoundSystem::SetBankParsingBufferSize(unsigned int) { } LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { return 0; } void CSoundSystem::DeleteMe() { Fuse(); Step("M"); }
template<> void L::Add(CStreamSoundBank*) { } template<> void L::Remove(CStreamSoundBank*) { } template<> CStreamSoundBank* L::Find(const CStreamSoundBank*) { return 0; } template<> void L::ForEach(void*) { } template<> long L::GetCount() { return 0; } template<> CStreamSoundBank* L::GetFirst() { return 0; } template<> CStreamSoundBank* L::GetLast() { return 0; }
template<> CStreamSoundBank* L::GetItemByIndex(long) { return 0; } template<> void L::Reserve(long) { } template<> void L::MorphToArray() { } template<> void L::MorphToTree() { }
template<> int U::IsEqual(const void*, const void*) const { return 0; } template<> int U::IsLess(const void*, const void*) const { return 0x77; } template<> int U::IsKeyEqual(const void*, const void*) const { return 0; } template<> int U::IsKeyLess(const void*, const void*) const { return 0; } template<> void U::TransferAllFrom(L*) { }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
struct Setup { unsigned players, voices, heap; int process; float rate; PKCFileManager* files; float curve, nearest, farthest; void* window; void* debug; const char* path; };
static void Run(Setup* s) { memset(g_s, 0x55, sizeof g_s); g_at = g_n = 0; g_log[0] = 0; g_SoundSystemActive = false; g_pfnAssertHook = 0; void* p = new (Dirty((void*)g_s)) CSoundSystem((CSoundSystemSetup*)s, (CSteeringWorldEntry*)0x77); CHECK(p == g_s); }
int main()
{
    Setup s = { 64, 512, 0xa00000, 7, 15.0f, (PKCFileManager*)0x1414, 0.25f, 1.5f, 30.0f, (void*)0x2424, (void*)0x2828, "x" }; Run(&s); ORDER("TiwL01mrdfpetcU"); CHECK(g_f[0] == 0.25f && g_f[1] == 1.5f && g_f[2] == 30.0f && g_n == 5 && g_SoundSystemActive);
    static const unsigned size[5] = { 8, 0x3c8, 0x890, 8, 12 }; static const int at[5] = { 0x5c / 4, 0x34 / 4, 0x38 / 4, 0x68 / 4, 0x6c / 4 }; for (int i = 0; i < 5; ++i) CHECK(g_size[i] == size[i] && g_s[at[i]] == (long)g_mem[i] && g_this[i] == g_mem[i] && g_arg[i] == (i ? (long)g_s : 0x1414));
    CHECK(g_s[2] == (long)(g_s + 3) && g_s[24] == 0 && g_s[25] == 0 && *(float*)&g_s[28] == 15.0f && g_s[29] == 7 && g_s[30] == 0 && g_s[31] == 0 && g_s[32] == 0x1000); ((CSoundSystem*)g_s)->Process(); ORDER("P");
    void** list = (void**)g_s[1]; CHECK(list != 0 && list != *(void***)g_s && ((int (__fastcall*)(void*, int, const void*, const void*))list[1])(g_s + 1, 0, 0, 0) == 0x77);
    s.files = 0; Run(&s); ORDER("TiwL01mrdgpetcU"); CHECK(g_size[0] == 0x88 && g_arg[0] == 1 && g_s[23] == (long)g_mem[0]); g_none = 1; Run(&s); ORDER("TiwL01mrdU"); CHECK(!g_s[23] && !g_s[13] && !g_s[14] && !g_s[26] && !g_s[27]); s.files = (PKCFileManager*)0x1414; Run(&s); ORDER("TiwL01mrdU"); CHECK(!g_s[23]); g_none = 0;
    UNW(Run(&s), "TiwL01mrdfdUIX"); CHECK(g_freed == g_mem[0]);
    s.files = 0; Run(&s); { long own = g_s[0], list = g_s[1]; int caught = 0; g_fuse = 1; try { Run(&s); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != own && g_s[1] != list); }   // the tree throws: the tables of the bases stand in the object again
    s.files = (PKCFileManager*)0x1414; for (int kind = 0; kind < 2; ++kind) { SWEEP((g_freed = 0, Run(&s)), Cnt('T') == Cnt('X') && Cnt('i') == Cnt('I') && Cnt('L') == Cnt('U') && (g_n == g_at ? !g_freed : g_n == g_at + 1 && g_freed == g_mem[g_n - 1]), 40); LATE((g_freed = 0, Run(&s)), Cnt('T') == Cnt('X') && Cnt('i') == Cnt('I') && Cnt('L') == Cnt('U') && (g_n == g_at ? !g_freed : g_n == g_at + 1 && g_freed == g_mem[g_n - 1])); s.files = 0; }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("01210bae_TEST FAIL\n"); return 1; }
    printf("01210bae_TEST PASS\n");
    return 0;
}
