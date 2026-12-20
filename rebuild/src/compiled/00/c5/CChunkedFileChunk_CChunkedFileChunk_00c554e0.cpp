// CSalRenderPanDelaySSE2::~CSalRenderPanDelaySSE2() -- the GameCODA renderer's implicit virtual destructor: no own members, so only the base CSalRenderPanDelay destructor remains,
//   tail-called (`jmp 0x00C6CAC0`)
// Leaf: ??1CSalRenderPanDelaySSE2@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C554E0, 5 bytes (`jmp CSalRenderPanDelay::~CSalRenderPanDelay` 0x00C6CAC0). Its deleting destructor 0x00C554C0 (slot 0
//   of the class vftable, a held vftable-slot ??_G row) calls it.
// Names (CX1 CX1_SALDTOR_1, link-first group 1): GameCODA 2.10 SDK (CODAApiDbg.lib CodeView: CSalRenderPanDelaySSE2 : public CSalRenderPanDelay, no own members; one
//   source, descriptive_names line) and engine/CSalRenderPanDelaySSE2.h, whose comment records the implicit destructor and this address. Was the free
//   forwarder stand-in `_Forward` (extern "C", the 56-home spelling).
// Model: the shared engine/CSalRenderPanDelaySSE2.h (opt-ins FABLE_RETAIL_CSALRENDER_MEMBERS and FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23, the retail CSalRender
//   layout the header requires).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRender.h"
#include "engine/CSalRenderPanDelaySSE2.h"
namespace {   // Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the
              // implicit destructor's COMDAT, as the deleting destructor's call does in retail
void DestroyRenderer(CSalRenderPanDelaySSE2* renderer) { renderer->CSalRenderPanDelaySSE2::~CSalRenderPanDelaySSE2(); }
}
