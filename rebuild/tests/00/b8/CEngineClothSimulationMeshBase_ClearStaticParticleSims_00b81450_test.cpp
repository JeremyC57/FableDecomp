// Behaviour test for 0x00B81450 CEngineClothSimulationMeshBase::ClearStaticParticleSims(), linked with the row object.
#include <cstdio>
class CCPPointerInfo;
class CParticleSimulationRenderData { public: virtual ~CParticleSimulationRenderData() { } virtual bool IsBusy() const { return Busy; } bool Busy; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CParticleSimulation { public: void* Table; CCountedPointer<CParticleSimulationRenderData> RenderData; };
static int g_erase = 0;
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* Start; T* Finish; T* EndOfStorage; T* erase(T* position); };
template <class T, class A> T* vector<T, A>::erase(T* position) { ++g_erase; for (T* p = position; p + 1 != Finish; ++p) *p = p[1]; --Finish; return position; }   // stub: 0x00B835D0
}
template <class T> class CArray : public std::vector<T> { };
typedef CCountedPointer<CParticleSimulation> TSim; template class std::vector<TSim>;
class CEngineClothSimulationMeshBase { protected: static CArray<TSim> StaticParticleSims; public: static CArray<TSim>& Sims() { return StaticParticleSims; } static void __fastcall ClearStaticParticleSims(); };   // the row
CArray<TSim> CEngineClothSimulationMeshBase::StaticParticleSims;

int main()
{
    static CParticleSimulationRenderData busy, idle; busy.Busy = true; static CParticleSimulation sim[6]; static TSim list[6]; int i;
    for (i = 0; i < 6; ++i) list[i].Data = &sim[i]; sim[1].RenderData.Data = &busy; sim[4].RenderData.Data = &busy; sim[2].RenderData.Data = &idle; sim[5].RenderData.Data = &idle;
    CArray<TSim>& sims = CEngineClothSimulationMeshBase::Sims(); sims.Start = list; sims.Finish = sims.EndOfStorage = list + 6;
    CEngineClothSimulationMeshBase::ClearStaticParticleSims();                // no data: out; data not busy: out; busy: stays
    bool ok = g_erase == 4 && sims.Finish == list + 2 && list[0].Data == &sim[1] && list[1].Data == &sim[4];
    CEngineClothSimulationMeshBase::ClearStaticParticleSims(); ok &= g_erase == 4;
    sims.Finish = list; CEngineClothSimulationMeshBase::ClearStaticParticleSims(); ok &= g_erase == 4;
    std::printf(ok ? "00b81450_TEST PASS\n" : "00b81450_TEST FAIL\n");
    return ok ? 0 : 1;
}
