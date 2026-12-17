// dynamic initializer for 'CTCCreatureModeManager::RegisteredModes' (0x013BAD44): the CVectorMap's constructor folds to static zero data,
//   so the initializer only registers the destructor thunk 0x01229A20 (`dynamic atexit destructor for 'CTCCreatureModeManager::RegisteredModes'`).
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121ED70, 12 bytes: push 0x1229a20 ; call 0x4012bc ; pop ecx ; ret
// Name: Ego_d / Ego_r / FableWin RegisteredModes (Ego_d ?RegisteredModes@CTCCreatureModeManager@@0V..., private static; the binder
//   CTCCreatureModeManager::RegisterModes 0x0073B130 fills it). P5C_EP_3: was the stand-in CStatic_01229a20 g_CStatic_01229a20_01229a20;
//   with the real type the TU's `_$E2` (the vector storage free) is the thunk 0x01229A20 byte for byte (EP0 screen).
// Includes: the define / include prelude of the landed RegisterModes row 0x0073B130 (the header's REGISTRY opt-in needs it).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCCreatureModeManager.h"

CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> CTCCreatureModeManager::RegisteredModes;
