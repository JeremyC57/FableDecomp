// CClassTypeInfo::`scalar deleting destructor'(unsigned int flags) -- release Name and TypeList, then free the record when flags & 1
// Leaf: ??_GCClassTypeInfo@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A37850, `ret 4`. Callees: CCharString::~CCharString 0x0099EAE0 on +0x10 (Name), ~_List_base<CClass*> 0x00A376A0 on +0
//   (TypeList), operator delete 0x00BFE9BC.
// Identity: Ego_r.pdb CClassTypeInfo: TypeList +0, Name +0x10 (retail size 20); the body stands directly before the class's default constructor 0x00A37880.
//   Nothing calls it.
// Shape: VC7.1 routes an explicit `p->~T()` through the scalar deleting destructor with flags 0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // 0x00A376A0
#include "engine/CClassTypeInfo.h"
template void std::_Destroy<CClassTypeInfo>(CClassTypeInfo*);
