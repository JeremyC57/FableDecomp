"""gent.py: the tests of C_NSOUND_3 for the rows whose object differs from HEAD's in more than names. Each links the object of its row (tests/ROW.cpp); callees are stubs that write down how they are called"""
import sys; L='SCRATCH/lanes/CD2/'; D=L+'n3/tests/'
sys.path.insert(0,L+'n2'); import gent as G2
PRE,STR=G2.PRE,G2.STR; T={}
def t(r,say,body,head=''): T[r]=f'// Behaviour test of 0x{r.upper()}, run on the object of the row: {say}\n{head}#define ROW "{r}"\n{PRE}'+body.replace('INT_MAIN','int main()\n{').rstrip()+f'\n    if (g_bad) {{ printf("{r}_TEST FAIL\\n"); return 1; }}\n    printf("{r}_TEST PASS\\n");\n    return 0;\n}}\n'
t('00c17740','the owned object; an empty owner is reported with file and line, and answered all the same',STR+'''struct CBankData { long m_a; };
template <class T> class PKCAutoDelete { public: T* GetChecked(); T* Object; };
INT_MAIN
    CBankData data; PKCAutoDelete<CBankData> p; p.Object = &data; CHECK(p.GetChecked() == &data && !g_hooks && !g_breaks && !g_freed && p.Object == &data);
    p.Object = 0; CHECK(p.GetChecked() == 0 && g_hooks == 1 && g_breaks == 1 && g_freed == 1); CHECK(!strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDelete.h(32) : Should have checked first...\\n"));
    g_breaks = 0; g_pfnAssertHook = 0; CHECK(p.GetChecked() == 0 && g_hooks == 1 && g_breaks == 1 && g_freed == 2);
''')
t('00c10dd0','the lock is held around the call and the two bits; then the first function of the object at +0x64 of the owner runs, if there is one','''PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { CHECK(lock == &g_soundSystemLock); Step("L"); }
PKCProtectionInstance::~PKCProtectionInstance() { Step("U"); }
PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { } PKCCriticalSection g_soundSystemLock; static float g_curve; void __stdcall SetRolloffCurve(float curve) { g_curve = curve; Step("c"); }
static long g_m[0x890 / 4], g_o[0x70 / 4]; static long g_flags; struct CPoked { virtual void Poke(); }; void CPoked::Poke() { g_flags = g_m[0x7c8 / 4]; Step("p"); } static CPoked g_poked;
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_m[1] = (long)g_o; g_m[0x7c8 / 4] = 0x18;
    CHECK(m->CSoundEventManager::SetRolloffCurve(0.75f) == 0); ORDER("LcU"); CHECK(g_curve == 0.75f && g_m[0x7c8 / 4] == 0x1e);
    g_o[0x64 / 4] = (long)&g_poked; g_m[0x7c8 / 4] = 1; CHECK(m->CSoundEventManager::SetRolloffCurve(2.5f) == 0); ORDER("LcpU"); CHECK(g_curve == 2.5f && g_flags == 7 && g_m[0x7c8 / 4] == 7);
''','''#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;
''')
t('00c2d2d0','all instances fade out in time 0, then the idle ones start','''static long g_m[0x340 / 4]; static float g_time = 9.0f;
void CInstanceManager::FadeOutAll(float time) { CHECK((void*)this == g_m); g_time = time; Step("f"); } bool CInstanceManager::StartIdleInstances() { CHECK((void*)this == g_m); Step("s"); return true; }
INT_MAIN
    ((CInstanceManager*)g_m)->StopAll(); ORDER("fs"); CHECK(g_time == 0.0f);
''','#define FABLE_RETAIL_CINSTANCEMANAGER_STATE\n#include "libpk/CInstanceManager.h"\n')
OGG='''struct PKCBufferedReaderParams { unsigned long m_words[3]; }; struct SAudioBuffer; struct OggVorbis_File { __int64 m_body[0x2c0 / 8]; }; struct vorbis_comment; struct vorbis_info;
class PKCBufferedReader { public: PKCBufferedReader(void*, const PKCBufferedReaderParams&); ~PKCBufferedReader(); long m_body[0x1c]; };
class IAudioStream { public: virtual ~IAudioStream() { } virtual long GetLength() = 0; virtual long Seek(unsigned long, bool) = 0; virtual long Read(SAudioBuffer*, unsigned long) = 0; virtual long GetRate() = 0; virtual long GetState() = 0; };
class COggVorbisStream : public IAudioStream { public: COggVorbisStream(void*, const PKCBufferedReaderParams&); virtual ~COggVorbisStream(); virtual long GetLength(); virtual long Seek(unsigned long, bool); virtual long Read(SAudioBuffer*, unsigned long); virtual long GetRate(); virtual long GetState(); PKCBufferedReader m_reader; long m_valid, m_opened; OggVorbis_File m_vf; };
static long g_s[0x340 / 4]; static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
PKCBufferedReader::PKCBufferedReader(void*, const PKCBufferedReaderParams&) { } PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); }
COggVorbisStream::~COggVorbisStream() { CHECK((void*)this == g_s); Step("~"); } long COggVorbisStream::GetLength() { return 1; } long COggVorbisStream::Seek(unsigned long, bool) { return 2; } long COggVorbisStream::Read(SAudioBuffer*, unsigned long) { return 3; } long COggVorbisStream::GetRate() { return 4; } long COggVorbisStream::GetState() { return 5; }
extern "C" int __fastcall ov_open_callbacks(void*, OggVorbis_File*, char*, long) { return -1; } extern "C" long __fastcall ov_seekable(OggVorbis_File*) { return 0; } extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File*, int) { return 0; } extern "C" vorbis_info* __fastcall ov_info(OggVorbis_File*, int) { return 0; }
'''
t('00c88870','the destructor runs; the memory is given back only when bit 0 of the argument is set; the object is the answer. The class table comes from the constructor in the same object','''typedef void* (__fastcall* PFNDELETE)(void* self, int unused, unsigned int flags);
'''+OGG+'''INT_MAIN
    PKCBufferedReaderParams params; memset(&params, 0, sizeof(params)); new ((void*)g_s) COggVorbisStream(0, params); g_log[0] = 0; void** table = *(void***)g_s; PFNDELETE f = (PFNDELETE)table[0];
    CHECK(f(g_s, 0, 0) == g_s); ORDER("~r"); CHECK(!g_freed); CHECK(f(g_s, 0, 1) == g_s); ORDER("~rd"); CHECK(g_freed == g_s); g_freed = 0; CHECK(f(g_s, 0, 2) == g_s); ORDER("~r"); CHECK(!g_freed); CHECK(f(g_s, 0, 3) == g_s); ORDER("~rd");
    *(void***)g_s = table; CHECK(((IAudioStream*)g_s)->GetLength() == 1); CHECK(((long (__fastcall*)(void*, int, SAudioBuffer*, unsigned long))table[3])(g_s, 0, 0, 0) == 3);
''','#include <new>\n')
t('00c0a6b0','the destructor runs; the memory is given back only when bit 0 of the argument is set; the object is the answer. The class table is the one of the same object, stored by its constructor',r'''typedef void* (__fastcall* PFNDELETE)(void* self, int unused, unsigned int flags); 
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
INT_MAIN
    CSoundSystemSetup setup; memset(&setup, 0, sizeof(setup)); new ((void*)g_s) CSoundSystem(&setup, 0); g_log[0] = 0; void** table = *(void***)g_s; PFNDELETE f = (PFNDELETE)table[14];
    CHECK(f(g_s, 0, 0) == g_s); ORDER("~"); CHECK(!g_freed); CHECK(f(g_s, 0, 1) == g_s); ORDER("~d"); CHECK(g_freed == g_s); g_freed = 0; CHECK(f(g_s, 0, 2) == g_s); ORDER("~"); CHECK(!g_freed); CHECK(f(g_s, 0, 3) == g_s); ORDER("~d");
    *(void***)g_s = table; ((CSoundSystem*)g_s)->Process(); ((void (__fastcall*)(void*))table[13])(g_s); ORDER("PM");
''','#include <new>\n')
DECL='struct CAudioFormat { unsigned long m_length, m_loopStart, m_loopEnd; unsigned short m_channels, m_codec; unsigned long m_sampleRate; long CheckPlayable(); long HasLoop(); };\n'
t('00c2d7b0','0 for codec 0 and every unknown codec, -1 for the codecs 1 and 2; only the 16-bit codec word counts','''INT_MAIN
    CAudioFormat f; memset(&f, 0xff, sizeof(f)); f.m_codec = 0; CHECK(f.CheckPlayable() == 0); f.m_codec = 1; CHECK(f.CheckPlayable() == -1); f.m_codec = 2; CHECK(f.CheckPlayable() == -1);
    f.m_codec = 3; CHECK(f.CheckPlayable() == 0); f.m_codec = 0xffff; CHECK(f.CheckPlayable() == 0); f.m_codec = 0x101; CHECK(f.CheckPlayable() == 0); memset(&f, 0, sizeof(f)); f.m_codec = 2; CHECK(f.CheckPlayable() == -1);
''',DECL)
t('00c2d8e0','1 when loop start or loop end is set, else 0; no other member counts','''INT_MAIN
    CAudioFormat f; memset(&f, 0xff, sizeof(f)); f.m_loopStart = f.m_loopEnd = 0; CHECK(f.HasLoop() == 0); f.m_loopStart = 5; CHECK(f.HasLoop() == 1); f.m_loopStart = 0; f.m_loopEnd = 0x80000000; CHECK(f.HasLoop() == 1); f.m_loopStart = 1; CHECK(f.HasLoop() == 1);
''',DECL)
