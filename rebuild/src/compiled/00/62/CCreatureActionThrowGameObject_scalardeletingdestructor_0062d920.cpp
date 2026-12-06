// CCreatureAction_ThrowGameObject::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CCreatureAction_ThrowGameObject (~CCreatureActionBase; Force is a C3DVector), then operator delete when bit 0 of flags is set;
//   returns this
// Leaf: ??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z
// Agent BEH6 (2026-12-06, run gdtor; NAME_FIXES_QUEUE PRIORITY beh5): the self is FableWin.pdb's ??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z (one PDB for the ??_G
//   spelling, used as proven; Ego_d carved names give the slot alias ??_E; Ego_r has no line), slot 0 of the RTTI-identified vftable 0x01259044. Was the member stand-in
//   ?ScalarDeletingDestructor@CCreatureAction_ThrowGameObject@@QAEPAXI@Z (a member stand-in calling a Dtor() stand-in).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062D920, 30 bytes, thiscall, `ret 4`.
// Model: engine/CCreatureAction_ThrowGameObject.h (FABLE_RETAIL_CCREATUREACTIONBASE; agent BEH5: dtor / copy / operator= implicit, as Ego_r marks them
//   compiler-generated). VC7.1 emits ??_G as a pick-any COMDAT beside the vftable, only in a TU that stores the vptr; retail's out-of-line
//   ctor 0x0062D890 and copy ctor 0x0062F2C0 are landed rows on local models, so the TU here is an emission harness (the landed 0x00B3ECA0 form, NF526-1 /
//   NF528-2): the anonymous-namespace `delete new CCreatureAction_ThrowGameObject(*p)` defines the implicit copy ctor (the vptr store), which emits the vftable and
//   its slot-0 ??_G. Fidelity: scaffolding (the harness is not retail code; only the ??_G leaf is graded).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR   // the base copy ctor is out of line in retail (0x0062EBC0, landed): referenced, not emitted
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureAction_ThrowGameObject.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCreatureAction_ThrowGameObjectDeletingDestructor(const CCreatureAction_ThrowGameObject* p)
{
    delete new CCreatureAction_ThrowGameObject(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
