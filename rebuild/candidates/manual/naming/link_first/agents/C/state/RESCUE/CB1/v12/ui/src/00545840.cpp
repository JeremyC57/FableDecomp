// NUISystem::CSpellContainer::~CSpellContainer() -- unregisters the container's observer from the front-end UI manager, destroys BaseSpells (the counted component pointers, then the block) and the CChangingStateComponent base
// Leaf: ??1CSpellContainer@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545840, 92 bytes, plain `ret`, `push ecx` frame (the __false_type tag slot).
// Identity: the first stored vtable 0x0124786C is NUISystem::CSpellContainer's (RTTI; also 0x01247848 +4, 0x01247840
//   +0x18), so this is Ego_r.pdb ??1CSpellContainer@NUISystem@@UAE@XZ; the catalog label "~CZoomingComponent" is wrong.
//   Only caller: the CSpellContainer deleting destructor at 0x005460A3.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (static __fastcall), CObservable slot 5 (+0x14, RemoveObserver),
//   std::__destroy_aux<CCountedPointer<NUISystem::CComponent>*> 0x00535420 (__fastcall: first ecx, last edx, the tag by
//   address), free 0x00BFEA14, ~CChangingStateComponent 0x0052CCF0.
// Layout: CChangingStateComponent is 0x15C bytes in retail; Ego_r.pdb CSpellContainer::BaseSpells
//   (vector<CCountedPointer<CComponent> >, PDB +0x18C) sits at retail +0x15C (STLport 12-byte vector).
// Shape: the user destructor body (RemoveObserver), then the implicit member destruction: STLport ~vector
//   `_Destroy(_M_start, _M_finish)` through the out-of-line __destroy_aux, ~_Vector_base's null-tested free, then the
//   base destructor called (not jumped to: the tag frame must be popped). The empty __false_type tag needs its user
//   constructor (STLport 4.6 declares none; without it VC7.1 zero-stores the tag byte).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CSpellContainer::~CSpellContainer()
{
    CManager::GetInstance()->RemoveObserver(this);
}
}
