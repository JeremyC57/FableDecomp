// Self-contained original classes/template bodies; controlled external persistence/string operations.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <new>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __int64 long long
#define __declspec(x)
#define FABLE_PORTABLE
#include <strings.h>
#define _stricmp strcasecmp
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#define private public
#define protected public
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/NParticleEngine_CPSCOrbit.h"
#include "engine/CParticleUpdateParameters.h"



#undef private
#undef protected
using namespace NParticleEngine;
CBaseClass::CBaseClass(){}CBaseClass::~CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){}CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
NParticleEngine::CPSCBase::~CPSCBase(){}
namespace NParticleEngine {template<class K,class V> CParticleUpdateParamCallback<K,V>::~CParticleUpdateParamCallback(){} }
namespace NParticleEngine {template<class K,class V> bool CParticleUpdateParamCallback<K,V>::GetUpdateParam(C3DVector&,V,float,bool,const CParticleUpdateParameters<K,V>&,unsigned long){abort();}}
NParticleEngine::CPSCOrbit::COrbitState::COrbitState(){}
NParticleEngine::CPSCOrbit::CPSCOrbit():CentreParam(0),LifeTimer(0),LifeTimeSecs(0){}
NParticleEngine::CPSCOrbit::~CPSCOrbit(){}

void NParticleEngine::CPSCBase::OnCreate(){abort();}
void NParticleEngine::CPSCBase::StartUpdate(const CParticleUpdateParameters<unsigned long, unsigned long>&){abort();}
void NParticleEngine::CPSCBase::Update(CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,bool&){abort();}
void NParticleEngine::CPSCBase::CollectUpdateParameters(CParticleUpdateParameters<unsigned long, unsigned long>&,const unsigned long&){abort();}
void NParticleEngine::CPSCBase::TransferUpdateParametersToDialog(const CSymbolMap&){abort();}
void NParticleEngine::CPSCBase::UpdateAddParticle(CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,C3DVector,C3DVector,float){abort();}
void NParticleEngine::CPSCBase::PreparePrimitives(const float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,CEnginePrimitiveHandle&){abort();}
void NParticleEngine::CPSCBase::DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&){abort();}
bool NParticleEngine::CPSCBase::AddToBoundingSphere(C3DBoundingSphere&,const float,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&){abort();}
bool NParticleEngine::CPSCBase::GetParticleLifeSecs(float&){abort();}
bool NParticleEngine::CPSCBase::GetNumberOfParticles(float&,const float){abort();}
bool NParticleEngine::CPSCBase::GetDecalLifeSecs(float&){abort();}
bool NParticleEngine::CPSCBase::GetNumberOfDecals(float&,const float){abort();}
void NParticleEngine::CPSCBase::EnterTimelineEnd(){abort();}
long NParticleEngine::CPSCBase::GetParticleCount(){abort();}
long NParticleEngine::CPSCBase::GetDecalCount(){abort();}
bool NParticleEngine::CPSCBase::Initialise(CIEngine*,CParticleSystem&,const CParticleUpdateParameters<unsigned long, unsigned long>&,CEnginePrimitiveHandle&){abort();}
void NParticleEngine::CPSCBase::ClearAllPrimitives(CIEngine*,CEnginePrimitiveHandle&){abort();}
bool NParticleEngine::CPSCBase::GetUserPoint(C3DVector&) const{abort();}
float NParticleEngine::CPSCBase::GetApproximateSplineLength(){abort();}
CCharString NParticleEngine::CPSCOrbit::GetClassTypeName() const{abort();}
EPSCType NParticleEngine::CPSCOrbit::GetComponentType() const{abort();}
EPSCSubType NParticleEngine::CPSCOrbit::GetComponentSubType() const{abort();}
CCharString NParticleEngine::CPSCOrbit::GetGUIName() const{abort();}
CPSCBase* NParticleEngine::CPSCOrbit::DatabaseClone() const{abort();}
void NParticleEngine::CPSCOrbit::InterpolateTo(const CPSCBase&,const float){abort();}
void NParticleEngine::CPSCOrbit::DatabaseCopy(const CPSCBase&){abort();}
void NParticleEngine::CPSCOrbit::ReadBinary(CDataInputStream&){abort();}
void NParticleEngine::CPSCOrbit::WriteBinary(CDataOutputStream&) const{abort();}
bool NParticleEngine::CPSCOrbit::GetUpdateParam(C3DVector&,unsigned long,float,bool,const CParticleUpdateParameters<unsigned long,unsigned long>&,unsigned long){abort();}
void NParticleEngine::CPSCOrbit::StartUpdate(const CParticleUpdateParameters<unsigned long,unsigned long>&){abort();}
void NParticleEngine::CPSCOrbit::GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float){abort();}
void NParticleEngine::CPSCOrbit::DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&) { abort(); }
#include <stdio.h>
unsigned long __fastcall CCRC::Calc(unsigned long seed,const void* data,unsigned long n) {
    const unsigned char* bytes=static_cast<const unsigned char*>(data);
    unsigned int crc=(unsigned int)seed;
    while(n--) { crc^=*bytes++; for(int i=0;i<8;++i) crc=(crc>>1)^(crc&1?0xedb88320U:0U); }
    return crc;
}
int main() {
    using namespace NParticleEngine;
    CPSCOrbit first,second;
    CParticleUpdateParameters<unsigned long,unsigned long> params;
    const char* names[]={".Primary",".Secondary",".Tertiary"};
    unsigned cases=0;
    for(unsigned j=0;j<24;++j) {
        const unsigned long key=(0x34560UL*j)^0xfedcbaU;
        CPSCOrbit& orbit = (j&1)?second:first;
        params.UpdateParams.Dirty=false;
        orbit.CollectUpdateParameters(params,key);
        assert(params.UpdateParams.Dirty && params.UpdateParams.size()==(j+1)*3);
        for(unsigned i=0;i<=j;++i) for(unsigned k=0;k<3;++k) {
            unsigned long prefix=(0x34560UL*i)^0xfedcbaU;
            const CParticleUpdateParamDesc<unsigned long,unsigned long>& value=params.UpdateParams.begin()[3*i+k].second;
            assert(params.UpdateParams.begin()[3*i+k].first==CCRC::Calc(prefix,names[k],strlen(names[k])));
            assert(value.Callback==((i&1)?&second:&first) && value.Index==k);
            ++cases;
        }
    }
    printf("00b17410_TEST PASS (%u retained descriptors)\n",cases);
    return 0;
}
