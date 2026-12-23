"""edit_tests.py: the tests of EVENT_UPDATE_1's 13 rows; each includes the row's own source"""
import glob
MARK = {'00c25de0': 'OK_00c25de0', '00c25e00': 'OK_00c25e00', '00c27540': 'PASS_00c27540', '00c1c210': 'OK_00c1c210'}   # PassPattern of build_candidates.ps1
def test(a, about, body, pre=''):
    s = glob.glob('rebuild/src/compiled/00/c?/*_%s.cpp' % a); assert len(s) == 1; s = s[0][len('rebuild/src/compiled/'):]; t = 'rebuild/tests/%s_test.cpp' % s[:-4]; open(t).close()
    open(t, 'w', newline='').write('// %s\n%s#include "../src/compiled/%s"\n#include <cstdio>\n#include <cstring>\n#define CHECK(x) if (!(x)) { std::printf("%s_TEST FAIL: %%s\\n", #x); return 1; }\n%s    std::printf("%s\\n");\n    return 0;\n}\n' % (about, pre, s, a, body.lstrip('\n'), MARK.get(a, a + '_TEST PASS')))
test('00c25de0', 'IsTailOver: silent time against tail wait time, equal counts as over; the fader is not changed.', '''
int main()
{
    CFader f; std::memset(&f, 0, sizeof(f));
    f.m_tailWaitTime = 250.0f;
    f.m_silentTime = 249.0f; CHECK(!f.IsTailOver());
    f.m_silentTime = 250.0f; CHECK(f.IsTailOver());
    f.m_silentTime = 300.0f; CHECK(f.IsTailOver());
    f.m_tailWaitTime = 301.0f; CHECK(!f.IsTailOver());
    CHECK(f.m_silentTime == 300.0f && f.m_state == 0);
''')
test('00c25e00', 'FadeIn: from fading out (0) and silent (2) to fading in (1); fading in and full (3) stay; the level is not touched.', '''
int main()
{
    CFader f; std::memset(&f, 0, sizeof(f)); f.m_level = 0.5f;
    f.m_state = 0; f.FadeIn(); CHECK(f.m_state == 1);
    f.m_state = 2; f.FadeIn(); CHECK(f.m_state == 1);
    f.FadeIn(); CHECK(f.m_state == 1);
    f.m_state = 3; f.FadeIn(); CHECK(f.m_state == 3);
    CHECK(f.m_level == 0.5f);
''')
test('00c25e80', 'SetTailWaitTime stores the time at +0x40 and nothing else.', '''
int main()
{
    CFader f, g; std::memset(&f, 0, sizeof(f)); g = f;
    f.SetTailWaitTime(125.0f);
    CHECK(f.m_tailWaitTime == 125.0f && *reinterpret_cast<float*>(reinterpret_cast<char*>(&f) + 0x40) == 125.0f);
    f.m_tailWaitTime = 0.0f; CHECK(std::memcmp(&f, &g, sizeof(f)) == 0);
''')
test('00c26010', 'The constructor: silent, level 0, value 0 at once, tail wait time and both fade times 250.', '''
static int calls; static float value = -1.0f, valueTime = -1.0f; static CFader* who;
void CFader::SetValue(float v, float t) { ++calls; value = v; valueTime = t; who = this; }
CFader::~CFader() { }
static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
int main()
{
    CFader f(10.0f);
    CHECK(calls == 1 && who == &f && value == 0.0f && valueTime == 0.0f);
    CHECK(f.m_timeStep == 10.0f && f.m_level == 0.0f && f.m_silentTime == 0.0f && f.m_state == 2 && !f.m_param.m_bAngle);
    CHECK(f.m_tailWaitTime == 250.0f && Near(f.m_fadeInStep, 0.04f) && Near(f.m_fadeOutStep, 0.04f));
    CFader slow(500.0f);   // a step longer than the fade time: one step does it
    CHECK(slow.m_fadeInStep == 1.0f && slow.m_fadeOutStep == 1.0f);
''')
test('00c27540', 'UpdateReverbLevel hands the same object and the manager on, once.', '''
static int calls; static void* object; static CSoundEventManager* seen;
void CPhysicalPlayer::UpdateManagerTime(CSoundEventManager* manager) { ++calls; object = this; seen = manager; }
int main()
{
    static double room[8]; int m = 0;
    CSoundEventManager* manager = reinterpret_cast<CSoundEventManager*>(&m);
    reinterpret_cast<CCodaPlayback*>(room)->UpdateReverbLevel(manager);
    CHECK(calls == 1 && object == room && seen == manager);
''')
for a, m, n in (('00c11710', 'SetReverbTailWaitTimeMS', 'SetTailWaitTime'), ('00c11780', 'SetReverbFadeUpTimeMS', 'SetFadeInTime'), ('00c117f0', 'SetReverbFadeDownTimeMS', 'SetFadeOutTime')):
    test(a, '%s: under the module lock, the fader at +0x7D8 gets the time through %s.' % (m, n), '''
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_lock_0143bb14;
static int held, calls, wrong; static float time; static CFader* fader;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; if (s != &g_lock_0143bb14) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
void CFader::%s(float t) { ++calls; time = t; fader = this; if (held != 1) ++wrong; }
int main()
{
    static double room[sizeof(CSoundEventManager) / 8 + 1];
    CSoundEventManager* m = reinterpret_cast<CSoundEventManager*>(room);
    m->CSoundEventManager::%s(125.0f);
    CHECK(calls == 1 && time == 125.0f && held == 0 && wrong == 0);
    CHECK(reinterpret_cast<char*>(fader) == reinterpret_cast<char*>(room) + 0x7d8);
''' % (n, m))
test('00c12000', 'UpdatePlaybackReverbLevels: every playback with an event, in order, with the manager; the count is read again in each pass.', '''
static double room[sizeof(CSoundEventManager) / 8 + 1], slots[4][8];
static CSoundEventManager* const manager = reinterpret_cast<CSoundEventManager*>(room);
static CCodaPlayback* Slot(int i) { return reinterpret_cast<CCodaPlayback*>(slots[i]); }
static int calls, order[4], wrong, shrink = -1;
template <> CCodaPlayback* PKCFrallocStatic<CCodaPlayback>::Get(unsigned long i) { if (this != &manager->m_events.Playbacks || i > 3) ++wrong; return Slot(i); }
void CCodaPlayback::UpdateReverbLevel(CSoundEventManager* m)
{
    if (m != manager) ++wrong;
    for (int i = 0; i < 4; ++i) if (this == Slot(i)) order[calls++] = i;
    if (calls == shrink) manager->m_events.Playbacks.m_count = 1;
}
int main()
{
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(&calls);
    CHECK(reinterpret_cast<char*>(&manager->m_events.Playbacks) == reinterpret_cast<char*>(room) + 0x224);
    manager->UpdatePlaybackReverbLevels(); CHECK(calls == 0 && wrong == 0);
    manager->m_events.Playbacks.m_count = 4; Slot(0)->PEvent = event; Slot(2)->PEvent = event; Slot(3)->PEvent = event;
    manager->UpdatePlaybackReverbLevels(); CHECK(calls == 3 && order[0] == 0 && order[1] == 2 && order[2] == 3 && wrong == 0);
    calls = 0; shrink = 1; manager->UpdatePlaybackReverbLevels(); CHECK(calls == 1 && wrong == 0);
''')
test('00c12040', 'UpdateReverb: fader and playbacks every time; new parameters only when they changed and the tail is over, then the flag is cleared and the fader fades in.', '''
static double room[sizeof(CSoundEventManager) / 8 + 1]; static CSoundEventManager* const manager = reinterpret_cast<CSoundEventManager*>(room);
static char steps[16]; static int n; static bool over; static const void* given; static void* target; static int wrong;
static void Step(char c) { steps[n++] = c; steps[n] = 0; }
static void Fader(CFader* f, char c) { if (f != &manager->m_fader) ++wrong; Step(c); }
void CFader::Update() { Fader(this, 'u'); }
bool CFader::IsTailOver() { Fader(this, 't'); return over; }
void CFader::FadeIn() { Fader(this, 'f'); if (manager->ReverbParametersChanged) ++wrong; }
void CSoundEventManager::UpdatePlaybackReverbLevels() { if (this != manager) ++wrong; Step('p'); }
void CAudioResources::SetReverbParameters(const LHA::CReverbParameters& p) { target = this; given = &p; Step('s'); if (!manager->ReverbParametersChanged) ++wrong; }
static bool Run(const char* expected) { n = 0; steps[0] = 0; manager->UpdateReverb(); return std::strcmp(steps, expected) == 0; }
int main()
{
    static double other[4]; manager->Resources = reinterpret_cast<CAudioResources*>(other);
    over = true; CHECK(Run("up"));
    manager->ReverbParametersChanged = true; over = false; CHECK(Run("upt") && manager->ReverbParametersChanged);
    over = true; CHECK(Run("uptsf") && !manager->ReverbParametersChanged);
    CHECK(target == other && given == reinterpret_cast<char*>(room) + 0x82c && wrong == 0);
    CHECK(Run("up"));
''')
test('00c12880', 'Update: under the module lock, every active event with the flags, then the flags are cleared, pending items, reverb and audio resources, in this order.', '''
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_lock_0143bb14;
static CSoundEventManager* manager; static CSoundEvent* events; static CAudioResources* resources;
static char steps[16]; static int n, held, wrong; static unsigned long flags;
static void Step(char c) { steps[n++] = c; steps[n] = 0; if (held != 1) ++wrong; }
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; if (s != &g_lock_0143bb14) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
CSoundEvent* CSoundEventPool::Get(unsigned long i) { if (this != &manager->m_events) ++wrong; return events + i; }
long CSoundEvent::IsActive() { return this != events + 1; }
void CSoundEvent::Update(CSoundEventManager* m, unsigned long f) { if (m != manager) ++wrong; flags = f; Step(static_cast<char>('0' + (this - events))); }
void CSoundEventManager::AssignPendingItems() { if (m_flags != 0) ++wrong; Step('a'); }
void CSoundEventManager::UpdateReverb() { if (this != manager) ++wrong; Step('r'); }
void CAudioResources::Update() { if (this != resources) ++wrong; Step('s'); }
int main()
{
    static double room[sizeof(CSoundEventManager) / 8 + 1], three[3], other[4];
    manager = reinterpret_cast<CSoundEventManager*>(room); events = reinterpret_cast<CSoundEvent*>(three); resources = reinterpret_cast<CAudioResources*>(other);
    manager->Resources = resources; manager->m_events.m_count = 3; manager->m_flags = 6;
    manager->Update();
    CHECK(std::strcmp(steps, "02ars") == 0 && flags == 6 && manager->m_flags == 0 && held == 0 && wrong == 0);
''')
test('00c1c210', 'SetReverbParameters does nothing in the release build: neither the resources nor the parameters change.', '''
int main()
{
    static unsigned char room[0x1c], block[84]; int i;
    for (i = 0; i < 0x1c; ++i) room[i] = static_cast<unsigned char>(i + 1);
    for (i = 0; i < 84; ++i) block[i] = static_cast<unsigned char>(200 - i);
    reinterpret_cast<CAudioResources*>(room)->SetReverbParameters(*reinterpret_cast<const LHA::CReverbParameters*>(block));
    for (i = 0; i < 0x1c; ++i) CHECK(room[i] == i + 1);
    for (i = 0; i < 84; ++i) CHECK(block[i] == 200 - i);
''')
test('00c1c220', 'Init sets the default reverb parameters, the 21 values of the block at 0x012B3238, on this object.', '''
static int calls; static void* object; static LHA::CReverbParameters seen;
void CAudioResources::SetReverbParameters(const LHA::CReverbParameters& p) { ++calls; object = this; seen = p; }
int main()
{
    static double room[4]; int i;
    static const float expected[21] = { -10000, -10000, -10000, 0.1f, 0.1f, 0.1f, -10000, 0, -10000, 0, 0.1f, 0, 0, 0.075f, 0, 0.04f, 0, 100, 20, 0, 0 };
    reinterpret_cast<CAudioResources*>(room)->Init();
    CHECK(calls == 1 && object == room && sizeof(seen) == 84);
    for (i = 0; i < 21; ++i) CHECK(seen.Parameters[i] == expected[i]);
''')
