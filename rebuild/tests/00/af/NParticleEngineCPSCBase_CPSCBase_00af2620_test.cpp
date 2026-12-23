// behaviour test for 0x00AF2620 NParticleEngine::CPSCBase::CPSCBase(), linked against the built constructor: the CBase
// base constructor runs once, no particle system, both state bits clear (the rest of the flag byte kept), vtable set
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_CTOR
#include "engine/CPSCBase.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
static int g_baseCtors = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_baseCtors; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
// The class's virtual functions: only their addresses are taken here.
namespace NParticleEngine {
template<> bool CParticleUpdateParamCallback<unsigned long, unsigned long>::GetUpdateParam(C3DVector&,unsigned long,float,bool,const CParticleUpdateParameters<unsigned long, unsigned long>&,unsigned long) { return false; }
void CPSCBase::OnCreate() {  }
void CPSCBase::StartUpdate(const CParticleUpdateParameters<unsigned long, unsigned long>&) {  }
void CPSCBase::Update(CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,bool&) {  }
void CPSCBase::CollectUpdateParameters(CParticleUpdateParameters<unsigned long, unsigned long>&,const unsigned long&) {  }
void CPSCBase::TransferUpdateParametersToDialog(const CSymbolMap&) {  }
void CPSCBase::UpdateAddParticle(CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,C3DVector,C3DVector,float) {  }
void CPSCBase::PreparePrimitives(const float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,CEnginePrimitiveHandle&) {  }
void CPSCBase::DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&) {  }
bool CPSCBase::AddToBoundingSphere(C3DBoundingSphere&,const float,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&) { return false; }
bool CPSCBase::GetParticleLifeSecs(float&) { return false; }
bool CPSCBase::GetNumberOfParticles(float&,const float) { return false; }
bool CPSCBase::GetDecalLifeSecs(float&) { return false; }
bool CPSCBase::GetNumberOfDecals(float&,const float) { return false; }
void CPSCBase::EnterTimelineEnd() {  }
long CPSCBase::GetParticleCount() { return 0; }
long CPSCBase::GetDecalCount() { return 0; }
bool CPSCBase::Initialise(CIEngine*,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,CEnginePrimitiveHandle&) { return false; }
void CPSCBase::ClearAllPrimitives(CIEngine*,CEnginePrimitiveHandle&) {  }
bool CPSCBase::GetUserPoint(C3DVector&) const { return false; }
float CPSCBase::GetApproximateSplineLength() { return 0; }
}
// CPSCBase is abstract: the probe only fills the pure slots.
class CProbe : public NParticleEngine::CPSCBase {
public:
    NParticleEngine::CPSCBase* DatabaseClone() const { return 0; }
    CCharString GetClassTypeName() const { std::abort(); }
    NParticleEngine::EPSCType GetComponentType() const { std::abort(); }
    NParticleEngine::EPSCSubType GetComponentSubType() const { std::abort(); }
    CCharString GetGUIName() const { std::abort(); }
    void InterpolateTo(const NParticleEngine::CPSCBase&, const float) { }
    void ReadBinary(CDataInputStream&) { }
    void WriteBinary(CDataOutputStream&) const { }
    void DatabaseCopy(const NParticleEngine::CPSCBase&) { }
    void GetComponentCost(NParticleEngine::CParticleSystemCost&, const NParticleEngine::CParticleSystem&, const float, const float) { }
};
int main()
{
    static unsigned char storage[sizeof(NParticleEngine::CPSCBase) + 16];
    std::memset(storage, 0xFF, sizeof(storage));
    NParticleEngine::CPSCBase* p = new (storage) CProbe;
    // ParticleSystem is the word at +4; UpdateStarted and Initialised are bits 0 and 1 of the byte at +8.
    bool ok = sizeof(NParticleEngine::CPSCBase) == 12 && (void*)p == storage && g_baseCtors == 1 && *(unsigned long*)(storage + 4) == 0
        && storage[8] == 0xFC && *(unsigned long*)storage != 0xFFFFFFFFu;
    if (!ok) { std::printf("00af2620_TEST FAIL\n"); return 1; }
    std::printf("00af2620_TEST PASS\n");
    return 0;
}
