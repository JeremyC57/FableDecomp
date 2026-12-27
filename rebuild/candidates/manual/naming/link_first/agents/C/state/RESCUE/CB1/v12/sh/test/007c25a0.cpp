#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7c/CTCShotDefinitionBase_InitAttachedEffects_007c25a0.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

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

static const char*& Text(const CCharString& text) { return *reinterpret_cast<const char**>(const_cast<CCharString*>(&text)); }   // the test keeps the literal itself
CCharString::CCharString(const char* text, long) { Text(*this) = text; }
CCharString::~CCharString() { }

CCharString::CCharString() { Text(*this) = ""; }
const CCharString& CCharString::operator=(const CCharString& other) { Text(*this) = Text(other); return *this; }
const CCharString& CCharString::operator=(const char* text) { Text(*this) = text; return *this; }
extern const CCharString SHOT_CREATION_DUMMY("SHOT_CREATION_DUMMY", -1);
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }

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

static CThing* g_created = 0; static long g_createdType = 0; static const C3DVector g_position(5.0f, 6.0f, 7.0f); static const C3DVector g_facing(1.0f, 2.0f, 3.0f);
static bool g_dummy = false, g_helper = true; static CThing* g_attachedTo = 0; static long g_attachType = -1; static char g_attachName[32];
const C3DVector& CThing::GetPos() const { return g_position; }
CThing* __fastcall CTCDParticleEmitter::Create(long type, const C3DVector& position, bool) { g_createdType = position.X == 5.0f ? type : -1; return g_created; }
void CTCDParticleEmitter::AttachToThing(CThing& thing, long type, const CCharString& name, long, float) { g_attachedTo = &thing; g_attachType = type; std::strcpy(g_attachName, Text(name)); }
bool NGraphicAppearance::CTCGraphicAppearance::HasDummyObject(const CCharString&) const { return g_dummy; }
bool NGraphicAppearance::CTCGraphicAppearance::HasHelperPoint(const CCharString&) const { return g_helper; }
static const C3DVector* __fastcall GetFacingVector(void*, void*, C3DVector* result) { return result ? (*result = g_facing, result) : 0; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    CTCDParticleEmitter* emitter = Raw<CTCDParticleEmitter>(); CThing* effect = Raw<CThing>();
    Has(effect, TCI_PARTICLE_EMITTER, true); effect->PTCDriver = emitter; g_created = effect;
    void* table[72] = { 0 }; table[70] = (void*)&GetFacingVector;   // slot 70 of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; thing->PTCGraphicAppearance = Raw<NGraphicAppearance::CTCGraphicAppearance>();
    CThingShotDef* def = Raw<CThingShotDef>(); def->AttachedContinuousEffect = 77; def->UseEndTimeLineOnContinousEffect = true;
    NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>(); shot->ParentThing = thing; shot->PShotDef.Object = def;
#define INIT() shot->NThingShot::CTCShotDefinitionBase::InitAttachedEffects()
    INIT();
    CHECK(g_createdType == 77 && shot->PEffect.Get() == effect);
    CHECK(g_attachedTo == thing && g_attachType == (12 | 0x10) && std::strcmp(g_attachName, "weapon_pos_a") == 0);
    CHECK(g_sets == 1 && g_emitter == emitter && g_pushes == 1 && g_last.first == 0x1234 && g_last.second.Z == 3.0f);
    g_dummy = true; def->UseEndTimeLineOnContinousEffect = false; INIT();
    CHECK(g_attachType == 10 && std::strcmp(g_attachName, "SHOT_CREATION_DUMMY") == 0);
    g_dummy = false; g_helper = false; INIT();
    CHECK(g_attachType == 0x28 && g_attachName[0] == 0);
    effect->Dead = 1; shot->PEffect.SetPItem(0); g_attachType = -1; INIT();   // the effect is dead: not taken
    CHECK(shot->PEffect.Get() == 0 && g_attachType == -1);
    def->AttachedContinuousEffect = 0; g_createdType = 0; INIT();             // no effect in the definition
    CHECK(g_createdType == 0);
    if (g_fails) { std::printf("007c25a0_TEST FAIL\n"); return 1; }
    std::printf("007c25a0_TEST PASS\n");
    return 0;
}
