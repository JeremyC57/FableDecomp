// CTCAISummon::~CTCAISummon() -- destroy the component's members (_List_base<CIntelligentPointer<CThing> >::~_List_base 0x004B8940 (MySummonedCreatures +0x10), the PSummonDef (+0x0C) release inline), then the CTCBase part
// Leaf: ??1CTCAISummon@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1856, 40 bytes, thiscall, tail-jumps to ~CTCBase 0x00686830.
// Identity (proven): its only caller is the class's scalar deleting destructor 0x004E183A; RTTI .?AVCTCAISummon@@ : CTCBase; the destroyed members are Ego_r.pdb CTCAISummon's at their retail offsets.
// Callees: _List_base<CIntelligentPointer<CThing> >::~_List_base 0x004B8940 (MySummonedCreatures +0x10), the PSummonDef (+0x0C) release inline; ~CTCBase 0x00686830 (tail jump).
// Shape (family K119, representative 0x004DC03D): an out-of-line destructor with no vptr store: the compiler-generated one, kept out of line by the deleting destructor
//   that calls it. Members in reverse order, the def pointer's release, then the base destructor; size TU (`and [m],0`).
// Class: engine/CTCAISummon.h, which declares every virtual function and no destructor, so the class table 0x01241C8C stays with the file of the constructor 0x004DF2D4.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCAISUMMON
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
#include "engine/CTCAISummon.h"
namespace {
void DestroyOne(CTCAISummon* object)   // scaffolding, not retail: makes the compiler write the implicit destructor
{
    object->CTCAISummon::~CTCAISummon();
}
}
