// std::__destroy_aux<NSpeechGainManager::CDialogueLayerDef*>(first, last, const __false_type&) -- STLport 4.6 range destructor: destroy each 64-byte def through its virtual destructor
// Leaf: ??$__destroy_aux@PAVCDialogueLayerDef@NSpeechGainManager@@@std@@YIXPAVCDialogueLayerDef@NSpeechGainManager@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450A14, `__fastcall`, `ret 4`; size TU
// Identity: the vector is CGlobalDef::DialogueLayers (Ego_r.pdb); its erase 0x00472BDD binds this name here.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004DBE58.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"

template void __fastcall std::__destroy_aux<NSpeechGainManager::CDialogueLayerDef*>(NSpeechGainManager::CDialogueLayerDef*, NSpeechGainManager::CDialogueLayerDef*, const std::__false_type&);
