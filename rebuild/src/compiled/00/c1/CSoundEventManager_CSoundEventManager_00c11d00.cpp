// CSoundEventManager::CSoundEventManager(CSoundSystem* g, float a4, float a0, float a8, float w, float h, CSteeringWorldEntry* entry) -- libpk sound-event manager: seed the owner, the listener frame (position 0,0,0, front 0,1,0, up 0,0,1), build the event set and the fader (1000 / owner rate), clear the state block, then allocate the two script-module helpers, the audio resources (on the world entry) and the 50 Hz timer host
// Flags: /EHsc
// Leaf: ??0CSoundEventManager@@QAE@PAUCSoundSystem@@MMMMMPAUCSteeringWorldEntry@@@Z
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11D00, 507 bytes, speed TU with an EH frame (5 unwind states), `ret 1Ch`.
// Name (probable, libpk has no PDB or RTTI): the landed CSoundSystem::CSoundSystem 0x00C094A0 declares and calls this
//   `CSoundEventManager(CSoundSystem* g, float a4, float a0, float a8, float w, float h, CSteeringWorldEntry* entry)`, and the
//   landed CSoundEvent sources (sweep1, 2026-10-25) name vtable 0x012B2748 CSoundEventManager from the TraceEvents strings.
//   The catalog's "CTCHero::Initialize" and the stale binding `??0CSteeringSolver@@...` are wrong.
// Callees: CSoundEventSet ctor 0x00C222D0 (3 floats), CFader::CFader(float) 0x00C26010 (landed), operator new 0x00BFEA1A,
//   CVtable_012b4030 / CVtable_012b401c ctors 0x00C26E90 / 0x00C26A30 (landed), CAudioResources::CAudioResources(void*, void*)
//   0x00C1C700 (landed), CAudioDevice::GetDefaultRateRatio 0x00C1C0B0 (landed; result discarded), CTimerHost::CTimerHost
//   0x00C25B10 (landed spelling ??0CTimerHost@@QAE@MJPAUPKCTimerTarget@@PBUSThreadParams_00c355e0@@@Z: 50.0f, 0, the +0x7BC
//   resources as the timer target, the {0x3000, 15} thread parameters).
// Shape (2026-10-31 chunk 616): the nine words at +0x08..+0x28 are three (x, y, z) members -- (0,0,0), (0,1,0), (0,0,1) -- each
//   built by a 3-float ctor in the init list. The parked 5-float + 4-float blocks (and two quaternions) scheduled the vptr
//   store and the event-set argument pushes one slot late; the three-vector init list gives retail's order exactly.
// Layout (run sndown, R-NFB20-2 (b), 2026-12-09; was a local model): the shared libpk/CSoundEventManager.h owned-parts branch
//   (FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS): owner +0x04 (rate float +0x70), the three listener C3DVectors +0x08..+0x28
//   (engine/C3DVector.h, the (x, y, z) init-list ctor), the event set +0x2C (libpk/CSoundEventSet.h, aggregate opt-in R-NFB21-1), helpers
//   +0x7B4/+0x7B8, resources +0x7BC, +0x7C0 1.0f, timer host +0x7C4, +0x7C8/+0x7CC, w/h +0x7D0/+0x7D4, the fader +0x7D8 (libpk/CFader.h
//   ctor/dtor opt-in), flag +0x828, 21-dword state +0x82C, +0x880..+0x88C. The owner CSoundSystem stays a local model (libpk/CSoundSystem.h
//   holds a duplicate CSoundEventManager and no layout: R-NFB20-2 (a), PRIORITY nfb22), so strict stays HEADER_POLICY on it until then.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#include "libpk/CSoundEventManager.h"
extern "C" void* __cdecl memset(void* dest, int value, unsigned int count);
#pragma intrinsic(memset)

struct CSoundSystem {                                       // local model until nfb22 (R-NFB20-2 (a))
    unsigned char _pad00[0x70];
    float Rate;                                             // +0x70
};
struct CVtable_012b4030 { unsigned char _body[0x40]; CVtable_012b4030(void* owner); };   // 0x00C26E90 (landed)
struct CVtable_012b401c { unsigned char _body[0x40]; CVtable_012b401c(void* owner); };   // 0x00C26A30 (landed)
struct CAudioDevice {
    float GetDefaultRateRatio();                            // 0x00C1C0B0 (landed; `this` unused)
};
struct SThreadParams_00c355e0 {                             // landed CTimerHost spelling: stack size and priority
    unsigned long m_stackSize;
    long m_priority;
};
struct PKCTimerTarget;
class CTimerHost {                                          // landed 0x00C25B10 (0x18 bytes)
public:
    unsigned char _body[0x18];
    CTimerHost(float rate, long arg, PKCTimerTarget* target, const SThreadParams_00c355e0* params);   // 0x00C25B10
};

CSoundEventManager::CSoundEventManager(CSoundSystem* g, float a4, float a0, float a8, float w, float h, CSteeringWorldEntry* entry)
    : Owner(g), ListenerPosition(0.0f, 0.0f, 0.0f), ListenerFront(0.0f, 1.0f, 0.0f), ListenerTop(0.0f, 0.0f, 1.0f), m_events(a4, a0, a8), HelperA(0), HelperB(0), Gain(1.0f), Timer(0), Member7c8(0), Member7cc(0),
      Width(w), Height(h), m_fader(1000.0f / g->Rate)
{
    Flag828 = false;
    memset(State, 0, sizeof(State));
    Member880 = 0;
    Member884 = false;
    HemisphereMirroringEnabled = true;
    Member888 = 500;
    m_nextId = 0;
    HelperA = new CVtable_012b4030(this);
    HelperB = new CVtable_012b401c(this);
    Resources = new CAudioResources(this, entry);
    ((CAudioDevice*)Resources)->GetDefaultRateRatio();
    SThreadParams_00c355e0 params;
    params.m_stackSize = 0x3000;
    params.m_priority = 0xf;
    Timer = new CTimerHost(50.0f, 0, (PKCTimerTarget*)Resources, &params);
}
