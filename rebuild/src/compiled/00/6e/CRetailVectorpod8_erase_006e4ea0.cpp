// public: class NSpeechGainManager::CResponseTimes * __thiscall std::vector<class NSpeechGainManager::CResponseTimes, class std::allocator<class NSpeechGainManager::CResponseTimes>>::erase(class NSpeech
// Leaf: ?erase@?$vector@VCResponseTimes@NSpeechGainManager@@V?$allocator@VCResponseTimes@NSpeechGainManager@@@std@@@std@@QAEPAVCResponseTimes@NSpeechGainManager@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E4EA0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x006E3EC0 (NSpeechGainManager::Initialise) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z.
// Model: the caller 0x006E3EC0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
#define FABLE_RETAIL_CGLOBALDEF_DIALOGUELAYERS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NSpeechGainManager.h"
#include "engine/_quarantine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
namespace NSpeechGainManager {
enum EDialogueLayer { DIALOGUE_LAYER_LAST = 3 };
}
template NSpeechGainManager::CResponseTimes * std::vector<NSpeechGainManager::CResponseTimes, std::allocator<NSpeechGainManager::CResponseTimes> >::erase(NSpeechGainManager::CResponseTimes *, NSpeechGainManager::CResponseTimes *);
