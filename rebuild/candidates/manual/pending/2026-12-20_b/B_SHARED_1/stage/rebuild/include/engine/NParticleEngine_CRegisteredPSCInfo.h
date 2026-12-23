#ifndef FABLE_ENGINE_NPARTICLEENGINE_CREGISTEREDPSCINFO_H
#define FABLE_ENGINE_NPARTICLEENGINE_CREGISTEREDPSCINFO_H
// NParticleEngine::CRegisteredPSCInfo (Ego_r.pdb, 12 bytes): the value of CPSCManager::RegisteredPSCs, CVectorMap<CCharString,
// CRegisteredPSCInfo, ..>. Same class as in the landed row 0x00AF2B70. Needs FABLE_RETAIL_CCHARSTRING.
#include "fable_string.h"
namespace NParticleEngine {
class CPSCBase;
enum EPSCType;
class CRegisteredPSCInfo {
public:
    CPSCBase* (__cdecl* AllocFunc)();                   // +0x00
    EPSCType    ComponentType;                          // +0x04
    CCharString GUIName;                                // +0x08
};
}
#endif
