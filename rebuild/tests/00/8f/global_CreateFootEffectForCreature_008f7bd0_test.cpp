#define FABLE_ONHIT_TEST_ACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_VECTORKEY_PASS26
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorldMap.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include <cstdio>
#include <cstring>

namespace {
template<class T> union Storage { long alignment; unsigned char bytes[sizeof(T)]; };
struct TextData { const char* Text; int Refs; };
TextData text[2];
unsigned int stringCount;
unsigned int creates;
unsigned int attaches;
unsigned int sets;
bool failLeft;
bool invalid;
Storage<CThingCreatureBase> creature;
Storage<CThing> effects[2];
Storage<CTCDParticleEmitter> drivers[2];
Storage<CWorldMap> map;
Storage<CGameDefinitionManager> definitions;
C3DVector position(9.0f, 8.0f, 7.0f);
CCharString retained[2];
unsigned long directionKey = 0x529d;

template<class T> T& Body(Storage<T>& storage) { return *reinterpret_cast<T*>(storage.bytes); }
}

class COnHitFixture {
public:
    static void Connect(CThing& thing, CTCDParticleEmitter& driver)
    {
        thing.UsingComponents[TCI_PARTICLE_EMITTER] = true;
        thing.PTCDriver = &driver;
    }
};

namespace NGlobalConsole { bool CombatParticleEffects; }
namespace NCombatActionHelpers {
void __fastcall CreateFootEffectForCreature(CThingCreatureBase&, long, const CWorldMap&, const CGameDefinitionManager&,
                                            const C3DVector&, std::vector<CThing*>*);
CCharString WeaponPosLeftFootHelperName("Bip01 L Foot", -1);
CCharString WeaponPosRightFootHelperName("Bip01 R Foot", -1);
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* value, long)
{
    TextData& data = text[stringCount++];
    data.Text = value;
    data.Refs = 1;
    PStringData = reinterpret_cast<CCharStringData*>(&data);
}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData)
{
    if (PStringData)
        ++reinterpret_cast<TextData*>(PStringData)->Refs;
}
CCharString::~CCharString()
{
    if (PStringData)
        --reinterpret_cast<TextData*>(PStringData)->Refs;
}
const CCharString& CCharString::operator=(const CCharString& other)
{
    if (this != &other) {
        if (PStringData)
            --reinterpret_cast<TextData*>(PStringData)->Refs;
        PStringData = other.PStringData;
        if (PStringData)
            ++reinterpret_cast<TextData*>(PStringData)->Refs;
    }
    return *this;
}
CCharString::operator const char*() const { return PStringData ? reinterpret_cast<TextData*>(PStringData)->Text : ""; }

const C3DVector& CThing::GetPos() const { return position; }
CThing* __fastcall CTCDParticleEmitter::Create(long effect, const C3DVector& origin, bool flag)
{
    const unsigned int index = creates++ % 2;
    invalid |= effect != 17 || &origin != &position || flag;
    return failLeft && index == 0 ? 0 : &Body(effects[index]);
}
void CTCDParticleEmitter::AttachToThing(CThing& thing, long mode, const CCharString& bone, long unused, float time)
{
    const unsigned int index = this == &Body(drivers[0]) ? 0 : 1;
    invalid |= &thing != static_cast<CThing*>(&Body(creature)) || mode != 12 || unused != 0 || time != 0.0f;
    invalid |= std::strcmp(static_cast<const char*>(bone), text[index].Text) != 0;
    retained[index] = bone;
    ++attaches;
}
unsigned long __fastcall CCRC::Calc(unsigned long key, const void* value, unsigned long length)
{
    invalid |= key != 0 || length != 9 || std::memcmp(value, "DIRECTION", 9) != 0;
    return directionKey;
}
void CTCDParticleEmitter::SetEmitterUpdateParameters(const NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long>& parameters)
{
    if (parameters.VectorParams.size() != 1) {
        invalid = true;
        return;
    }
    const std::pair<unsigned long,C3DVector>& direction = parameters.VectorParams[0];
    invalid |= direction.first != directionKey || direction.second.X != 2 || direction.second.Y != 3 || direction.second.Z != 5;
    ++sets;
}
namespace NParticleEngine {
template<> CParticleUpdateParameters<unsigned long,unsigned long>::~CParticleUpdateParameters() {}
}
typedef std::pair<unsigned long,C3DVector> DirectionEntry;
typedef std::pair<unsigned long,NParticleEngine::CParticleUpdateParamDesc<unsigned long,unsigned long> > ParamEntry;
template std::vector<CCharString>::~vector();
template std::vector<DirectionEntry>::~vector();
template std::vector<ParamEntry>::~vector();
template void std::vector<CCharString>::_M_insert_overflow(CCharString*, const CCharString&, const std::__false_type&, unsigned int, bool);

int main()
{
    for (unsigned int i = 0; i < 2; ++i)
        COnHitFixture::Connect(Body(effects[i]), Body(drivers[i]));
    const C3DVector direction(2, 3, 5);
    std::vector<CThing*> output;
    using NCombatActionHelpers::CreateFootEffectForCreature;
    CreateFootEffectForCreature(Body(creature), 17, Body(map), Body(definitions), direction, &output);
    NGlobalConsole::CombatParticleEffects = true;
    CreateFootEffectForCreature(Body(creature), 0, Body(map), Body(definitions), direction, &output);
    if (creates || attaches || sets || !output.empty())
        return 1;

    CreateFootEffectForCreature(Body(creature), 17, Body(map), Body(definitions), direction, &output);
    if (creates != 2 || attaches != 2 || sets != 2 || output.size() != 2)
        return 2;
    if (output[0] != &Body(effects[0]) || output[1] != &Body(effects[1]) || text[0].Refs != 2 || text[1].Refs != 2 || invalid)
        return 3;
    retained[0] = CCharString();
    retained[1] = CCharString();
    if (text[0].Refs != 1 || text[1].Refs != 1)
        return 4;

    failLeft = true;
    CreateFootEffectForCreature(Body(creature), 17, Body(map), Body(definitions), direction, 0);
    if (creates != 4 || attaches != 3 || sets != 3 || invalid || text[0].Refs != 1 || text[1].Refs != 2)
        return 5;
    retained[1] = CCharString();
    if (text[1].Refs != 1)
        return 6;
    std::puts("008f7bd0_TEST PASS");
    return 0;
}
