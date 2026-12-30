"""gent3.py: own-object tests of the other rows of C_NSOUND_3 (imported by gent.py's main); t(row, what, body, head)"""
from tst import t,T,PRE,STR
UNW='''#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
'''
LK='''class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
PKCCriticalSection g_soundSystemLock; static int g_depth;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { CHECK(lock == &g_soundSystemLock); ++g_depth; m_words[0] = 0x4c4f434b; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_words[0] == 0x4c4f434b); --g_depth; Step("U"); }
'''+UNW
# an import of the program (Sleep, CreateThread ..) goes to a function of the test: the slot in the import table is replaced
IMP='''extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
'''
# slots of a class table: every wrong slot is reported
SL='''typedef void* (__fastcall* SLOT)(void* self, int, void* argument); static void* __fastcall Wrong(void*, int, void*) { CHECK(!"another slot of the class table"); return 0; }
struct Table { SLOT slot[24]; Table() { for (int i = 0; i < 24; ++i) slot[i] = Wrong; } };
'''
t('00c08a80','the music player at +0x60, when there is one, is told to stop under the lock',LK+'''class CSoundPlayer { public: void StopAll(); }; struct CSoundSystem { void StopMusic(); }; static long g_s[0x84 / 4], g_p[6];
void CSoundPlayer::StopAll() { CHECK((void*)this == g_p && g_depth == 1); Step("s"); Throw(); }
INT_MAIN
    CSoundSystem* s = (CSoundSystem*)g_s; for (int i = 0; i < 0x84 / 4; ++i) g_s[i] = 0x7000 + i; g_s[0x18] = 0; s->StopMusic(); ORDER("LU"); g_s[0x18] = (long)g_p; s->StopMusic(); ORDER("LsU"); UNW(s->StopMusic(), "LsU"); CHECK(!g_depth);
''')
t('00c08ae0','every question under the lock, 100 ms of sleep without it, until the player at +0x60 has finished; without a player one round',LK+IMP+'''class CSoundPlayer { public: bool IsFinished(); }; struct CSoundSystem { void WaitForMusic(); }; static long g_s[0x84 / 4], g_p[6]; static int g_left;
bool CSoundPlayer::IsFinished() { CHECK((void*)this == g_p && g_depth == 1); Step("?"); Throw(); return g_left-- <= 0; }
static void __stdcall MySleep(unsigned long ms) { CHECK(ms == 100 && g_depth == 0); Step("z"); }
INT_MAIN
    Hook("Sleep", MySleep); CSoundSystem* s = (CSoundSystem*)g_s; for (int i = 0; i < 0x84 / 4; ++i) g_s[i] = 0x7000 + i; g_s[0x18] = 0; s->WaitForMusic(); ORDER("LUz");
    g_s[0x18] = (long)g_p; s->WaitForMusic(); ORDER("L?Uz"); g_left = 2; s->WaitForMusic(); ORDER("L?UzL?UzL?Uz"); UNW(s->WaitForMusic(), "L?U"); CHECK(!g_depth);
''')
t('00c091f0','under the lock: owners without a user, the mixer at +0x34, the events at +0x38 and, when there is one, the atmosphere system at +0x64',LK+'''struct CAudioParamBlock { void Update(); }; struct CSoundEventManager { void Update(); }; class PKCDeferredBank { public: void Advance(); }; struct CSoundSystem { void PurgeUnreferencedOwners(); void Update(); }; static long g_s[0x84 / 4], g_m[4], g_e[4], g_a[4]; static int g_at;
void CSoundSystem::PurgeUnreferencedOwners() { CHECK((void*)this == g_s && g_depth == 1); Step("p"); Throw(); } void CAudioParamBlock::Update() { CHECK((void*)this == g_m && g_depth == 1); Step("m"); } void CSoundEventManager::Update() { CHECK((void*)this == g_e && g_depth == 1); Step("e"); } void PKCDeferredBank::Advance() { CHECK((void*)this == g_a && g_depth == 1); Step("a"); }
INT_MAIN
    CSoundSystem* s = (CSoundSystem*)g_s; g_s[13] = (long)g_m; g_s[14] = (long)g_e; s->Update(); ORDER("LpmeU"); g_s[25] = (long)g_a; s->Update(); ORDER("LpmeaU"); UNW(s->Update(), "LpU"); CHECK(!g_depth);
''')
t('00c14dd0','under the lock: the atmospheres, the maps at +8, the instances at +0x0C; the count at +0x70 goes up by one',LK+'''struct CNavigatorSwitch { void SendStateAndReset(); }; class CInstanceRegistry { public: void Update(); }; class PKCDeferredBank { public: void UpdateAtmospheres(); void Advance(); }; static long g_s[0xa4 / 4], g_r[4], g_i[4];
void PKCDeferredBank::UpdateAtmospheres() { CHECK((void*)this == g_s && g_depth == 1); Step("a"); Throw(); } void CNavigatorSwitch::SendStateAndReset() { CHECK((void*)this == g_r && g_depth == 1); Step("r"); } void CInstanceRegistry::Update() { CHECK((void*)this == g_i && g_depth == 1); Step("i"); CHECK(g_s[28] == 41); }
INT_MAIN
    PKCDeferredBank* s = (PKCDeferredBank*)g_s; g_s[2] = (long)g_r; g_s[3] = (long)g_i; g_s[28] = 41; s->Advance(); ORDER("LariU"); for (int i = 0; i < 0xa4 / 4; ++i) CHECK(g_s[i] == (i == 2 ? (long)g_r : i == 3 ? (long)g_i : i == 28 ? 42 : 0)); UNW(s->Advance(), "LaU"); CHECK(g_s[28] == 42 && !g_depth);
''')
CP='''struct CInstanceManager { bool StartIdleInstances(); void StopAll(); int GetCurrentInfo(long*, long*, long*); }; static long g_s[6], g_i[4];
'''
t('00c15aa0','the instance manager at +8, when there is one, stops under the lock',LK+CP+'''class CSoundPlayer { public: void StopAll(); }; void CInstanceManager::StopAll() { CHECK((void*)this == g_i && g_depth == 1); Step("s"); Throw(); }
INT_MAIN
    CSoundPlayer* s = (CSoundPlayer*)g_s; for (int i = 0; i < 6; ++i) g_s[i] = 0x7000 + i; g_s[2] = 0; s->StopAll(); ORDER("LU"); g_s[2] = (long)g_i; s->StopAll(); ORDER("LsU"); UNW(s->StopAll(), "LsU"); CHECK(!g_depth);
''')
t('00c15b00','true without an instance manager at +8, else its answer, asked under the lock',LK+CP+'''class CSoundPlayer { public: bool IsFinished(); }; static bool g_answer; bool CInstanceManager::StartIdleInstances() { CHECK((void*)this == g_i && g_depth == 1); Step("i"); Throw(); return g_answer; }
INT_MAIN
    CSoundPlayer* s = (CSoundPlayer*)g_s; for (int i = 0; i < 6; ++i) g_s[i] = 0x7000 + i; g_s[2] = 0; CHECK(s->IsFinished() == true); ORDER("LU"); g_s[2] = (long)g_i; CHECK(s->IsFinished() == false); ORDER("LiU"); g_answer = true; CHECK(s->IsFinished() == true); ORDER("LiU"); UNW(s->IsFinished(), "LiU"); CHECK(!g_depth);
''')
t('00c15d50','stopped when nothing plays, priming while position or length is not known, else playing with position / length; only the low byte of the answer counts',LK+CP+'''namespace LHA { class CMusicSystem { public: enum EStatus { E_STATUS_STOPPED, E_STATUS_PRIMING, E_STATUS_PLAYING }; }; }
class CSoundPlayer { public: virtual LHA::CMusicSystem::EStatus GetEngineStatus(float& position); long m_4; void* m_i; }; static int g_answer; static long g_v[3];
int CInstanceManager::GetCurrentInfo(long* position, long* loops, long* length) { CHECK((void*)this == g_i && g_depth == 1); Step("i"); Throw(); *position = g_v[0]; *loops = g_v[1]; *length = g_v[2]; return g_answer; }
static int Ask(CSoundPlayer* s, int answer, long position, long loops, long length, float& f) { g_answer = answer; g_v[0] = position; g_v[1] = loops; g_v[2] = length; int r = s->CSoundPlayer::GetEngineStatus(f); ORDER("LiU"); return r; }
INT_MAIN
    CSoundPlayer* s = (CSoundPlayer*)g_s; g_s[2] = (long)g_i; float f = 9.0f; CHECK(Ask(s, 0, 1, 2, 4, f) == 0 && f == 9.0f); CHECK(Ask(s, 0x100, 1, 2, 4, f) == 0 && f == 9.0f); CHECK(Ask(s, 1, -1, 2, 4, f) == 1 && f == 9.0f); CHECK(Ask(s, 1, 1, 2, -4, f) == 1 && f == 9.0f);
    CHECK(Ask(s, 1, 1, -1, 4, f) == 2 && f == 0.25f); CHECK(Ask(s, 1, 0, 7, 4, f) == 2 && f == 0.0f); CHECK(Ask(s, 0x101, 3, 7, 2, f) == 2 && f == 1.5f); UNW(s->CSoundPlayer::GetEngineStatus(f), "LiU"); CHECK(!g_depth);
''')
t('00c15ea0','the pitch is stored at +0x14 and handed on, both under the lock',LK+'''class CSoundPlayer { public: virtual void SetGlobalPitch(float pitch); void UpdatePitch(); }; static float g_s[6]; void CSoundPlayer::UpdatePitch() { CHECK((void*)this == g_s && g_depth == 1 && g_s[5] == 0.75f); Step("u"); Throw(); }
INT_MAIN
    CSoundPlayer* s = (CSoundPlayer*)g_s; s->CSoundPlayer::SetGlobalPitch(0.75f); ORDER("LuU"); CHECK(g_s[5] == 0.75f && g_s[4] == 0.0f); g_s[5] = 0; UNW(s->CSoundPlayer::SetGlobalPitch(0.75f), "LuU"); CHECK(!g_depth);
''')
t('00c11330','the event of the number, looked up in the set at +0x2C under the lock, is told to stop in slot 1, then the waiting events are looked at; an unknown number does nothing',LK+SL+'''struct CSoundEvent; struct CSoundEventSet { CSoundEvent* FindInChildThenSelf(long number); }; struct CSoundEventManager { virtual void EventStop(unsigned int handle); void AssignPendingItems(); }; static long g_m[0x890 / 4]; static Table g_t; static void* g_event = &g_t;
CSoundEvent* CSoundEventSet::FindInChildThenSelf(long number) { CHECK((void*)this == g_m + 11 && g_depth == 1); Step("f"); Throw(); return number == 77 ? (CSoundEvent*)&g_event : 0; } void CSoundEventManager::AssignPendingItems() { CHECK((void*)this == g_m && g_depth == 1); Step("a"); }
static void* __fastcall Stop(void* self, int, void* manager) { CHECK(self == &g_event && manager == g_m && g_depth == 1); Step("s"); return 0; }
INT_MAIN
    g_t.slot[1] = Stop; CSoundEventManager* m = (CSoundEventManager*)g_m; m->CSoundEventManager::EventStop(77); ORDER("LfsaU"); m->CSoundEventManager::EventStop(78); ORDER("LfU"); UNW(m->CSoundEventManager::EventStop(77), "LfU"); CHECK(!g_depth);
''')
# --- the event pool: 0xB4 bytes an event, the pool at +0x5C of the manager, its count at +0x60
EV='''struct CSoundEventManager; struct CStreamBuffer; struct CSoundEventStats; class CString;
struct CSoundEvent { long IsActive() const; bool IsPlaying(CSoundEventManager*); void Stop(CSoundEventManager*); void Restart(CSoundEventManager*); void Update(CSoundEventManager*, unsigned long); void CountInto(CSoundEventStats*); CString Describe(CSoundEventManager*); long m_words[0xb4 / 4]; };
template <class T> class PKCFrallocStatic { public: T* Get(unsigned long index); }; static long g_m[0x890 / 4]; static CSoundEvent g_e[5]; static int g_active[5]; static char g_seen[16];
template<> CSoundEvent* PKCFrallocStatic<CSoundEvent>::Get(unsigned long index) { CHECK((void*)this == g_m + 23 && index < (unsigned long)g_m[24] && DEPTH); Throw(); return &g_e[index]; }
static void Seen(const CSoundEvent* e, char what) { char b[3] = { what, (char)('0' + (e - g_e)), 0 }; Step(b); }
'''
ACT='long CSoundEvent::IsActive() const { return g_active[this - g_e]; }\n'
D1='#define DEPTH g_depth == 1\n'
t('00c11cb0','every active event of the pool that does not play any more is stopped; the count is read again each time','#define DEPTH true\n'+EV+ACT+'''struct CSoundEventManager { void UpdateItems(); }; static int g_playing[5]; bool CSoundEvent::IsPlaying(CSoundEventManager* m) { CHECK((void*)m == g_m && g_active[this - g_e]); Seen(this, '?'); return g_playing[this - g_e] != 0; } void CSoundEvent::Stop(CSoundEventManager* m) { CHECK((void*)m == g_m); Seen(this, 's'); if (this == &g_e[3]) g_m[24] = 4; }
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; m->UpdateItems(); ORDER(""); g_m[24] = 5; g_active[0] = 0x10000; g_active[2] = g_active[3] = g_active[4] = 1; g_playing[2] = 1; m->UpdateItems(); ORDER("?0s0?2?3s3");
''')
t('00c12270','every event whose buffer at +0xA4 is the argument starts again, under the lock; the count is read again each time',LK+D1+EV+'''struct CSoundEventManager { void DetachBuffer(CStreamBuffer*); }; void CSoundEvent::Restart(CSoundEventManager* m) { CHECK((void*)m == g_m && g_depth == 1); Seen(this, 'r'); if (this == &g_e[2]) g_m[24] = 4; }
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; CStreamBuffer* b = (CStreamBuffer*)0x1230; m->DetachBuffer(b); ORDER("LU"); g_m[24] = 5; for (int i = 0; i < 5; ++i) for (int k = 0; k < 0xb4 / 4; ++k) g_e[i].m_words[k] = 0x1230; g_e[1].m_words[41] = 0x1234; m->DetachBuffer(b); ORDER("Lr0r2r3U"); g_m[24] = 1; UNW(m->DetachBuffer(b), "LU"); CHECK(!g_depth);
''')
t('00c12300','the five counters start at 0, every active event counts itself in, the word at +0x370 becomes the sixth',LK+D1+EV+ACT+'''struct CPanelItemStats { long c[6]; }; struct CPanel { void GetItemStatistics(CPanelItemStats*); }; static CPanelItemStats g_st; void CSoundEvent::CountInto(CSoundEventStats* s) { CHECK((void*)s == &g_st && g_depth == 1); ++g_st.c[this - g_e]; Seen(this, 'c'); if (this == &g_e[3]) g_m[24] = 4; }
INT_MAIN
    CPanel* m = (CPanel*)g_m; g_m[0x370 / 4] = 512; for (int i = 0; i < 6; ++i) g_st.c[i] = 99; m->GetItemStatistics(&g_st); ORDER("LU"); for (int k = 0; k < 6; ++k) CHECK(g_st.c[k] == (k == 5 ? 512 : 0));
    g_m[24] = 5; g_active[0] = g_active[3] = g_active[4] = 1; g_active[2] = 0x100; m->GetItemStatistics(&g_st); ORDER("Lc0c2c3U"); CHECK(g_st.c[0] == 1 && g_st.c[1] == 0 && g_st.c[2] == 1 && g_st.c[3] == 1 && g_st.c[4] == 0); g_m[24] = 1; UNW(m->GetItemStatistics(&g_st), "LU"); CHECK(!g_depth);
''')
t('00c12720','the events are looked through first, then every active one describes itself; each text is destroyed at once',LK+D1+EV+ACT+'''class CString { public: char* m_pchData; CString() : m_pchData((char*)0x51) { } CString(const CString& o) : m_pchData(o.m_pchData) { CHECK(!"a copy"); } ~CString(); }; static int g_live; CString::~CString() { CHECK(m_pchData == (char*)0x51); --g_live; Step("~"); }
struct CSoundEventManager { void UpdateItems(); void TraceEvents(); }; static long g_count = 4; void CSoundEventManager::UpdateItems() { CHECK((void*)this == g_m && g_depth == 1); Step("i"); g_m[24] = g_count; } CString CSoundEvent::Describe(CSoundEventManager* m) { CHECK((void*)m == g_m && g_depth == 1 && !g_live); ++g_live; Seen(this, 'd'); return CString(); }
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_active[0] = 1; g_active[2] = 0x100; g_active[3] = 1; g_active[4] = 1; m->TraceEvents(); ORDER("Lid0~d2~d3~U"); UNW(m->TraceEvents(), "LiU"); CHECK(!g_depth); g_count = 0; m->TraceEvents(); ORDER("LiU"); CHECK(!g_depth);
''')
t('00c12880','every active event of the pool gets the changes at +0x7C8, which are cleared then; the waiting events, the reverb and the resources at +0x7BC follow, all under the lock',LK+D1+EV+ACT+'''struct CAudioResources { void Update(); }; struct CSoundEventManager { void Update(); void AssignPendingItems(); void UpdateReverb(); }; static long g_r[2];
void CSoundEvent::Update(CSoundEventManager* m, unsigned long changes) { CHECK((void*)m == g_m && changes == 0x86 && g_depth == 1); Seen(this, 'u'); if (this == &g_e[3]) g_m[24] = 4; }
void CSoundEventManager::AssignPendingItems() { CHECK((void*)this == g_m && g_depth == 1 && g_m[0x7c8 / 4] == 0); Step("a"); } void CSoundEventManager::UpdateReverb() { CHECK((void*)this == g_m && g_depth == 1); Step("v"); } void CAudioResources::Update() { CHECK((void*)this == g_r && g_depth == 1); Step("r"); }
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_m[0x7bc / 4] = (long)g_r; g_m[0x7c8 / 4] = 0x86; m->Update(); ORDER("LavrU"); g_m[24] = 5; g_m[0x7c8 / 4] = 0x86; g_active[0] = g_active[3] = g_active[4] = 1; g_active[2] = 0x100; m->Update(); ORDER("Lu0u2u3avrU"); CHECK(!g_m[0x7c8 / 4]); UNW(m->Update(), "LU"); CHECK(!g_depth);
''')
t('00c12140','events with a sample of the bank stop, the cached buffer of each of its samples goes, the loading buffers are told, every waiting resource of the bank is put away and forgets it',LK+SL+D1+EV.replace('struct CStreamBuffer; ','').replace('class CString;','class CString; struct CStreamBuffer { ~CStreamBuffer(); void Release(CSoundEventManager*); long m_words[11]; }; class CStreamSoundBank; class CPooledResource { public: void Deactivate(CSoundEventManager*); long m_words[0x78 / 4]; }; struct CSoundEventSet { CPooledResource* FindWithBank(CStreamSoundBank*); void ReleaseBankBuffers(CStreamSoundBank*); };')+ACT+'''struct CSoundEventManager { void ReleaseBank(CStreamSoundBank*); }; static long g_b[0x80 / 4], g_smp[3][3], g_other[3]; static long* g_data[3] = { g_smp[0], g_smp[1], g_smp[2] }; static CStreamBuffer* g_buf; static CPooledResource g_res[2]; static int g_found; static Table g_t; static char g_heap[0x2c]; static void* g_freed;
void CSoundEvent::Stop(CSoundEventManager* m) { CHECK((void*)m == g_m && g_depth == 1); Seen(this, 's'); } void CStreamBuffer::Release(CSoundEventManager* m) { CHECK((void*)m == g_m && (void*)this == g_heap); Step("R"); } CStreamBuffer::~CStreamBuffer() { CHECK((void*)this == g_heap || !"the buffer"); Step("~"); } void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
static void* __fastcall Find(void* self, int, void* sample) { CHECK(self == g_m + 0x284 / 4 && g_depth == 1); Step(*(long**)sample == g_smp[0] ? "0" : *(long**)sample == g_smp[1] ? "1" : *(long**)sample == g_smp[2] ? "2" : "!"); return *(long**)sample == g_smp[1] ? g_heap : 0; }
void CSoundEventSet::ReleaseBankBuffers(CStreamSoundBank* b) { CHECK((void*)this == g_m + 11 && (void*)b == g_b); Step("b"); } CPooledResource* CSoundEventSet::FindWithBank(CStreamSoundBank* b) { CHECK((void*)this == g_m + 11 && (void*)b == g_b); Step("f"); return g_found < 2 ? &g_res[g_found++] : 0; }
void CPooledResource::Deactivate(CSoundEventManager* m) { CHECK((void*)m == g_m && m_words[8] == (long)g_b); Step("D"); }
INT_MAIN
    CSoundEventManager* m = (CSoundEventManager*)g_m; CStreamSoundBank* b = (CStreamSoundBank*)g_b; *(void**)(g_m + 0x284 / 4) = &g_t; g_t.slot[17] = Find; g_found = 2; m->ReleaseBank(b); ORDER("LbfU");
    g_m[24] = 5; for (int i = 0; i < 5; ++i) g_active[i] = i != 1; for (int k = 0; k < 3; ++k) g_smp[k][1] = (long)g_b; g_other[1] = 5; g_e[0].m_words[6] = (long)g_smp[2]; g_e[1].m_words[6] = (long)g_smp[0]; g_e[3].m_words[6] = (long)g_other; g_e[4].m_words[6] = (long)g_smp[0]; g_b[11] = (long)g_data; g_b[13] = 3; g_found = 0; g_res[0].m_words[8] = g_res[1].m_words[8] = (long)g_b;
    m->ReleaseBank(b); ORDER("Ls0s401R~d2bfDfDfU"); CHECK(g_freed == g_heap && !g_res[0].m_words[8] && !g_res[1].m_words[8]); UNW(m->ReleaseBank(b), "LU"); CHECK(!g_depth);
''')
