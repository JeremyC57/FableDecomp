// CCreatureAction_Talk::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CCreatureAction_Talk (PTalkToThing's ~CBaseIntelligentPointer, then ~CCreatureActionBase), then operator delete when bit 0 of flags is set;
//   returns this
// Leaf: ??_GCCreatureAction_Talk@@UAEPAXI@Z
// Agent BEH6 (2026-12-06, run gdtor; NAME_FIXES_QUEUE PRIORITY beh5): the self is FableWin.pdb's ??_GCCreatureAction_Talk@@UAEPAXI@Z (one PDB for the ??_G
//   spelling, used as proven; Ego_d carved names give the slot alias ??_E; Ego_r has no line), slot 0 of the RTTI-identified vftable 0x012599E4. Was the free stand-in
//   ?CCreatureAction_Talk_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z over a local CCreatureActionBase model.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062E0B0, 43 bytes, thiscall, `ret 4`.
// Model: engine/CCreatureAction_Talk.h (FABLE_RETAIL_CCREATUREACTIONBASE; agent BEH5: dtor / copy / operator= implicit, as Ego_r marks them
//   compiler-generated). VC7.1 emits ??_G as a pick-any COMDAT beside the vftable, only in a TU that stores the vptr; retail's out-of-line
//   ctor 0x0062E020 and copy ctor 0x0062F330 are landed rows on local models, so the TU here is an emission harness (the landed 0x00B3ECA0 form, NF526-1 /
//   NF528-2): the anonymous-namespace `delete new CCreatureAction_Talk(*p)` defines the implicit copy ctor (the vptr store), which emits the vftable and
//   its slot-0 ??_G. Fidelity: scaffolding (the harness is not retail code; only the ??_G leaf is graded).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR   // the base copy ctor is out of line in retail (0x0062EBC0, landed): referenced, not emitted
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY   // the harness copy of PTalkToThing: base ctor, vptr, SetPItem(GetPItem()) as retail's copy COMDATs (0x004A9730)
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureAction_Talk.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCreatureAction_TalkDeletingDestructor(const CCreatureAction_Talk* p)
{
    delete new CCreatureAction_Talk(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
