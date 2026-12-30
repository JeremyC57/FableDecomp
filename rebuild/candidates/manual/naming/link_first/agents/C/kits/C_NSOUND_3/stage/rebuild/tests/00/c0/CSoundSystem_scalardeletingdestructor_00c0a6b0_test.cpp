// Behaviour test of 0x00C0A6B0, run on the object of the row: the destructor runs; the memory is given back only when bit 0 of the argument is set; the object is the answer. The class table is the one of the same object, stored by its constructor
#include <new>
#define ROW "00c0a6b0"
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
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
typedef void* (__fastcall* PFNDELETE)(void* self, int unused, unsigned int flags); 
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
struct CAudioParamBlock { CAudioParamBlock(CSoundSystem*); }; CAudioParamBlock::CAudioParamBlock(CSoundSystem*) { } class CItemDispatcher { public: CItemDispatcher(); ~CItemDispatcher(); }; CItemDispatcher::CItemDispatcher() { } CItemDispatcher::~CItemDispatcher() { }
class CForwardingFileManager { public: CForwardingFileManager(PKCFileManager*); }; CForwardingFileManager::CForwardingFileManager(PKCFileManager*) { } class PKCDefaultFileManager { public: PKCDefaultFileManager(unsigned long); }; PKCDefaultFileManager::PKCDefaultFileManager(unsigned long) { }
struct CSoundEventManager { CSoundEventManager(CSoundSystem*, long, long, long, float, float, CSteeringWorldEntry*); }; CSoundEventManager::CSoundEventManager(CSoundSystem*, long, long, long, float, float, CSteeringWorldEntry*) { }
class PKCEventTriggers { public: PKCEventTriggers(CSoundSystem*); }; PKCEventTriggers::PKCEventTriggers(CSoundSystem*) { } class PKCCustomDrivers { public: PKCCustomDrivers(void*); }; PKCCustomDrivers::PKCCustomDrivers(void*) { }
class PKCTRRedblackTree { public: PKCTRRedblackTree(PKCTRAllocator*); virtual ~PKCTRRedblackTree(); }; PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) { } PKCTRRedblackTree::~PKCTRRedblackTree() { }
typedef PKCTRList<CStreamSoundBank> L; typedef PKCTRUnkeyedList<CStreamSoundBank> U;
static long g_s[0x84 / 4]; static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); } static char g_mem[0x1000]; void* __cdecl operator new(unsigned int) { return g_mem; }
CSoundSystem::~CSoundSystem() { CHECK((void*)this == g_s); Step("~"); }
bool g_SoundSystemActive; void (__fastcall* g_pfnAssertHook)(const char*); PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { } PKCCriticalSection g_soundSystemLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*) { } PKCProtectionInstance::~PKCProtectionInstance() { }
void __fastcall SetSteeringWorld(void*) { } void __fastcall SetSteeringOption(int, bool) { } void __fastcall SetSteeringMode(int, int, int) { } void __stdcall SetRolloffCurve(float) { } void __stdcall SetDefaultRange(float, float) { } void __fastcall NullAssertHook(const char*) { }
// the functions that the constructor in the same object and the class tables name; of the table only three slots are used here
void CSoundSystem::Process() { Step("P"); } bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { return false; } void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) { } LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return 0; } void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { }
LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { return 0; } LHA::CEngine* CSoundSystem::GetEngine() { return 0; } LHA::CMixer* CSoundSystem::GetMixer() { return 0; } LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { return 0; } LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { return 0; }
LHA::CBank* CSoundSystem::LoadBank(const unsigned short*, const LHA::CLoadBankOptions&) { return 0; } void CSoundSystem::SetBankParsingBufferSize(unsigned int) { } LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { return 0; } void CSoundSystem::DeleteMe() { Step("M"); }
template<> void L::Add(CStreamSoundBank*) { } template<> void L::Remove(CStreamSoundBank*) { } template<> CStreamSoundBank* L::Find(const CStreamSoundBank*) { return 0; } template<> void L::ForEach(void*) { } template<> long L::GetCount() { return 0; } template<> CStreamSoundBank* L::GetFirst() { return 0; } template<> CStreamSoundBank* L::GetLast() { return 0; }
template<> CStreamSoundBank* L::GetItemByIndex(long) { return 0; } template<> void L::Reserve(long) { } template<> void L::MorphToArray() { } template<> void L::MorphToTree() { }
template<> int U::IsEqual(const void*, const void*) const { return 0; } template<> int U::IsLess(const void*, const void*) const { return 0; } template<> int U::IsKeyEqual(const void*, const void*) const { return 0; } template<> int U::IsKeyLess(const void*, const void*) const { return 0; } template<> void U::TransferAllFrom(L*) { }
int main()
{
    CSoundSystemSetup setup; memset(&setup, 0, sizeof(setup)); new ((void*)g_s) CSoundSystem(&setup, 0); g_log[0] = 0; void** table = *(void***)g_s; PFNDELETE f = (PFNDELETE)table[14];
    CHECK((Fill(), f(g_s, 0, 0)) == g_s); ORDER("~"); CHECK(!g_freed); CHECK((Fill(), f(g_s, 0, 1)) == g_s); ORDER("~d"); CHECK(g_freed == g_s); g_freed = 0; CHECK((Fill(), f(g_s, 0, 2)) == g_s); ORDER("~"); CHECK(!g_freed); CHECK((Fill(), f(g_s, 0, 3)) == g_s); ORDER("~d");
    *(void***)g_s = table; ((CSoundSystem*)g_s)->Process(); ((void (__fastcall*)(void*))table[13])(g_s); ORDER("PM");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c0a6b0_TEST FAIL\n"); return 1; }
    printf("00c0a6b0_TEST PASS\n");
    return 0;
}
