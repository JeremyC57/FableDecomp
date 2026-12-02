#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CREATURE_EXPERIENCE_ORB_SETTER_DECL
#include "engine/CThingCreatureBase.h"
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <cstring>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { std::abort(); }
void CClass::Save(CCharString&) { std::abort(); }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
void CThingGameObject::OnHit(CHitParameters&) { std::abort(); }
void CThingCreatureBase::OnHit(CHitParameters&) { std::abort(); }
bool CThingCreatureBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { std::abort(); }

int main() {
    CThingCreatureBase creature;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&creature);
    unsigned char before[sizeof(creature)];
    unsigned cases = 0;
    for (unsigned value = 0; value < 256; ++value) {
        for (unsigned bit = 0; bit < 2; ++bit) {
            bytes[0x15c] = (unsigned char)value;
            std::memcpy(before, bytes, sizeof(creature));
            creature.SetLeaveExperienceOrbsOverride(bit != 0);
            before[0x15c] = (unsigned char)((value & ~0x20u) | (bit << 5));
            assert(std::memcmp(before, bytes, sizeof(creature)) == 0);
            assert(creature.LeaveExperienceOrbsOverride == (bit != 0));
            ++cases;
        }
    }
    std::printf("0078ddb0_TEST PASS %u\n", cases);
    return 0;
}
