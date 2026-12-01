// std::list<CEnginePrimitive2DText>::_M_create_node(const CEnginePrimitive2DText&) -- malloc a 0x34-byte node and copy-construct the
// 0x2C-byte element at +0x8 in place (links left unset)
// Leaf: ?_M_create_node@?$list@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@IAEPAU?$_List_node@VCEnginePrimitive2DText@@@2@ABVCEnginePrimitive2DText@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655C86, 33 bytes: push esi ; push 0x34 ; call malloc 0x00BFEA0E ; mov esi,eax ;
//   pop ecx ; lea ecx,[esi+0x8] ; test ecx,ecx ; je S ; push [esp+8] ; call 0x00655048 ; S: mov eax,esi ; pop esi ; ret 4. `this` (the
//   list) is never read; the null test on the element address is the placement new of a class with a constructor.
// Identity (WN1C wfn1, 2026-12-01): the copy constructor 0x00655048 is Ego_r.pdb / FableWin.pdb ??0CEnginePrimitive2DText@@QAE@ABV0@@Z
//   (engine/CEnginePrimitive2DText.h, sizeof 0x2C asserted = the 0x34 node less its two links), so the node factory is STLport 4.6
//   _list.h `_List_node<_Tp>* _M_create_node(const _Tp&)` of list<CEnginePrimitive2DText> (the shared stlport/fable_containers.h body,
//   kept out of line by FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE as in 0x006E4CB0, NF94's descriptive-by-library form; Ego_r /
//   FableWin are Dinkumware builds). Was the local CRetailList_node0x34::Buynode with the stand-in ??0value_type@CRetailList_node0x34@@QAE@ABU01@@Z.
// Size-optimised TU (the `pop ecx` cdecl cleanup), as landed.
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitive2DText.h"
#pragma optimize("s",on)
template std::_List_node<CEnginePrimitive2DText>* std::list<CEnginePrimitive2DText>::_M_create_node(const CEnginePrimitive2DText&);
