// CBaseOutputPin::~CBaseOutputPin() -- the DirectShow base output pin's implicit virtual destructor: the class releases nothing itself, so only
//   the CBasePin destructor remains, tail-called (`jmp 0x00CA7C80`)
// Leaf: ??1CBaseOutputPin@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA85E0, 5 bytes (`jmp CBasePin::~CBasePin` 0x00CA7C80, landed ??1CBasePin@@UAE@XZ). Reached
//   only from the EH unwind funclets 0x01216FA0 and 0x012170C0 (CDynamicOutputPin constructor 0x00CAB770 and its sibling 0x00CAC300), whose
//   census already binds this spelling.
// Names (CX1 CX1_DSPIN_1, link-first group 1): DirectShow Summer 2004 BaseClasses amfilter.h (CBaseOutputPin declares no destructor; one SDK
//   source, descriptive_names line) and the funclet bindings above. Was the free forwarder stand-in `_Forward` (extern "C", the 56-home spelling).
// Model: the shared engine/CBaseOutputPin.h (opt-in FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23; no destructor declared, as in amfilter.h).
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBaseOutputPin.h"
namespace {   // Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the
              // implicit destructor's COMDAT, as the funclets' calls do in retail
void DestroyOutputPin(CBaseOutputPin* pin) { pin->CBaseOutputPin::~CBaseOutputPin(); }
}
