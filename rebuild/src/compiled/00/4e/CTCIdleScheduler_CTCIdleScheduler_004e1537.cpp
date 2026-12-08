// CTCIdleScheduler::CTCIdleScheduler(CThing& parent) -- CTCBase(parent), own vtable, the two idle-state maps default-constructed out of
//   line, then Clear() empties the maps and zeroes Preferred / FrameLastChecked
// Leaf: ??0CTCIdleScheduler@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1537, 47 bytes, thiscall `ret 4`, /Os (`push dword ptr [esp+8]` forwards the argument).
// Identity: Ego_r.pdb / FableWin.pdb ??0CTCIdleScheduler@@QAE@AAVCThing@@@Z (the user-declared overload; the other is the
//   compiler-generated copy ctor); the vtable stored, 0x012426C4, is CTCIdleScheduler (rtti-vtables.tsv); Alloc 0x004E323C pushes 0x2C.
// Port (agent DEF59, run cb): onto the shared engine/CTCIdleScheduler.h (was a row-local model with stand-in CIdleStateMap /
//   CIdleWeightMap member types, bound as ??0CIdleStateMap@@QAE@XZ / ??0CIdleWeightMap@@QAE@XZ). Members: Ego_r.pdb CTCIdleScheduler
//   IdleStates +0x0C map<EIdleStateGroup,CAIStateGroupBase*>, IdleStatesWeight +0x18 map<EIdleStateGroup,long> (retail 12-byte STLport maps).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, map<EIdleStateGroup,CAIStateGroupBase*>::map() 0x004DFAA7 (respelt in this run),
//   map<EIdleStateGroup,long>::map() 0x004DFA89 (bound, witness 0x004E3F21), CTCIdleScheduler::Clear 0x008018B0.
// TU (as retail's tc_register.obj, where Ego_r keeps the ctor, ~CTCIdleScheduler and its scalar deleting destructor together): the
//   destructor is compiler-generated in both PDBs (LF_ONEMETHOD `public virtual compiler-generated`), so this row defines
//   FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR (the header's add-only wrapper drops the declaration) and the ctor's vtable emits the
//   implicit ??1CTCIdleScheduler@@UAE@XZ (retail 0x004E3275: no vptr store) and ??_GCTCIdleScheduler@@UAEPAXI@Z (retail 0x004E3259)
//   COMDATs; those two rows are thin rows of this file. The maps' ctors are declared only (FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30:
//   retail calls them out of line) and the tree destructors too (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY; rows 0x004DD52B / 0x004DD56C).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CTCIdleScheduler.h"

CTCIdleScheduler::CTCIdleScheduler(CThing& parent)
    : CTCBase(parent)
{
    Clear();
}
