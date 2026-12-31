#pragma optimize("t", on)
// Leaf: ??_GCClassTypeInfo@@QAEPAXI@Z
// CClassTypeInfo::`scalar deleting destructor'(unsigned int flags) -- destroy the name, then the list of classes; free the object when bit 0 of flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A37850.
// Identity: a CCharString at +0x10 and then a list<CClass*> at +0 are destroyed (~_List_base<CClass*> is 0x00A376A0, which ~CClassFactory calls too) =
//   CClassTypeInfo {TypeList, NoAllocated, Used, Local, AllocFunc, Name} of Ego_r.pdb, 20 bytes. FableWin.pdb has the name (one PDB).
// Callees: CCharString::~CCharString 0x0099EAE0, 0x00A376A0, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CClassTypeInfo.h"
void operator delete(void* block);                      // 0x00BFE9BC
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any deleting destructor; internal to this TU, never called.
namespace { void DeleteClassTypeInfo(CClassTypeInfo* info) { delete info; } }
