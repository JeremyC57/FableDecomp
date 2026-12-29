// Behaviour test of 0x00C09380, run on the object of the row: the music stops and is waited for, the drivers go, then the banks, 200 ms of sleep, the atmosphere system; music player, triggers, events, mixer and file manager follow, each only when there is one; the flag is cleared and the members are destroyed
#include <new>
#define ROW "00c09380"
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
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
struct CSoundSystem; class CStreamSoundBank; class PKCFileManager; struct CSteeringWorldEntry; struct PKCTRAllocator; struct CSoundSystemSetup { long m_words[11]; };
namespace LHA { class CBinaryDataWriter; class CInitialiseAtmosOptions; class CInitialiseMusicOptions; class CLoadBankOptions; class CAtmosSystem; class CMusicSystem; class CEngine; class CMixer; class CEventTriggers; class CCustomDrivers; class CBank; class CDebugSystem; }
struct CSoundSystem {
    virtual void Process(); virtual bool ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&); virtual void EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&); virtual LHA::CAtmosSystem* GetAtmosSystem();
    virtual void EnableMusicSystem(const LHA::CInitialiseMusicOptions&); virtual LHA::CMusicSystem* GetMusicSystem(); virtual LHA::CEngine* GetEngine(); virtual LHA::CMixer* GetMixer(); virtual LHA::CEventTriggers* GetEventTriggers(); virtual LHA::CCustomDrivers* GetCustomDrivers();
    virtual LHA::CBank* LoadBank(const unsigned short*, const LHA::CLoadBankOptions&); virtual void SetBankParsingBufferSize(unsigned int); virtual LHA::CDebugSystem* GetDebugSystem(); virtual void DeleteMe(); virtual ~CSoundSystem(); void StopMusic(); void WaitForMusic(); void DeleteAllBanks(); void DeleteAtmosSystem(); CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*); long m_body[0x20];
};
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_body[6]; }; class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection*); ~PKCProtectionInstance(); };
template <class T> class PKCTRList { public: virtual void MorphToArray(); virtual void MorphToTree(); virtual T* Find(const T*); virtual void Remove(T*); virtual void Add(T*); virtual void ForEach(void*); virtual T* GetFirst(); virtual T* GetLast(); virtual T* GetItemByIndex(long); virtual void Reserve(long); virtual long GetCount(); };
template <class T> class PKCTRUnkeyedList { public: virtual int IsEqual(const void*, const void*) const; virtual int IsLess(const void*, const void*) const; virtual int IsKeyEqual(const void*, const void*) const; virtual int IsKeyLess(const void*, const void*) const; virtual void TransferAllFrom(PKCTRList<T>*); };
struct CAudioParamBlock { ~CAudioParamBlock(); }; static long g_s[0x84 / 4]; static char g_part[6][16]; CAudioParamBlock::~CAudioParamBlock() { CHECK((void*)this == g_part[0]); Step("p"); } class CItemDispatcher { public: CItemDispatcher(); ~CItemDispatcher(); }; CItemDispatcher::CItemDispatcher() { } static int g_burst; CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); if (g_burst == 1) { g_burst = 0; throw 4; } }
class CForwardingFileManager { public: CForwardingFileManager(PKCFileManager*); }; CForwardingFileManager::CForwardingFileManager(PKCFileManager*) { } class PKCDefaultFileManager { public: PKCDefaultFileManager(unsigned long); }; PKCDefaultFileManager::PKCDefaultFileManager(unsigned long) { }
struct CSoundEventManager { ~CSoundEventManager(); }; CSoundEventManager::~CSoundEventManager() { CHECK((void*)this == g_part[1]); Step("e"); }
class PKCEventTriggers { public: PKCEventTriggers(CSoundSystem*); }; PKCEventTriggers::PKCEventTriggers(CSoundSystem*) { } class PKCCustomDrivers { public: ~PKCCustomDrivers(); }; PKCCustomDrivers::~PKCCustomDrivers() { CHECK((void*)this == g_part[2]); Step("c"); }
static void Gone(void*); class PKCTRRedblackTree { public: PKCTRRedblackTree(PKCTRAllocator*); virtual ~PKCTRRedblackTree(); }; PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) { } PKCTRRedblackTree::~PKCTRRedblackTree() { Gone(this); }
typedef PKCTRList<CStreamSoundBank> L; typedef PKCTRUnkeyedList<CStreamSoundBank> U;
void __cdecl operator delete(void* p) { int k = (int)(((char*)p - g_part[0]) / 16); CHECK(!p || p == g_part[k]); char b[3] = { 'd', (char)(p ? '0' + k : '-'), 0 }; Step(b); }
bool g_SoundSystemActive; void (__fastcall* g_pfnAssertHook)(const char*); PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { } PKCCriticalSection g_soundSystemLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*) { } PKCProtectionInstance::~PKCProtectionInstance() { }
void __fastcall SetSteeringWorld(void*) { } void __fastcall SetSteeringOption(int, bool) { } void __fastcall SetSteeringMode(int, int, int) { } void __stdcall SetRolloffCurve(float) { } void __stdcall SetDefaultRange(float, float) { } void __fastcall NullAssertHook(const char*) { }
// the functions that the constructor in the same object and the class tables name; of the table only three slots are used here
void CSoundSystem::Process() { Fuse(); Step("P"); } bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { return false; } void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) { } LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return (LHA::CAtmosSystem*)0x77; } void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { }
LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { return 0; } LHA::CEngine* CSoundSystem::GetEngine() { return 0; } LHA::CMixer* CSoundSystem::GetMixer() { return 0; } LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { return 0; } LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { return 0; }
LHA::CBank* CSoundSystem::LoadBank(const unsigned short*, const LHA::CLoadBankOptions&) { return 0; } void CSoundSystem::SetBankParsingBufferSize(unsigned int) { } LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { return 0; } void CSoundSystem::DeleteMe() { Fuse(); Step("M"); }
template<> void L::Add(CStreamSoundBank*) { } template<> void L::Remove(CStreamSoundBank*) { } template<> CStreamSoundBank* L::Find(const CStreamSoundBank*) { return 0; } template<> void L::ForEach(void*) { } template<> long L::GetCount() { return 0; } template<> CStreamSoundBank* L::GetFirst() { return 0; } template<> CStreamSoundBank* L::GetLast() { return 0; }
template<> CStreamSoundBank* L::GetItemByIndex(long) { return 0; } template<> void L::Reserve(long) { } template<> void L::MorphToArray() { } template<> void L::MorphToTree() { }
template<> int U::IsEqual(const void*, const void*) const { return 0; } template<> int U::IsLess(const void*, const void*) const { return 0x77; } template<> int U::IsKeyEqual(const void*, const void*) const { return 0; } template<> int U::IsKeyLess(const void*, const void*) const { return 0; } template<> void U::TransferAllFrom(L*) { }
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
static long g_own; void CSoundSystem::StopMusic() { Fuse(); CHECK((void*)this == g_s && GetAtmosSystem() == (LHA::CAtmosSystem*)0x77); g_own = g_s[0]; Step("s"); Throw(); } void CSoundSystem::WaitForMusic() { Fuse(); CHECK((void*)this == g_s); Step("w"); } void CSoundSystem::DeleteAllBanks() { Fuse(); CHECK((void*)this == g_s && !g_s[27]); Step("b"); } void CSoundSystem::DeleteAtmosSystem() { Fuse(); CHECK((void*)this == g_s); Step("a"); }
static void __stdcall MySleep(unsigned long ms) { Fuse(); CHECK(ms == 200); Step("z"); } struct Two { virtual void* Zero(int flag) { Fuse(); CHECK(flag == 1 && (void*)this == &g_two[0]); Step("m"); return 0; } virtual void* One(int flag) { Fuse(); CHECK(flag == 1 && (void*)this == &g_two[1]); Step("f"); return 0; } static Two g_two[2]; }; Two Two::g_two[2];
typedef int (__fastcall* LESS)(void*, int, const void*, const void*); static long g_list; static void Gone(void* tree) { CHECK(tree == g_s + 3 && ((LESS*)g_s[1])[1](g_s + 1, 0, 0, 0) == 0x77); g_list = g_s[1]; Step("X"); if (g_burst == 2) { g_burst = 0; throw 4; } }
struct Holder { CSoundSystem part; ~Holder() { } };
static void Parts() { static const int at[6] = { 13, 14, 27, 26, 24, 23 }; for (int i = 0; i < 6; ++i) g_s[at[i]] = i < 4 ? (long)g_part[i] : (long)&Two::g_two[i - 4]; }
int main()
{
    Hook("Sleep", MySleep); g_SoundSystemActive = true; Dirty((Holder*)g_s)->~Holder(); ORDER("swbzad-IX"); CHECK(!g_SoundSystemActive);
    g_s[0x34 / 4] = (long)g_part[0]; g_s[0x38 / 4] = (long)g_part[1]; g_s[0x6c / 4] = (long)g_part[2]; g_s[0x68 / 4] = (long)g_part[3]; g_s[0x60 / 4] = (long)&Two::g_two[0]; g_s[0x5c / 4] = (long)&Two::g_two[1]; g_SoundSystemActive = true; Dirty((Holder*)g_s)->~Holder(); ORDER("swcd2bzamd3ed1pd0fIX"); CHECK(!g_SoundSystemActive);
    CHECK(!g_s[13] && !g_s[14] && !g_s[27] && !g_s[26] && !g_s[24] && !g_s[23]); UNW(Dirty((Holder*)g_s)->~Holder(), "sIX");
    Parts(); Dirty((Holder*)g_s)->~Holder(); CHECK(g_s[0] != g_own && g_s[1] != g_list);   // the tables of the bases stand in the object at the end
    for (int late = 1; late < 3; ++late) { int caught = 0; Parts(); g_log[0] = 0; g_burst = late; try { Dirty((Holder*)g_s)->~Holder(); } catch (int) { caught = 1; } CHECK(caught && Cnt('I') == 1 && Cnt('X') == 1 && g_s[1] != g_list); }   // a member that throws while it is destroyed: the others go all the same, none twice
    SWEEP((Parts(), Dirty((Holder*)g_s)->~Holder()), Cnt('I') == 1 && Cnt('X') == 1, 40);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c09380_TEST FAIL\n"); return 1; }
    printf("00c09380_TEST PASS\n");
    return 0;
}
