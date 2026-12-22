// std::vector<NSpeechGainManager::CDialogueLayerDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045322C, 35 bytes, thiscall; size TU
// Identity: its only caller is ~CGlobalDef 0x00458A4F (+0x10C); the range destructor is the CDialogueLayerDef one that vector::erase 0x00472BDD calls; both PDBs hold vector<CDialogueLayerDef>.
// Callees: __destroy_aux<NSpeechGainManager::CDialogueLayerDef*> 0x00450A14 (__fastcall range destructor), free 0x00BFEA14. Form of the landed 0x004533E3.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"
#pragma optimize("s", on)
template std::vector<NSpeechGainManager::CDialogueLayerDef>::~vector();
