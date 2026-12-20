// CSalRenderDisableSSE2::~CSalRenderDisableSSE2() -- the GameCODA renderer's implicit virtual destructor: no own members, so only the base CSalRenderDisable destructor remains,
//   tail-called (`jmp 0x00C6E780`)
// Leaf: ??1CSalRenderDisableSSE2@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55540, 5 bytes (`jmp CSalRenderDisable::~CSalRenderDisable` 0x00C6E780). Its deleting destructor 0x00C55520 (slot 0
//   of the class vftable, a held vftable-slot ??_G row) calls it.
// Names (CX1 CX1_SALDTOR_1, link-first group 1): GameCODA 2.10 SDK (CODAApiDbg.lib CodeView: CSalRenderDisableSSE2 : public CSalRenderDisable, no own members; one
//   source, descriptive_names line) and engine/CSalRenderDisableSSE2.h, whose comment records the implicit destructor and this address. Was the free
//   forwarder stand-in `_Forward` (extern "C", the 56-home spelling).
// Model: the shared engine/CSalRenderDisableSSE2.h (opt-ins FABLE_RETAIL_CSALRENDER_MEMBERS and FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23, the retail CSalRender
//   layout the header requires).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRender.h"
#include "engine/CSalRenderDisableSSE2.h"
namespace {   // Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the
              // implicit destructor's COMDAT, as the deleting destructor's call does in retail
void DestroyRenderer(CSalRenderDisableSSE2* renderer) { renderer->CSalRenderDisableSSE2::~CSalRenderDisableSSE2(); }
}
