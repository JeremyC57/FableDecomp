// CPSCManager::CPSCManager() -- empty registered-PSC vector map, register every particle-system component class, then sort the map if the registrations left it dirty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF2970, length 51 bytes.
// Leaf: ??0CPSCManager@NParticleEngine@@QAE@XZ
// Callees: NParticleEngine::CPSCManager::RegisterPSCs @ 0x00AF8170, SGI sort<pair<CCharString,
// CRegisteredPSCInfo>*, CKeyPairCompareLess> @ 0x00AF3B70 (__fastcall /Gr template: first in ecx,
// last in edx, the comparator by value on the stack; 16-byte elements, `sar esi,4`; the manifest
// Layout (Ego_r.pdb): CPSCManager is one CVectorMap<CCharString, CRegisteredPSCInfo> (RegisteredPSCs). No shared header has the class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
namespace NParticleEngine {
class CPSCManager {
public:
    CPSCManager();
protected:
    void RegisterPSCs();                                                // 0x00AF8170
    CVectorMap<CCharString, CRegisteredPSCInfo> RegisteredPSCs;         // +0x00
};

CPSCManager::CPSCManager()
{
    RegisterPSCs();
    RegisteredPSCs.Update();
}
}
