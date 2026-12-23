"""edit.py : (tree root) the opt-in line in libpk/CFader.h, the two rows, the funclet's head and the three tests"""
p='rebuild/include/libpk/CFader.h'; t=open(p).read(); a='''    void FadeIn();                              // 0x00C25E00
#endif
'''; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CFADER_FADEOUT
    void FadeOut();                             // opt-in (kit NE3_FADER_FADEOUT_1): 0x00C25EA0, the twin of FadeIn; descriptive name
#endif
''')
a='''#ifdef FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME
class CCodaFrame;'''; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
static const float kPi = 3.14159265f;           // 0x0128F604
static const float kMinusPi = -3.14159265f;     // 0x012B1EB8
#endif
'''+a)
a='''    float GetTarget() const { return m_bAngle ? WrapAngle(m_target) : m_target; }    // out of line 0x00C0B770
#endif
'''; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
    // Opt-in (row 0x00C25EA0), instead of FABLE_RETAIL_CRAMPEDPARAM_GETVALUE: GetValue with the angle wrap written in it. Both spellings compile to retail's
    // out-of-line copy 0x00C0B730; this one leaves no copy of WrapAngle, which would meet the strong row 0x00C0B4C0 in a link.
    float GetValue() const
    {
        float value = m_value;
        if (m_bAngle) {
            if (value >= kPi)
                value -= 6.28318531f;
            else if (value < kMinusPi)
                value += 6.28318531f;
        }
        return value;
    }
#endif
''')
open(p,'w').write(t)
R1='rebuild/src/compiled/00/c2/CFader_FadeOut_00c25ea0.cpp'; R2='rebuild/src/compiled/00/c1/unattributed_SetTheme00c11860_00c11860.cpp'; R3='rebuild/src/compiled/01/21/global_Unwind012115ba_012115ba.cpp'
open(R1,'w').write('''// CFader::FadeOut() -- starts to fade out; a fader whose parameter is at zero goes silent at once, one that is silent already stays so
// Leaf: ?FadeOut@CFader@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25EA0, 90 bytes. One caller, CSoundEventManager::SetReverbParameters 0x00C11860, on the manager's reverb fader.
// Evidence: state 0 is the one in which CFader::Update 0x00C25F40 lowers the level, 2 is silent; the twin 0x00C25E00 (FadeIn) starts the fade in.
// Descriptive name (libpk has no PDB or RTTI); basis in rebuild/oracles/descriptive_names.tsv. CFader here is the libpk fader of libpk/CFader.h, not the
//   script class of that name in the PDBs.
// Shape: CRampedParam::GetValue is expanded, with its angle wrap; `value == 0.0f` with the value on the left.
#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
#define FABLE_RETAIL_CFADER_FADEOUT
#include "libpk/CFader.h"

void CFader::FadeOut()
{
    if (m_state != 2) {
        if (m_param.GetValue() == 0.0f) {
            m_level = 0.0f;
            m_state = 2;
        } else
            m_state = 0;
    }
}
''')
open(R2,'w').write('''// CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters&) -- under the module lock 0x0143BB14: keeps the new parameters at +0x82C, marks them as
//   changed and starts to fade the reverb out (CFader::FadeOut 0x00C25EA0); UpdateReverb 0x00C12040 hands them on once the tail is over
// Leaf: ?SetReverbParameters@CSoundEventManager@@UAE_NABVCReverbParameters@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11860 is slot 35 (+140) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `bool SetReverbParameters(const LHA::CReverbParameters&)` at vftable offset 140; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI).
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11860, oracle length 125 bytes.
// Shape: the parameters are 21 floats (84 bytes); their assignment is the intrinsic block copy (rep movsd).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_CFADER_FADEOUT
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;   // 0x0143BB14

bool CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters& parameters)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    ReverbParameters = parameters;
    ReverbParametersChanged = true;
    m_fader.FadeOut();
    return true;
}
''')
t=open(R3).read(); a='of _unattributed::unattributed_SetTheme00c11860_00c11860 (parent @ 0x00C11860)'; assert t.count(a)==1; t=t.replace(a,'of CSoundEventManager::SetReverbParameters (parent @ 0x00C11860)')
if '// Flags:' not in t: t=t.replace('#include "../src','// Flags: /O2 /Oy /W3 /EHsc\n#include "../src',1)
open(R3,'w').write(t)
open('rebuild/tests/00/c2/CFader_FadeOut_00c25ea0_test.cpp','w').write('''// CFader::FadeOut (0x00C25EA0); runs the row's own code: silent stays silent, a zero parameter goes silent at once, any other starts to fade out.
#include "../src/compiled/00/c2/CFader_FadeOut_00c25ea0.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c25ea0_TEST FAIL: %s\\n", #x); return 1; }
static CFader f, before;
static void set(long state, float value, bool angle)
{
    std::memset(&f, 0x11, sizeof(f));
    f.m_state = state; f.m_level = 0.7f; f.m_param.m_value = value; f.m_param.m_bAngle = angle;
    std::memcpy(&before, &f, sizeof(f));
}
static bool rest()      // nothing but the level and the state may change
{
    before.m_level = f.m_level; before.m_state = f.m_state;
    return std::memcmp(&before, &f, sizeof(f)) == 0;
}
int main()
{
    long s;
    for (s = 0; s < 4; ++s) {
        set(s, 0.0f, false); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == (s == 2 ? 0.7f : 0.0f) && rest());
        set(s, 0.3f, false); f.FadeOut(); CHECK(f.m_state == (s == 2 ? 2 : 0) && f.m_level == 0.7f && rest());
    }
    set(3, 6.28318531f, true); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == 0.0f && rest());      // a full turn is the angle zero
    set(3, -6.28318531f, true); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == 0.0f && rest());
    set(3, 6.28318531f, false); f.FadeOut(); CHECK(f.m_state == 0 && f.m_level == 0.7f && rest());     // but not for a plain value
    set(3, 1.0f, true); f.FadeOut(); CHECK(f.m_state == 0 && f.m_level == 0.7f && rest());
    std::printf("00c25ea0_TEST PASS\\n");
    return 0;
}
''')
T='''// SetReverbParameters%s: under the module lock the 21 parameters go to +0x82C, the mark at +0x828 is set, then the fader at +0x7D8 starts to fade out.
#include "../src/compiled/%s"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("%s_TEST FAIL: %%s\\n", #x); return 1; }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_lock_0143bb14;
static int held, locks, calls, wrong; static CFader* fader; static double room[sizeof(CSoundEventManager) / 8 + 1]; static LHA::CReverbParameters in;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; ++locks; if (s != &g_lock_0143bb14) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
void CFader::FadeOut()
{
    ++calls; fader = this;
    if (held != 1 || reinterpret_cast<char*>(room)[0x828] != 1 || std::memcmp(reinterpret_cast<char*>(room) + 0x82c, &in, 84)) ++wrong;
}
int main()
{
    char* p = reinterpret_cast<char*>(room); int i;
    for (i = 0; i < 21; ++i) in.Parameters[i] = 0.5f * (i + 1);
    std::memset(room, 0x55, sizeof(room));
    bool result = reinterpret_cast<CSoundEventManager*>(room)->CSoundEventManager::SetReverbParameters(in);
    CHECK(result && locks == 1 && held == 0 && calls == 1 && wrong == 0 && reinterpret_cast<char*>(fader) == p + 0x7d8);
    for (i = 0; i < 0x890; ++i) if (i != 0x828 && (i < 0x82c || i >= 0x880)) CHECK(p[i] == 0x55);
    for (i = 0; i < 21; ++i) CHECK(in.Parameters[i] == 0.5f * (i + 1));
    std::printf("%s_TEST PASS\\n");
    return 0;
}
'''
open('rebuild/tests/00/c1/unattributed_SetTheme00c11860_00c11860_test.cpp','w').write(T%('',R2.split('compiled/')[1],'00c11860','00c11860'))
open('rebuild/tests/01/21/global_Unwind012115ba_012115ba_test.cpp','w').write(T%(' (the parent of the unwind funclet 0x012115BA)',R3.split('compiled/')[1],'012115ba','012115ba'))
