#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7c/CTCShotDefinitionBase_UpdateEffects_007c2480.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }   // the test keeps the object itself in PData
static void Point(CBaseIntelligentPointer& pointer, const void* thing) { pointer.PData = reinterpret_cast<CBaseObjectPointer*>(const_cast<void*>(thing)); }

typedef std::pair<ETCInterfaceType, CTCBase*> CEntry;
static void SetComponents(CThing* thing, CEntry* first, CEntry* last)   // sorted by type; the presence bits are set by Has()
{
    CEntry** list = reinterpret_cast<CEntry**>(&thing->Components); list[0] = first; list[1] = last; list[2] = last;
}
static void Has(CThing* thing, int type, bool on)
{
    unsigned long* bits = reinterpret_cast<unsigned long*>(&thing->UsingComponents);
    if (on) bits[type >> 5] |= 1UL << (type & 31); else bits[type >> 5] &= ~(1UL << (type & 31));
}

CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> CParameters;
template <class K, class V> NParticleEngine::CParticleUpdateParameters<K, V>::~CParticleUpdateParameters() { }
static int g_sets = 0, g_pushes = 0; static CTCDParticleEmitter* g_emitter = 0; static std::pair<unsigned long, C3DVector> g_last(0, C3DVector(0.0f, 0.0f, 0.0f));
void CTCDParticleEmitter::SetEmitterUpdateParameters(const CParameters& parameters)
{
    ++g_sets; g_emitter = this; CParameters& p = const_cast<CParameters&>(parameters);
    g_pushes = p.VectorParams._M_finish - p.VectorParams._M_start; if (g_pushes) g_last = p.VectorParams._M_start[0];
}
unsigned long __fastcall CCRC::Calc(unsigned long, const void* text, unsigned long length) { return length == 14 && std::memcmp(text, "MOVE_DIRECTION", 14) == 0 ? 0x1234 : 0; }

extern const float DELTA_NOTIONAL_ZERO = 1e-4f;

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    CTCDParticleEmitter* emitter = Raw<CTCDParticleEmitter>(); CThing* effect = Raw<CThing>();
    Has(effect, TCI_PARTICLE_EMITTER, true); effect->PTCDriver = emitter;
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics;
    physics->Position = C3DVector(1.0f, 2.0f, 3.0f); physics->OldPosition = C3DVector(1.0f, 2.0f, 3.0f);
    NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>(); shot->ParentThing = thing;
#define UPDATE() shot->NThingShot::CTCShotDefinitionBase::UpdateEffects()
    UPDATE();                                                   // no effect: nothing
    CHECK(g_sets == 0);
    Point(shot->PEffect, effect); UPDATE();                     // still (no movement): the parameters are sent
    CHECK(g_sets == 1 && g_emitter == emitter && g_pushes == 1 && g_last.first == 0x1234 && g_last.second.X == 0.0f);
    physics->Position = C3DVector(1.5f, 2.0f, 3.0f); UPDATE();  // moves by 0.5: skipped
    CHECK(g_sets == 1);
    physics->Position = C3DVector(1.0f + 1e-5f, 2.0f, 3.0f); UPDATE();   // a tiny movement: sent with it
    CHECK(g_sets == 2 && g_last.second.X > 0.0f);
    effect->Dead = 1; UPDATE();                                 // dead effect
    CHECK(g_sets == 2);
    if (g_fails) { std::printf("007c2480_TEST FAIL\n"); return 1; }
    std::printf("007c2480_TEST PASS\n");
    return 0;
}
