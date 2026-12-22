// std::pair<const CCharString, CArray<unsigned long> >::~pair() -- the compiler-generated destructor: frees second (+0x04), then ~CCharString on first
// Leaf: ??1?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3B70.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv): FableWin.pdb lib_bank_file.obj lists the name once, unplaced; the retail neighbour
//   0x009D3CA0 is _Construct of the same pair; bodies 0x00515640, 0x005190D0, 0x00529F30, 0x0052B860 and 0x009D3210 are byte-identical.
// Callees: free 0x00BFEA14, ~CCharString 0x0099EAE0 (tail jump).
// Form: std::pair declares no destructor, so it is the implicit one. Was the propagated label CTCInventoryItem::OnDie.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef std::pair<const CCharString, CArray<unsigned long> > Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
