// CCombatSequenceBase::~CCombatSequenceBase() -- own vtable, then the CombatActions vector's inline destructor: destroy the elements and free the block
// Leaf: ??1CCombatSequenceBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0A60, length 45 bytes.
// Name: Ego_r.pdb 0x008EBFF0 + FableWin.pdb 0x02A37E80 ??1CCombatSequenceBase@@UAE@XZ (virtual); the landed 0x006F1770 (~CCombatSequenceGeneric's
//   tail jump) binds it. Identity: vtable 0x01278FEC = CCombatSequenceBase (rtti-vtables.tsv); the manifest's "CTCCarryable::OnKill" label is
//   propagated and rejected.
// Callees: std::__destroy_aux<CCombatAction*> 0x008B3010 (__fastcall first/last + the __false_type tag by reference), free 0x00BFEA14.
// Model (agent BEH45, 2026-12-07, run uLC): the shared engine/CCombatSequenceBase.h (Ego_r.pdb members; its std::vector<CCombatAction> from
//   stlport/fable_containers.h) and engine/CCombatAction.h, was a row-local class with a hand-written CRetailVector and a made-up
//   `DestroyRange(..., SNonscalarPtrIteratorTag)` callee. The STLport ~vector / ~_Vector_base expand in the empty destructor body;
//   FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL keeps the range destroy as the out-of-line __fastcall COMDAT with its body visible, so
//   the empty tag is homed in the `push ecx` frame slot (`lea eax,[esp+7]`) as retail does. The same macro set builds the retail TU's
//   constructor 0x008B0AB0 and its deleting destructor 0x008B3430 (both rows); FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted
//   ReleaseData<CCombatActionBase> COMDAT equal its owner row 0x0085A640.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"

CCombatSequenceBase::~CCombatSequenceBase()
{
}
