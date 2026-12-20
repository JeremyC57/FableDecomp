// CCoda2DSource::~CCoda2DSource() -- the GameCODA 2D source's implicit virtual destructor: no members of its own, so only the base
//   CCodaSource destructor remains, tail-called (`jmp 0x00C3CF40`)
// Leaf: ??1CCoda2DSource@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D0D0, 5 bytes (`jmp 0x00C3CF40`, the native CCodaSource destructor). The 2D source's
//   vector deleting destructor 0x00C3D8B0 (slot 0 of the 2D source vftable 0x012B7B88) and 0x00C449A0 call it; CCodaContext::Create
//   0x00C3DFD0 already binds it under this spelling.
// Names (CX1 CX1_CODADTOR_1, link-first group 1): GameCODA 2.10 SDK (CODAApi.lib CodaContext.obj defines ??1CCoda2DSource@@UAE@XZ as a
//   pick-any COMDAT; one source, descriptive_names line) and engine/CCoda2DSource.h. Was the free forwarder stand-in `_Forward`
//   (extern "C", the 56-home spelling).
// Form: compiler-generated (opt-in FABLE_RETAIL_CCODA2DSOURCE_IMPLICIT_DTOR): retail has no vptr store, which a user-declared empty
//   destructor emits; emitted by the DEFDTOR harness below (owner decision 2026-12-19, implicit destructors).
// Callee: ??1CCodaSource@@UAE@XZ (0x00C3CF40). That row still defines a made-up spelling (NAME_FIXES; planned kits CX1_CODAQ_1 and
//   CX1_CODASRC_1), so this binding stays unresolved until then; it replaces the equally unresolved stand-in callee spelling.
// Model: the shared engine/CCoda2DSource.h (FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE, the define its landed includer 0x00C3DFD0 uses).
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODA2DSOURCE_IMPLICIT_DTOR
#include "engine/CCoda2DSource.h"
namespace {   // Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the
              // implicit destructor's COMDAT, as the deleting destructor's call does in retail
void DestroySource(CCoda2DSource* source) { source->CCoda2DSource::~CCoda2DSource(); }
}
