// public: struct std::pair<unsigned long, class CTCCreatureModeManager::CRegisteredModeInfo> * __thiscall CVectorMap<unsigned long, class CTCCreatureModeManager::CRegisteredModeInfo, class CKeyPairCompa
// Leaf: ?LowerBound@?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@QAEPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073D0E0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x0073A8E0 (CTCCreatureModeManager::AllocateMode) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KVCDefString@@V?$CKeyPairCompareLess@KVCDefString@@@@@@QBEPAU?$pair@KVCDefString@@@@A....
// Model: the caller 0x0073A8E0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_COUNT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ALLOCATEMODE
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/GFRandom.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureModeManager.h"
template std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> * CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> >::LowerBound(unsigned long const &);
