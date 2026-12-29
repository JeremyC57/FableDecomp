// std::fill(CClassTypeInfo* first, CClassTypeInfo* last, const CClassTypeInfo& value) -- assign one class-factory type record to every element of a range
// Leaf: ??$fill@PAVCClassTypeInfo@@V1@@std@@YIXPAVCClassTypeInfo@@0ABV1@@Z
// Naming wave 26 (family cti, chunk 694 decision 2): CClassTypeInfo::AllocFunc is CClass* (__fastcall*)() (FableWin.pdb
//   ??0CClassTypeInit@@QAE@JP6IPAVCClass@@XZ_NABVCCharString@@@Z); was __cdecl.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A37BE0, 74 bytes, `__fastcall` (first ecx, last edx, value pointer
//   on the stack), `ret 4`.
// Identity: 20-byte stride = {4-byte member +0 assigned through 0x00A37940 (a list copy-assign: the STLport list is
//   one node pointer), long +4, bool +8, bool +9, long +0xc, CCharString +0x10 (0x0099EFB0)}: Ego_r.pdb
//   CClassTypeInfo {list<CClass*> TypeList; unsigned long NoAllocated; bool Used; bool Local; CClass* (*AllocFunc)();
//   CCharString Name} (FableWin.pdb has vector<CClassTypeInfo>). The manifest's "pair<CCharString, CCharString>" is
//   propagated. One caller, 0x00A38035.
// Callees: list<CClass*>::operator= @ 0x00A37940, CCharString::operator= @ 0x0099EFB0.
// Shape: STLport fill with CClassTypeInfo's implicit operator= inline, member by member; &val.Name hoisted, the
//   AllocFunc store scheduled after the Name argument push.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CClassTypeInfo.h"

template void __fastcall std::fill<CClassTypeInfo*, CClassTypeInfo>(CClassTypeInfo*, CClassTypeInfo*, const CClassTypeInfo&);