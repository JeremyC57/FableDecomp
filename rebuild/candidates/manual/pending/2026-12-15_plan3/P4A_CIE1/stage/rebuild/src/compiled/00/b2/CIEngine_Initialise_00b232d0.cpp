// CIEngine::Initialise(const CEngineInit&): vftable slot 2 of CIEngine (retail RTTI, vtable 0x012A0D24); the base interface only runs
// the protected base CInitBaseClass::Initialise() 0x0099A350 and returns its result (`call ; ret 4`).
// Leaf: ?Initialise@CIEngine@@UAE_NABVCEngineInit@@@Z (FableWin.pdb; Ego_r.pdb 0x006E12E0)
// Callees: CInitBaseClass::Initialise 0x0099A350 (?Initialise@CInitBaseClass@@IAE_NXZ, Ego_r.pdb + FableWin.pdb).
// Naming (PLAN5 agent A, E3): was a local stand-in class; now the engine header's retail class (FABLE_RETAIL_CIENGINE) with the
// base declaration opt-in FABLE_RETAIL_CINITBASECLASS_INITIALISE.
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS_INITIALISE
#include "engine/CIEngine.h"
bool CIEngine::Initialise(const CEngineInit&) { return CInitBaseClass::Initialise(); }
