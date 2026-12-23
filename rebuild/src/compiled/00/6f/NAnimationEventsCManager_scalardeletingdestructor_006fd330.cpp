// NAnimationEvents::CManager::`scalar deleting destructor'(unsigned int flags) -- destroy the extra-events map vector and the event symbol map, then free
// Leaf: ??_GCManager@NAnimationEvents@@QAEPAXI@Z
// Naming (agentNFB12 2026-12-08, run nfb9b): ~CSymbolMap 0x006FD040 binds its self ??1CSymbolMap@@UAE@XZ (Ego_r.pdb + FableWin.pdb: virtual,
//   CSymbolMap : CBaseClassNonCopyable); was the stand-in ??1CSymbolMap@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FD330, 65 bytes, `ret 4`.
// Label correction: catalog "CPatchTesselationEdgeStrip_dtor" is propagated; this is the scalar deleting destructor of
//   NAnimationEvents::CManager.
// Callees: __destroy_aux 0x006FB8A0 (separate row; same-TU noinline body so the empty tag shares the live flags slot),
//   free 0x00BFEA14, ~CSymbolMap 0x006FD040, operator delete 0x00BFE9BC.
// Shape: the class declares no destructor (compiler-generated: no vtable reset); members die in reverse (the extra
//   events vector, then the symbol map); `??_G` is emitted for a `delete` helper.
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSYMBOLMAP
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
namespace {
// Fidelity: scaffolding, not retail. Makes the compiler emit the class's deleting destructor.
void DeleteManager(NAnimationEvents::CManager* manager) { delete manager; }
}
